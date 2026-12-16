/*
 * SDL3 implementation of the DOS / Allegro services used by the game.
 */
#include "platform.h"
#include "font8x16.h"

#include <SDL3/SDL.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

PlatformOptions opt = { NULL, 30, 0, 3, 0, 0, 2.0f, 0, 0 };
void (*kbd_irq)(uint8_t scancode);

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *tex_src;      /* 720x400 streaming (mode 13h uses 320..427 x 200 of it) */
static SDL_Texture *tex_sharp13;  /* integer-upscaled intermediates (4x5 for 320x200, 2x3 for */
static SDL_Texture *tex_sharptx;  /* 720x400), linear-filtered from there to a 4:3 window area */
static uint64_t t_start_ns;
static uint64_t next_frame_ns;

/* ===================================================================== */
/* VGA state                                                              */
/* ===================================================================== */

unsigned char vga_dac[256][3];
static unsigned char vram13[MAX_SCR_W * 200];
static int vram_w = 320;   /* port: width of the last frame, 320 = 4:3 */
static int cur_mode = 3;

#define TEXT_W 80
#define TEXT_H 25
static uint16_t textbuf[TEXT_W * TEXT_H];   /* char | attr << 8 */
static int cur_x, cur_y;
static int text_attr = 0x07;

/* Attribute controller palette registers of mode 3 (EGA-compatible). */
static const unsigned char text_palreg[16] = { 0, 1, 2, 3, 4, 5, 20, 7, 56, 57, 58, 59, 60, 61, 62, 63 };

static void dac_default_text(void)
{
    memset(vga_dac, 0, sizeof vga_dac);
    for (int i = 0; i < 64; i++) {
        vga_dac[i][0] = ((i >> 2) & 1) * 42 + ((i >> 5) & 1) * 21;
        vga_dac[i][1] = ((i >> 1) & 1) * 42 + ((i >> 4) & 1) * 21;
        vga_dac[i][2] = ((i >> 0) & 1) * 42 + ((i >> 3) & 1) * 21;
    }
}

static void dac_default_13h(void)
{
    /* First 16 entries match the EGA colours; the game always loads its own. */
    memset(vga_dac, 0, sizeof vga_dac);
    for (int i = 0; i < 16; i++) {
        int e = text_palreg[i];
        vga_dac[i][0] = ((e >> 2) & 1) * 42 + ((e >> 5) & 1) * 21;
        vga_dac[i][1] = ((e >> 1) & 1) * 42 + ((e >> 4) & 1) * 21;
        vga_dac[i][2] = ((e >> 0) & 1) * 42 + ((e >> 3) & 1) * 21;
    }
}

void vga_setmode(int mode)
{
    cur_mode = mode;
    if (mode == 0x13) {
        memset(vram13, 0, sizeof vram13);
        vram_w = 320;
        dac_default_13h();
    } else {
        for (int i = 0; i < TEXT_W * TEXT_H; i++)
            textbuf[i] = 0x0720;
        cur_x = cur_y = 0;
        dac_default_text();
    }
    sys_pump();
}

int vga_mode(void) { return cur_mode; }
unsigned char *vga_vram(void) { return vram13; }

static uint32_t dac_rgb(int i)
{
    /* 6-bit DAC value -> 8 bit, the way VGA hardware/DOSBox expands it */
    int r = vga_dac[i][0] & 63, g = vga_dac[i][1] & 63, b = vga_dac[i][2] & 63;
    return 0xff000000u | ((r << 2 | r >> 4) << 16) | ((g << 2 | g >> 4) << 8) | (b << 2 | b >> 4);
}

/* ===================================================================== */
/* on-screen messages and modern input (port additions)                    */
/* ===================================================================== */

static char osd_text[64];
static uint64_t osd_until_ns;

void osd_message(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    SDL_vsnprintf(osd_text, sizeof osd_text, fmt, ap);
    va_end(ap);
    osd_until_ns = SDL_GetTicksNS() + 2 * SDL_NS_PER_SECOND;
}

static void draw_osd(uint32_t *pix, int pitch, int w)
{
    if (!osd_text[0] || SDL_GetTicksNS() > osd_until_ns)
        return;
    int len = (int)strlen(osd_text), cw = w == 320 ? 8 : 9;
    int x0 = (w - len * cw) / 2, y0 = 4;
    for (int i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)osd_text[i];
        for (int gy = 0; gy < 16; gy++) {
            unsigned bits = font8x16[ch][gy];
            for (int gx = 0; gx < 8; gx++) {
                if (!(bits & (0x80 >> gx)))
                    continue;
                int px = x0 + i * cw + gx, py = y0 + gy;
                uint32_t *row = (uint32_t *)((char *)pix + py * pitch);
                if (px + 1 < w)
                    ((uint32_t *)((char *)pix + (py + 1) * pitch))[px + 1] = 0x000000;
                row[px] = 0xffff55;
            }
        }
    }
}

static struct {
    int w, a, s, d;
    int mouse_fire;
    float mouse_dx, turn_frac;
    float lx, ly, rx, lt, rt;
} in_state;

static float axis(Sint16 v)
{
    float f = v / 32767.0f;
    return f > 1 ? 1 : f < -1 ? -1 : f;
}

void input_poll(ModernInput *in)
{
    const float dz = 0.25f, push = 0.45f;
    float rx = SDL_fabsf(in_state.rx) < dz ? 0 : in_state.rx;
    in->forward = in_state.w || in_state.ly < -push;
    in->back = in_state.s || in_state.ly > push;
    in->strafe_left = in_state.a || in_state.lx < -push;
    in->strafe_right = in_state.d || in_state.lx > push;
    in->steer_left = in_state.rx < -0.6f;
    in->steer_right = in_state.rx > 0.6f;
    in->fire = in_state.mouse_fire || in_state.lt > 0.3f || in_state.rt > 0.3f;
    float t = in_state.mouse_dx * opt.mouse_sens + rx * SDL_fabsf(rx) * 40.0f + in_state.turn_frac;
    in->turn = (int)t;
    in_state.turn_frac = t - (float)in->turn;
    in_state.mouse_dx = 0;
}

/* Gamepad buttons send the scancode of the key they stand in for. */
static int pad_scancode(int button)
{
    switch (button) {
    case SDL_GAMEPAD_BUTTON_SOUTH: return 0x39;        /* A: Space (use / confirm) */
    case SDL_GAMEPAD_BUTTON_START: return 0x39;
    case SDL_GAMEPAD_BUTTON_NORTH: return 0x11;        /* Y: wipers (the original W) */
    case SDL_GAMEPAD_BUTTON_BACK: return 0x57;         /* F11, brightness */
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return 0x02;    /* weapons 1..6 */
    case SDL_GAMEPAD_BUTTON_DPAD_UP: return 0x03;
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return 0x04;
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return 0x05;
    case SDL_GAMEPAD_BUTTON_WEST: return 0x06;
    case SDL_GAMEPAD_BUTTON_EAST: return 0x07;
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return 0x3f;   /* F5 save */
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return 0x40;  /* F6 load */
    default: return 0;
    }
}

/* Scancodes go to the game's INT 9 handler. keyb only remembers the last
 * one and the game looks at it once per frame, so a tap whose press and
 * release both arrive in one sys_pump() would be invisible: such a release
 * is held back until the next pump. */
static unsigned char down_this_pump[128];
static uint8_t deferred[32];
static int ndeferred;

static void irq(int sc)
{
    if (!sc || !kbd_irq)
        return;
    if ((sc & 0x80) && down_this_pump[sc & 0x7f] && ndeferred < (int)sizeof deferred) {
        deferred[ndeferred++] = (uint8_t)sc;
        return;
    }
    if (!(sc & 0x80))
        down_this_pump[sc] = 1;
    kbd_irq((uint8_t)sc);
}

static void irq_begin_pump(void)
{
    memset(down_this_pump, 0, sizeof down_this_pump);
    int n = ndeferred;
    ndeferred = 0;
    for (int i = 0; i < n; i++)
        kbd_irq(deferred[i]);
}

/* Convert the current VGA screen to XRGB8888 (320x200 or 720x400). */
static void fill_pixels(uint32_t *pix, int pitch)
{
    if (cur_mode == 0x13) {
        uint32_t pal[256];
        for (int i = 0; i < 256; i++)
            pal[i] = dac_rgb(i);
        for (int y = 0; y < 200; y++) {
            uint32_t *row = (uint32_t *)((char *)pix + y * pitch);
            for (int x = 0; x < vram_w; x++)
                row[x] = pal[vram13[y * vram_w + x]];
        }
    } else {
        int blink_on = (SDL_GetTicks() / 266) & 1;  /* ~ 16 frames at 60 Hz */
        for (int cy = 0; cy < TEXT_H; cy++) {
            for (int cx = 0; cx < TEXT_W; cx++) {
                uint16_t cell = textbuf[cy * TEXT_W + cx];
                int ch = cell & 0xff, at = cell >> 8;
                uint32_t fg = dac_rgb(text_palreg[at & 15]);
                uint32_t bg = dac_rgb(text_palreg[(at >> 4) & 7]);
                if ((at & 0x80) && !blink_on)
                    fg = bg;
                for (int gy = 0; gy < 16; gy++) {
                    uint32_t *row = (uint32_t *)((char *)pix + (cy * 16 + gy) * pitch) + cx * 9;
                    unsigned bits = font8x16[ch][gy];
                    if (cx == cur_x && cy == cur_y && blink_on && gy >= 13 && gy <= 14)
                        bits = 0xff;
                    for (int gx = 0; gx < 8; gx++)
                        row[gx] = (bits & (0x80 >> gx)) ? fg : bg;
                    /* 9th column: line-drawing characters extend into it */
                    row[8] = (ch >= 0xc0 && ch <= 0xdf && (bits & 1)) ? fg : bg;
                }
            }
        }
    }
}

static void render_screen(void)
{
    uint32_t *pix;
    int pitch;
    SDL_Rect area = cur_mode == 0x13 ? (SDL_Rect){ 0, 0, vram_w, 200 } : (SDL_Rect){ 0, 0, 720, 400 };

    if (!SDL_LockTexture(tex_src, &area, (void **)&pix, &pitch))
        return;
    fill_pixels(pix, pitch);
    draw_osd(pix, pitch, area.w);
    SDL_UnlockTexture(tex_src);

    /* Sharp scaling: nearest-neighbour integer upscale, then a linear pass to
     * 4:3 (wider for a wide 3D view: 320 pixels span 4:3 of the height). */
    SDL_FRect src = { 0, 0, (float)area.w, (float)area.h };
    SDL_Texture *tex_sharp = cur_mode == 0x13 ? tex_sharp13 : tex_sharptx;
    SDL_FRect sharp = cur_mode == 0x13 ? (SDL_FRect){ 0, 0, 4.0f * area.w, 1000 } : (SDL_FRect){ 0, 0, 1440, 1200 };
    SDL_SetRenderTarget(renderer, tex_sharp);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);   /* no leftovers of a wider frame at the edge */
    SDL_RenderTexture(renderer, tex_src, &src, &sharp);
    SDL_SetRenderTarget(renderer, NULL);

    int ww, wh;
    SDL_GetCurrentRenderOutputSize(renderer, &ww, &wh);
    float aspect = cur_mode == 0x13 ? 4.0f / 3 * area.w / 320 : 4.0f / 3;
    float w = (float)ww, h = w / aspect;
    if (h > wh) { h = (float)wh; w = h * aspect; }
    SDL_FRect dst = { (ww - w) / 2, (wh - h) / 2, w, h };
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, tex_sharp, &sharp, &dst);
    SDL_RenderPresent(renderer);
}

int vga_view_columns(void)
{
    int ww, wh;
    if (opt.no_widescreen || !SDL_GetCurrentRenderOutputSize(renderer, &ww, &wh) || wh <= 0)
        return 320;
    /* 320 columns fill a 4:3 area; more columns for a wider window, up to 16:9 */
    int w = (int)SDL_lround(320.0 * ww * 3 / (4.0 * wh));
    return w < 320 ? 320 : w > 427 ? 427 : w;
}

void vga_present_frame(const unsigned char *buf, int w)
{
    vram_w = w;
    memcpy(vram13, buf, (size_t)w * 200);
    sys_pump();

    /* The DOS loop ran as fast as the (DOSBox-emulated) CPU allowed; pace it. */
    uint64_t now = SDL_GetTicksNS();
    uint64_t period = SDL_NS_PER_SECOND / (uint64_t)opt.game_hz;
    if (next_frame_ns == 0 || now > next_frame_ns + period * 4)
        next_frame_ns = now;
    next_frame_ns += period;
    if (next_frame_ns > now)
        SDL_DelayPrecise(next_frame_ns - now);
}

/* ===================================================================== */
/* conio                                                                  */
/* ===================================================================== */

static void con_scroll(void)
{
    memmove(textbuf, textbuf + TEXT_W, sizeof(uint16_t) * TEXT_W * (TEXT_H - 1));
    for (int i = 0; i < TEXT_W; i++)
        textbuf[(TEXT_H - 1) * TEXT_W + i] = (uint16_t)(0x20 | 0x07 << 8);
    cur_y = TEXT_H - 1;
}

static void con_put(int c, int attr, int is_stdio)
{
    if (c == '\n') {
        if (is_stdio)
            cur_x = 0;
        if (++cur_y >= TEXT_H)
            con_scroll();
        return;
    }
    if (c == '\r') { cur_x = 0; return; }
    if (cur_mode != 3)
        return;   /* BIOS teletype in mode 13h: nothing visible we care about */
    uint16_t *cell = &textbuf[cur_y * TEXT_W + cur_x];
    if (attr < 0)
        *cell = (uint16_t)((*cell & 0xff00) | (unsigned char)c);   /* TTY keeps the attribute */
    else
        *cell = (uint16_t)((attr << 8) | (unsigned char)c);
    if (++cur_x >= TEXT_W) {
        cur_x = 0;
        if (++cur_y >= TEXT_H)
            con_scroll();
    }
}

/* Strings are CP437 bytes, exactly as in the original binary. */
static void con_write(const char *s, int attr, int is_stdio)
{
    for (const unsigned char *p = (const unsigned char *)s; *p; p++)
        con_put(*p, attr, is_stdio);
}

void con_textcolor(int c) { text_attr = (text_attr & 0xf0) | (c & 0x8f); }
void con_textbackground(int c) { text_attr = (text_attr & 0x8f) | ((c & 7) << 4); }

void con_clrscr(void)
{
    for (int i = 0; i < TEXT_W * TEXT_H; i++)
        textbuf[i] = (uint16_t)(0x20 | text_attr << 8);
    cur_x = cur_y = 0;
}

int con_cprintf(const char *fmt, ...)
{
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    con_write(buf, text_attr, 0);
    return n;
}

int con_printf(const char *fmt, ...)
{
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    con_write(buf, -1, 1);
    return n;
}

/* ===================================================================== */
/* keyboard / timer                                                       */
/* ===================================================================== */

/* SDL scancode -> XT set 1 make code (extended keys without the E0 prefix,
 * which the game's handler never looked at). */
static int xt_scancode(SDL_Scancode s)
{
    if (s >= SDL_SCANCODE_A && s <= SDL_SCANCODE_Z) {
        static const unsigned char letters[26] = {
            0x1e, 0x30, 0x2e, 0x20, 0x12, 0x21, 0x22, 0x23, 0x17, 0x24, 0x25, 0x26, 0x32,
            0x31, 0x18, 0x19, 0x10, 0x13, 0x1f, 0x14, 0x16, 0x2f, 0x11, 0x2d, 0x15, 0x2c };
        return letters[s - SDL_SCANCODE_A];
    }
    if (s >= SDL_SCANCODE_1 && s <= SDL_SCANCODE_0)
        return 0x02 + (s - SDL_SCANCODE_1);
    if (s >= SDL_SCANCODE_F1 && s <= SDL_SCANCODE_F10)
        return 0x3b + (s - SDL_SCANCODE_F1);
    switch (s) {
    case SDL_SCANCODE_ESCAPE: return 0x01;
    case SDL_SCANCODE_MINUS: return 0x0c;
    case SDL_SCANCODE_EQUALS: return 0x0d;
    case SDL_SCANCODE_BACKSPACE: return 0x0e;
    case SDL_SCANCODE_TAB: return 0x0f;
    case SDL_SCANCODE_LEFTBRACKET: return 0x1a;
    case SDL_SCANCODE_RIGHTBRACKET: return 0x1b;
    case SDL_SCANCODE_RETURN: case SDL_SCANCODE_KP_ENTER: return 0x1c;
    case SDL_SCANCODE_LCTRL: case SDL_SCANCODE_RCTRL: return 0x1d;
    case SDL_SCANCODE_SEMICOLON: return 0x27;
    case SDL_SCANCODE_APOSTROPHE: return 0x28;
    case SDL_SCANCODE_GRAVE: return 0x29;
    case SDL_SCANCODE_LSHIFT: return 0x2a;
    case SDL_SCANCODE_BACKSLASH: return 0x2b;
    case SDL_SCANCODE_COMMA: return 0x33;
    case SDL_SCANCODE_PERIOD: return 0x34;
    case SDL_SCANCODE_SLASH: return 0x35;
    case SDL_SCANCODE_RSHIFT: return 0x36;
    case SDL_SCANCODE_KP_MULTIPLY: return 0x37;
    case SDL_SCANCODE_LALT: case SDL_SCANCODE_RALT: return 0x38;
    case SDL_SCANCODE_SPACE: return 0x39;
    case SDL_SCANCODE_CAPSLOCK: return 0x3a;
    case SDL_SCANCODE_F11: return 0x57;
    case SDL_SCANCODE_F12: return 0x58;
    case SDL_SCANCODE_UP: case SDL_SCANCODE_KP_8: return 0x48;
    case SDL_SCANCODE_DOWN: case SDL_SCANCODE_KP_2: return 0x50;
    case SDL_SCANCODE_LEFT: case SDL_SCANCODE_KP_4: return 0x4b;
    case SDL_SCANCODE_RIGHT: case SDL_SCANCODE_KP_6: return 0x4d;
    case SDL_SCANCODE_HOME: return 0x47;
    case SDL_SCANCODE_END: return 0x4f;
    case SDL_SCANCODE_PAGEUP: return 0x49;
    case SDL_SCANCODE_PAGEDOWN: return 0x51;
    case SDL_SCANCODE_INSERT: return 0x52;
    case SDL_SCANCODE_DELETE: return 0x53;
    default: return 0;
    }
}

static void toggle_fullscreen(void)
{
    opt.fullscreen = !opt.fullscreen;
    SDL_SetWindowFullscreen(window, opt.fullscreen);
}

/* ===================================================================== */
/* test harness: HP_SCRIPT="ms:scancode,ms:shot,..." (hex scancodes, times  */
/* from start), screenshots go to HP_SHOTDIR as BMP. Development aid only. */
/* ===================================================================== */

static void debug_script(void)
{
    static const char *p;
    static int init, shot_n;
    if (!init) {
        init = 1;
        p = SDL_getenv("HP_SCRIPT");
    }
    while (p && *p) {
        char *end;
        long t = strtol(p, &end, 10);
        if (*end != ':')
            { p = NULL; return; }
        if ((SDL_GetTicksNS() - t_start_ns) / 1000000 < (uint64_t)t)
            return;
        const char *arg = end + 1;
        if (!strncmp(arg, "shot", 4)) {
            int w = cur_mode == 0x13 ? vram_w : 720, h = cur_mode == 0x13 ? 200 : 400;
            SDL_Surface *surf = SDL_CreateSurface(w, h, SDL_PIXELFORMAT_XRGB8888);
            if (surf) {
                char path[1024];
                const char *dir = SDL_getenv("HP_SHOTDIR");
                fill_pixels(surf->pixels, surf->pitch);
                SDL_snprintf(path, sizeof path, "%s/shot_%03d.bmp", dir ? dir : ".", shot_n++);
                SDL_SaveBMP(surf, path);
                SDL_DestroySurface(surf);
            }
        } else if (!strncmp(arg, "quit", 4)) {
            sys_quit(0);
        } else if (arg[0] == '+' || arg[0] == '-') {   /* +w / -w: WASD held state */
            int v = arg[0] == '+';
            switch (arg[1]) {
            case 'w': in_state.w = v; break;
            case 'a': in_state.a = v; break;
            case 's': in_state.s = v; break;
            case 'd': in_state.d = v; break;
            case 'f': in_state.mouse_fire = v; break;
            default: break;
            }
        } else if (arg[0] == 'm') {   /* m<dx>: mouse motion */
            in_state.mouse_dx += (float)atof(arg + 1);
        } else {
            int sc = (int)strtol(arg, NULL, 16);
            if (kbd_irq)
                kbd_irq((uint8_t)sc);
        }
        p = strchr(arg, ',');
        if (p)
            p++;
    }
}

void sys_pump(void)
{
    SDL_Event ev;
    irq_begin_pump();
    debug_script();
    while (SDL_PollEvent(&ev)) {
        switch (ev.type) {
        case SDL_EVENT_QUIT:
            sys_quit(0);
            break;
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP: {
            if (ev.type == SDL_EVENT_KEY_DOWN && ev.key.scancode == SDL_SCANCODE_RETURN && (ev.key.mod & SDL_KMOD_ALT)) {
                toggle_fullscreen();
                break;
            }
            if (ev.key.repeat)
                break;   /* typematic repeats re-send the same make code: no-op for the game */
            int down = ev.type == SDL_EVENT_KEY_DOWN;
            /* Ctrl+F11 / Ctrl+F12: slower / faster, like DOSBox's cycle keys
             * that menu.pcx advertises */
            if ((ev.key.scancode == SDL_SCANCODE_F11 || ev.key.scancode == SDL_SCANCODE_F12) &&
                (ev.key.mod & SDL_KMOD_CTRL)) {
                if (down) {
                    opt.game_hz += ev.key.scancode == SDL_SCANCODE_F12 ? 5 : -5;
                    if (opt.game_hz < 10) opt.game_hz = 10;
                    if (opt.game_hz > 120) opt.game_hz = 120;
                    osd_message("Szybkosc gry: %d", opt.game_hz);
                }
                break;
            }
            /* WASD move/strafe; the original W (wipers) moves to E */
            switch (ev.key.scancode) {
            case SDL_SCANCODE_W: in_state.w = down; continue;
            case SDL_SCANCODE_A: in_state.a = down; continue;
            case SDL_SCANCODE_S: in_state.s = down; continue;
            case SDL_SCANCODE_D: in_state.d = down; continue;
            case SDL_SCANCODE_E: irq(down ? 0x11 : 0x91); continue;
            default: break;
            }
            int sc = xt_scancode(ev.key.scancode);
            irq(down ? sc : sc | 0x80);
            break;
        }
        case SDL_EVENT_MOUSE_MOTION:
            in_state.mouse_dx += ev.motion.xrel;
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            int down = ev.type == SDL_EVENT_MOUSE_BUTTON_DOWN;
            if (ev.button.button == SDL_BUTTON_LEFT)
                in_state.mouse_fire = down;
            else if (ev.button.button == SDL_BUTTON_RIGHT)
                irq(down ? 0x39 : 0xb9);
            break;
        }
        case SDL_EVENT_GAMEPAD_ADDED:
            SDL_OpenGamepad(ev.gdevice.which);
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            SDL_CloseGamepad(SDL_GetGamepadFromID(ev.gdevice.which));
            memset(&in_state.lx, 0, sizeof(float) * 5);
            break;
        case SDL_EVENT_GAMEPAD_AXIS_MOTION: {
            float v = axis(ev.gaxis.value);
            switch (ev.gaxis.axis) {
            case SDL_GAMEPAD_AXIS_LEFTX: in_state.lx = v; break;
            case SDL_GAMEPAD_AXIS_LEFTY: in_state.ly = v; break;
            case SDL_GAMEPAD_AXIS_RIGHTX: in_state.rx = v; break;
            case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: in_state.lt = v; break;
            case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: in_state.rt = v; break;
            default: break;
            }
            break;
        }
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        case SDL_EVENT_GAMEPAD_BUTTON_UP: {
            int sc = pad_scancode(ev.gbutton.button);
            if (sc)
                irq(ev.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN ? sc : sc | 0x80);
            break;
        }
        default:
            break;
        }
    }
    render_screen();
}

void sys_idle(void)
{
    sys_pump();
    SDL_Delay(1);
}

int retrace_count(void)
{
    return (int)((SDL_GetTicksNS() - t_start_ns) * 70 / SDL_NS_PER_SECOND);
}

long dos_clock(void)
{
    return (long)((SDL_GetTicksNS() - t_start_ns) * DOS_CLOCKS_PER_SEC / SDL_NS_PER_SECOND);
}

/* Busy-wait helper for the Allegro-style vsync stepping below. */
static void wait_retrace(void)
{
    int r = retrace_count();
    while (retrace_count() == r) {
        sys_pump();
        SDL_Delay(1);
    }
}

void get_pallete(PALLETE p) { memcpy(p, vga_dac, sizeof vga_dac); }
void set_pallete(PALLETE p) { memcpy(vga_dac, p, sizeof vga_dac); sys_pump(); }

void fade_out(int speed)
{
    /* Allegro 3.0: fade_interpolate() from the current palette to black,
     * advancing `speed` of 64 steps per retrace. */
    PALLETE from;
    get_pallete(from);
    for (int c = 64 - speed; c > 0; c -= speed) {
        wait_retrace();
        for (int i = 0; i < 256; i++)
            for (int j = 0; j < 3; j++)
                vga_dac[i][j] = (unsigned char)(from[i][j] * c / 64);
    }
    memset(vga_dac, 0, sizeof vga_dac);
    sys_pump();
}

/* ===================================================================== */
/* samples                                                                 */
/* ===================================================================== */

#define MIX_RATE   44100
#define MAX_VOICES 16

typedef struct {
    char name[64];
    int16_t *pcm;
    int len, rate;    /* length in frames */
    int channels;     /* 1, or 2 for stereo music replacements */
} SampleData;

struct SAMPLE { SampleData *data; };

typedef struct {
    SAMPLE *spl;
    int64_t pos;      /* 32.32 fixed point */
    int64_t step;
    int lvol, rvol;   /* 0..256 */
    int loop;
    uint32_t age;
} Voice;

static SDL_AudioStream *audio;
static Voice voices[MAX_VOICES];
static uint32_t voice_age;
static SampleData *sample_cache[256];
static int sample_cache_n;

static void SDLCALL audio_cb(void *ud, SDL_AudioStream *stream, int additional, int total)
{
    (void)ud; (void)total;
    int16_t out[1024 * 2];
    while (additional > 0) {
        int frames = additional / 4;
        if (frames > 1024) frames = 1024;
        if (frames <= 0) break;
        int32_t mix[1024 * 2];
        memset(mix, 0, sizeof(int32_t) * frames * 2);
        for (int v = 0; v < MAX_VOICES; v++) {
            Voice *vo = &voices[v];
            if (!vo->spl) continue;
            SampleData *d = vo->spl->data;
            for (int i = 0; i < frames; i++) {
                int idx = (int)(vo->pos >> 32);
                if (idx >= d->len) {
                    if (!vo->loop) { vo->spl = NULL; break; }
                    vo->pos -= (int64_t)d->len << 32;
                    idx = (int)(vo->pos >> 32);
                }
                int sl, sr;
                if (d->channels == 2) {
                    sl = d->pcm[idx * 2];
                    sr = d->pcm[idx * 2 + 1];
                } else {
                    sl = sr = d->pcm[idx];
                }
                mix[i * 2] += sl * vo->lvol >> 8;
                mix[i * 2 + 1] += sr * vo->rvol >> 8;
                vo->pos += vo->step;
            }
        }
        for (int i = 0; i < frames * 2; i++)
            out[i] = (int16_t)(mix[i] > 32767 ? 32767 : mix[i] < -32768 ? -32768 : mix[i]);
        SDL_PutAudioStreamData(stream, out, frames * 4);
        additional -= frames * 4;
    }
}

/* stb_vorbis.c (src/thirdparty, public domain) */
int stb_vorbis_decode_memory(const unsigned char *mem, int len, int *channels, int *sample_rate, short **output);

static void *read_file(const char *name, long *size)
{
    FILE *f = dos_fopen(name, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    void *raw = sz > 0 ? malloc((size_t)sz) : NULL;
    if (!raw || fread(raw, 1, (size_t)sz, f) != (size_t)sz) {
        fclose(f);
        free(raw);
        return NULL;
    }
    fclose(f);
    *size = sz;
    return raw;
}

static SampleData *sample_data(const char *name)
{
    for (int i = 0; i < sample_cache_n; i++)
        if (!strcmp(sample_cache[i]->name, name))
            return sample_cache[i];

    /* port: an .ogg next to the requested .wav replaces it (the bundled
     * music is Ogg Vorbis to keep the download small) */
    SDL_AudioSpec spec;
    Uint8 *buf = NULL;
    Uint32 len = 0;
    long sz;
    void *raw = NULL;
    size_t n = strlen(name);
    if (n > 4 && !SDL_strcasecmp(name + n - 4, ".wav")) {
        char ogg[256];
        SDL_snprintf(ogg, sizeof ogg, "%.*s.ogg", (int)(n - 4), name);
        raw = read_file(ogg, &sz);
    }
    if (raw) {
        int ch, rate;
        short *pcm;
        int frames = stb_vorbis_decode_memory(raw, (int)sz, &ch, &rate, &pcm);
        free(raw);
        if (frames <= 0)
            return NULL;
        spec = (SDL_AudioSpec){ SDL_AUDIO_S16, ch, rate };
        len = (Uint32)frames * (Uint32)ch * 2;
        buf = SDL_malloc(len);
        if (buf)
            memcpy(buf, pcm, len);
        free(pcm);
        if (!buf)
            return NULL;
    } else {
        raw = read_file(name, &sz);
        if (!raw)
            return NULL;
        if (!SDL_LoadWAV_IO(SDL_IOFromConstMem(raw, (size_t)sz), true, &spec, &buf, &len)) {
            free(raw);
            return NULL;
        }
        free(raw);
    }

    /* Convert to S16 at the sample's own rate (pitch is applied while
     * mixing); mono stays mono, anything with more channels becomes stereo. */
    int ch = spec.channels >= 2 ? 2 : 1;
    SDL_AudioSpec want = { SDL_AUDIO_S16, ch, spec.freq };
    Uint8 *conv;
    int conv_len;
    if (!SDL_ConvertAudioSamples(&spec, buf, (int)len, &want, &conv, &conv_len)) {
        SDL_free(buf);
        return NULL;
    }
    SDL_free(buf);

    SampleData *d = calloc(1, sizeof *d);
    SDL_strlcpy(d->name, name, sizeof d->name);
    d->pcm = (int16_t *)conv;
    d->channels = ch;
    d->len = conv_len / (2 * ch);
    d->rate = spec.freq;
    if (sample_cache_n < (int)(sizeof sample_cache / sizeof *sample_cache))
        sample_cache[sample_cache_n++] = d;
    return d;
}

SAMPLE *load_sample(const char *name)
{
    /* Allegro returned a fresh SAMPLE per call (the game leaks them on every
     * weapon switch); keep separate handles but share the decoded audio. */
    SampleData *d = sample_data(name);
    if (!d)
        return NULL;
    SAMPLE *s = malloc(sizeof *s);
    s->data = d;
    return s;
}

void play_sample(SAMPLE *spl, int vol, int pan, int freq, int loop)
{
    if (!spl || !audio)
        return;
    SDL_LockAudioStream(audio);
    /* A free voice, else the oldest one-shot sound. Looping sounds (music,
     * engine) are only taken when every voice loops, so a burst of shots
     * can't silence the music. */
    int best = -1;
    for (int v = 0; v < MAX_VOICES; v++) {
        if (!voices[v].spl) { best = v; break; }
        if (!voices[v].loop && (best < 0 || voices[v].age < voices[best].age)) best = v;
    }
    if (best < 0) {
        best = 0;
        for (int v = 1; v < MAX_VOICES; v++)
            if (voices[v].age < voices[best].age) best = v;
    }
    Voice *vo = &voices[best];
    vo->spl = spl;
    vo->pos = 0;
    vo->step = (int64_t)(((double)spl->data->rate * freq / 1000.0 / MIX_RATE) * 4294967296.0);
    /* centre pan plays at full volume on both sides */
    int l = (255 - pan) * 2, r = pan * 2;
    if (l > 255) l = 255;
    if (r > 255) r = 255;
    vo->lvol = vol * l / 255;
    vo->rvol = vol * r / 255;
    vo->loop = loop;
    vo->age = ++voice_age;
    SDL_UnlockAudioStream(audio);
}

void stop_all_samples(void)
{
    if (!audio)
        return;
    SDL_LockAudioStream(audio);
    for (int v = 0; v < MAX_VOICES; v++)
        voices[v].spl = NULL;
    SDL_UnlockAudioStream(audio);
}

const char *sample_name(const SAMPLE *spl)
{
    return spl ? spl->data->name : NULL;
}

void stop_sample(SAMPLE *spl)
{
    if (!spl || !audio)
        return;
    SDL_LockAudioStream(audio);
    for (int v = 0; v < MAX_VOICES; v++)
        if (voices[v].spl == spl)
            voices[v].spl = NULL;
    SDL_UnlockAudioStream(audio);
}

/* ===================================================================== */
/* PCX screen + FLI                                                         */
/* ===================================================================== */

void show_pcx_screen(const char *name, PALLETE pal)
{
    FILE *f = dos_fopen(name, "rb");
    if (!f)
        return;
    unsigned char hdr[128];
    if (fread(hdr, 1, 128, f) != 128) { fclose(f); return; }
    int w = (hdr[8] | hdr[9] << 8) - (hdr[4] | hdr[5] << 8) + 1;
    int h = (hdr[10] | hdr[11] << 8) - (hdr[6] | hdr[7] << 8) + 1;
    int bpl = hdr[66] | hdr[67] << 8;
    unsigned char *img = calloc((size_t)bpl, (size_t)h);
    for (int y = 0; y < h; y++) {
        int x = 0;
        while (x < bpl) {
            int c = fgetc(f), n = 1;
            if (c == EOF) break;
            if ((c & 0xc0) == 0xc0) { n = c & 0x3f; c = fgetc(f); }
            while (n-- > 0 && x < bpl)
                img[y * bpl + x++] = (unsigned char)c;
        }
    }
    fseek(f, -768, SEEK_END);
    for (int i = 0; i < 256; i++)
        for (int j = 0; j < 3; j++)
            pal[i][j] = (unsigned char)(fgetc(f) >> 2);
    fclose(f);

    vga_setmode(0x13);   /* set_gfx_mode(GFX_VGA, 320, 200) */
    int ox = (320 - w) / 2, oy = (200 - h) / 2;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            if (x + ox >= 0 && x + ox < 320 && y + oy >= 0 && y + oy < 200)
                vram13[(y + oy) * 320 + x + ox] = img[y * bpl + x];
    free(img);
    sys_pump();
}

static int rd16(const unsigned char *p) { return p[0] | p[1] << 8; }
static long rd32(const unsigned char *p) { return (long)p[0] | (long)p[1] << 8 | (long)p[2] << 16 | (long)p[3] << 24; }

static void fli_chunk(int type, const unsigned char *d, long size, int w, int h)
{
    unsigned char *scr = vram13;
    (void)size;
    switch (type) {
    case 4: case 11: {          /* COLOR_256 / COLOR_64 */
        int packets = rd16(d), idx = 0;
        d += 2;
        while (packets--) {
            idx += *d++;
            int n = *d++;
            if (n == 0) n = 256;
            for (int i = 0; i < n && idx < 256; i++, idx++, d += 3)
                for (int j = 0; j < 3; j++)
                    vga_dac[idx][j] = (unsigned char)(type == 4 ? d[j] >> 2 : d[j] & 63);
        }
        break;
    }
    case 12: {                  /* LC */
        int y = rd16(d), lines = rd16(d + 2);
        d += 4;
        while (lines-- && y < h) {
            int packets = *d++, x = 0;
            while (packets--) {
                x += *d++;
                int n = (signed char)*d++;
                if (n > 0) { while (n--) { if (x < w) scr[y * 320 + x] = *d; x++; d++; } }
                else { unsigned char c = *d++; n = -n; while (n--) { if (x < w) scr[y * 320 + x] = c; x++; } }
            }
            y++;
        }
        break;
    }
    case 7: {                   /* FLC SS2 word delta */
        int lines = rd16(d), y = 0;
        d += 2;
        while (lines > 0 && y < h) {
            int op = (int16_t)rd16(d);
            d += 2;
            if (op < 0) {
                if (op & 0x4000) y += -op;
                else if (y < h) scr[y * 320 + w - 1] = (unsigned char)op;
                continue;
            }
            int x = 0;
            while (op--) {
                x += *d++;
                int n = (signed char)*d++;
                if (n > 0) { while (n--) { if (x + 1 < w) { scr[y * 320 + x] = d[0]; scr[y * 320 + x + 1] = d[1]; } x += 2; d += 2; } }
                else { unsigned char a = d[0], b = d[1]; d += 2; n = -n; while (n--) { if (x + 1 < w) { scr[y * 320 + x] = a; scr[y * 320 + x + 1] = b; } x += 2; } }
            }
            y++;
            lines--;
        }
        break;
    }
    case 13:                    /* BLACK */
        memset(scr, 0, 64000);
        break;
    case 15:                    /* BRUN */
        for (int y = 0; y < h; y++) {
            int x = 0;
            d++;   /* packet count, unreliable */
            while (x < w) {
                int n = (signed char)*d++;
                if (n > 0) { unsigned char c = *d++; while (n--) { if (x < w) scr[y * 320 + x] = c; x++; } }
                else { n = -n; while (n--) { if (x < w) scr[y * 320 + x] = *d; x++; d++; } }
            }
        }
        break;
    case 16:                    /* COPY */
        for (int y = 0; y < h; y++)
            memcpy(scr + y * 320, d + y * w, (size_t)w);
        break;
    default:
        break;
    }
}

void play_fli(const char *name)
{
    FILE *f = dos_fopen(name, "rb");
    if (!f)
        return;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *buf = malloc((size_t)sz);
    if (fread(buf, 1, (size_t)sz, f) != (size_t)sz) { fclose(f); free(buf); return; }
    fclose(f);

    int magic = rd16(buf + 4), frames = rd16(buf + 6), w = rd16(buf + 8), h = rd16(buf + 10);
    double frame_ms = magic == 0xaf12 ? (double)rd32(buf + 16) : rd16(buf + 16) * 1000.0 / 70.0;
    if (w > 320) w = 320;
    if (h > 200) h = 200;
    long p = magic == 0xaf12 ? rd32(buf + 80) : 128;
    uint64_t t = SDL_GetTicksNS();

    for (int fr = 0; fr < frames && p + 16 <= sz; fr++) {
        long fsize = rd32(buf + p);
        if (rd16(buf + p + 4) == 0xf1fa) {
            int chunks = rd16(buf + p + 6);
            long c = p + 16;
            while (chunks-- && c + 6 <= sz) {
                long csize = rd32(buf + c);
                fli_chunk(rd16(buf + c + 4), buf + c + 6, csize - 6, w, h);
                c += csize;
            }
        }
        p += fsize;
        t += (uint64_t)(frame_ms * 1e6);
        while (SDL_GetTicksNS() < t) {
            sys_pump();
            SDL_Delay(2);
        }
    }
    free(buf);
    sys_pump();
}

/* ===================================================================== */
/* files                                                                   */
/* ===================================================================== */

static char save_path[1024];

const char *save_dir(void) { return save_path; }

/* Directory listings for the case-insensitive lookup. The data directory
 * never changes while the game runs, and listing it for every one of the
 * ~200 files a mission loads was slow (seconds under Wine). */
static struct {
    char dir[1024];
    char **list;
} dir_cache[8];

static int dir_cache_has(char **list)
{
    for (int i = 0; i < (int)SDL_arraysize(dir_cache); i++)
        if (dir_cache[i].list == list)
            return 1;
    return 0;
}

static char **list_dir(const char *dir)
{
    int i;
    for (i = 0; i < (int)SDL_arraysize(dir_cache) && dir_cache[i].list; i++)
        if (!strcmp(dir_cache[i].dir, dir))
            return dir_cache[i].list;
    char **list = SDL_GlobDirectory(dir, NULL, 0, NULL);
    if (list && i < (int)SDL_arraysize(dir_cache)) {
        SDL_strlcpy(dir_cache[i].dir, dir, sizeof dir_cache[i].dir);
        dir_cache[i].list = list;
    }
    return list;
}

static int find_ci(const char *dir, const char *name, char *out, size_t outsz)
{
    char **list = list_dir(dir);
    int found = 0;
    if (list) {
        for (char **e = list; *e; e++) {
            if (!SDL_strcasecmp(*e, name)) {
                SDL_snprintf(out, outsz, "%s/%s", dir, *e);
                found = 1;
                break;
            }
        }
        if (!dir_cache_has(list))
            SDL_free(list);
    }
    if (!found)
        SDL_snprintf(out, outsz, "%s/%s", dir, name);
    return found;
}

/* fopen() with a UTF-8 path: Windows' fopen uses the ANSI code page, which
 * breaks e.g. a user profile folder with Polish letters. */
static FILE *fopen_u8(const char *path, const char *mode)
{
#ifdef _WIN32
    wchar_t *wpath = (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", path, SDL_strlen(path) + 1);
    wchar_t *wmode = (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", mode, SDL_strlen(mode) + 1);
    FILE *f = wpath && wmode ? _wfopen(wpath, wmode) : NULL;
    SDL_free(wpath);
    SDL_free(wmode);
    return f;
#else
    return fopen(path, mode);
#endif
}

FILE *dos_fopen(const char *name, const char *mode)
{
    char rel[512], path[1024], cur[1024];
    SDL_strlcpy(rel, name, sizeof rel);
    for (char *c = rel; *c; c++)
        if (*c == '\\') *c = '/';
    const char *r = rel;
    if (!SDL_strncasecmp(r, "dane/", 5))
        r += 5;

    size_t n = strlen(r);
    if (n > 4 && !SDL_strcasecmp(r + n - 4, ".sav")) {
        /* progress markers go to the per-user save directory */
        char lower[256];
        SDL_strlcpy(lower, r, sizeof lower);
        for (char *c = lower; *c; c++) *c = (char)tolower((unsigned char)*c);
        SDL_snprintf(path, sizeof path, "%s%s", save_path, lower);
        return fopen_u8(path, mode);
    }

    SDL_strlcpy(cur, opt.data_dir, sizeof cur);
    char tmp[512];
    SDL_strlcpy(tmp, r, sizeof tmp);
    char *save = NULL;
    for (char *tok = SDL_strtok_r(tmp, "/", &save); tok; tok = SDL_strtok_r(NULL, "/", &save)) {
        find_ci(cur, tok, path, sizeof path);
        SDL_strlcpy(cur, path, sizeof cur);
    }
    return fopen_u8(cur, mode);
}

/* ===================================================================== */
/* init                                                                     */
/* ===================================================================== */

static int has_data(const char *dir)
{
    char p[1024];
    SDL_snprintf(p, sizeof p, "%s", dir);
    char **list = SDL_GlobDirectory(p, "*", SDL_GLOB_CASEINSENSITIVE, NULL);
    int ok = 0;
    if (list) {
        for (char **e = list; *e; e++)
            if (!SDL_strcasecmp(*e, "pal.dat")) ok = 1;
        SDL_free(list);
    }
    return ok;
}

static const char *find_data_dir(void)
{
    static char buf[1024];
    const char *base = SDL_GetBasePath();
    /* data/ is the port's own layout (the original DANE folder); ../data is
     * this repository's when running from a build directory; the rest find
     * an original install. */
    const char *cands[] = { "data", "../data", "DANE", "Data/DANE" };
    for (int pass = 0; pass < 2; pass++) {
        for (size_t i = 0; i < sizeof cands / sizeof *cands; i++) {
            SDL_snprintf(buf, sizeof buf, "%s%s", pass == 0 ? (base ? base : "") : "", cands[i]);
            if (has_data(buf))
                return buf;
        }
    }
    return NULL;
}

static void usage(void)
{
    SDL_Log("usage: hotline-pabianitze [--data DIR] [--fps N] [--fullscreen] [--scale N] [--width W] [--height H] [--mouse-sens F] [--no-widescreen] [--mission 2..7]");
}

int sys_init(int argc, char **argv)
{
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--data") && i + 1 < argc) opt.data_dir = argv[++i];
        else if (!strcmp(argv[i], "--fps") && i + 1 < argc) opt.game_hz = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--scale") && i + 1 < argc) opt.scale = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--width") && i + 1 < argc) opt.win_w = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--height") && i + 1 < argc) opt.win_h = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--fullscreen")) opt.fullscreen = 1;
        else if (!strcmp(argv[i], "--no-widescreen")) opt.no_widescreen = 1;
        else if (!strcmp(argv[i], "--mouse-sens") && i + 1 < argc) opt.mouse_sens = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--mission") && i + 1 < argc) opt.mission = atoi(argv[++i]);
        else { usage(); return 0; }
    }
    if (opt.game_hz < 5) opt.game_hz = 5;
    if (opt.scale < 1) opt.scale = 1;
    /* one of --width / --height alone gives the other at 4:3 */
    if (opt.win_w > 0 && opt.win_h <= 0) opt.win_h = opt.win_w * 3 / 4;
    if (opt.win_h > 0 && opt.win_w <= 0) opt.win_w = opt.win_h * 4 / 3;
    if (opt.win_w <= 0) { opt.win_w = 320 * opt.scale; opt.win_h = 240 * opt.scale; }

    /* scripted test runs (HP_SCRIPT) must not see real gamepads */
    SDL_InitFlags pads = SDL_getenv("HP_SCRIPT") ? 0 : SDL_INIT_GAMEPAD;
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | pads)) {
        SDL_Log("SDL_Init: %s", SDL_GetError());
        return 0;
    }
    if (!opt.data_dir)
        opt.data_dir = find_data_dir();
    if (!opt.data_dir || !has_data(opt.data_dir)) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Hotline Pabianitze",
            "Original game data not found.\nPut the data/ folder next to the executable, or pass --data <path>.", NULL);
        return 0;
    }

    char *pref = SDL_GetPrefPath("Wykop GameDev", "Hotline Pabianitze");
    SDL_strlcpy(save_path, pref ? pref : "./", sizeof save_path);
    SDL_free(pref);

    if (!SDL_CreateWindowAndRenderer("Hotline Pabianitze", opt.win_w, opt.win_h, SDL_WINDOW_RESIZABLE,
                                     &window, &renderer)) {
        SDL_Log("window: %s", SDL_GetError());
        return 0;
    }
    SDL_SetRenderVSync(renderer, 0);
    SDL_HideCursor();
    SDL_SetWindowRelativeMouseMode(window, true);
    if (opt.fullscreen) {   /* as if Alt+Enter was pressed: leaving it restores the window size */
        SDL_SetWindowFullscreen(window, true);
        SDL_SyncWindow(window);
    }
    tex_src = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, 720, 400);
    SDL_SetTextureScaleMode(tex_src, SDL_SCALEMODE_NEAREST);
    tex_sharp13 = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_TARGET, 4 * MAX_SCR_W, 1000);
    tex_sharptx = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_TARGET, 1440, 1200);
    SDL_SetTextureScaleMode(tex_sharp13, SDL_SCALEMODE_LINEAR);
    SDL_SetTextureScaleMode(tex_sharptx, SDL_SCALEMODE_LINEAR);

    SDL_AudioSpec spec = { SDL_AUDIO_S16, 2, MIX_RATE };
    audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, audio_cb, NULL);
    if (audio)
        SDL_ResumeAudioStreamDevice(audio);
    else
        SDL_Log("audio disabled: %s", SDL_GetError());

    t_start_ns = SDL_GetTicksNS();
    vga_setmode(3);
    return 1;
}

void sys_shutdown(void)
{
    if (audio) SDL_DestroyAudioStream(audio);
    SDL_Quit();
}

void sys_quit(int code)
{
    sys_shutdown();
    exit(code);
}
