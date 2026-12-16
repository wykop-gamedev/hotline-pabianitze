/*
 * Platform layer: stands in for the DOS / DJGPP / Allegro 3.0 services the
 * original START.EXE used (VGA mode 13h + text mode, the INT 9 keyboard IRQ,
 * Allegro's retrace counter, samples, FLI playback and DOS file access).
 */
#ifndef HP_PLATFORM_H
#define HP_PLATFORM_H

#include <stdio.h>
#include <stdint.h>

/* ---- startup / options ------------------------------------------------- */

typedef struct {
    const char *data_dir;   /* directory holding the game files (data/) */
    int game_hz;            /* frames per second of the main game loop */
    int fullscreen;
    int scale;              /* initial window scale (x 320x240) */
    int win_w, win_h;       /* --width / --height: initial window size, overrides scale */
    float mouse_sens;       /* angle units (1920 per turn) per mouse count */
    int mission;            /* --mission N: start straight at mission N (testing) */
    int no_widescreen;      /* --no-widescreen: always the original 4:3 view */
} PlatformOptions;

extern PlatformOptions opt;

int  sys_init(int argc, char **argv);
void sys_shutdown(void);
/* Process pending OS events (feeds the keyboard IRQ) and redraw the screen.
 * The original busy-waited on IRQ-driven globals; every such loop in the port
 * calls this so input keeps flowing. */
void sys_pump(void);
void sys_idle(void);       /* sys_pump() + yield: body of every busy-wait loop */
void sys_quit(int code);   /* exit() replacement: tears down SDL first */

/* ---- VGA --------------------------------------------------------------- */

extern unsigned char vga_dac[256][3];   /* 6-bit DAC, like ports 0x3c8/0x3c9 */
#define MAX_SCR_W 428                   /* port: widest frame, 16:9 */

void vga_setmode(int mode);             /* 0x13 or 3, like INT 10h AH=0 */
int  vga_mode(void);
/* dosmemput(buf, 64000, 0xA0000): copy a frame into VRAM and show it.
 * Paced to opt.game_hz since the original loop ran unthrottled. The port's
 * frame can be wider than 320 (w x 200, shown wider than 4:3); the next
 * vga_setmode() goes back to 320. */
void vga_present_frame(const unsigned char *buf, int w);
/* Width for the 3D view that fills the window, 320 (4:3) up to 427 (16:9). */
int  vga_view_columns(void);
unsigned char *vga_vram(void);          /* direct 320x200 mode 13h VRAM */

/* ---- conio text mode ---------------------------------------------------- */

void con_textcolor(int c);
void con_textbackground(int c);
void con_clrscr(void);
int  con_cprintf(const char *fmt, ...);  /* conio: '\n' is a bare line feed */
int  con_printf(const char *fmt, ...);   /* stdio: '\n' is CR+LF, attribute kept */

/* ---- modern controls (port addition) ---------------------------------------- */

/* WASD, mouse and gamepad. The original keys still go through kbd_irq as XT
 * scancodes; these are the extra, held-state inputs, read once per frame. */
typedef struct {
    int forward, back;          /* W/S, left stick Y */
    int strafe_left, strafe_right;  /* A/D, left stick X */
    int steer_left, steer_right;    /* right stick X pushed far */
    int fire;                   /* left mouse button, triggers */
    int turn;                   /* mouse / right stick since last poll (+ = right) */
} ModernInput;
void input_poll(ModernInput *in);

/* Short on-screen message drawn over the picture (saves, speed changes). */
void osd_message(const char *fmt, ...);

/* ---- keyboard / timer ---------------------------------------------------- */

/* Called for every XT set-1 scancode byte, like the INT 9 handler. */
extern void (*kbd_irq)(uint8_t scancode);
int retrace_count(void);                /* Allegro's 70 Hz retrace counter */
long dos_clock(void);                   /* DJGPP clock(), CLOCKS_PER_SEC = 91 */
#define DOS_CLOCKS_PER_SEC 91

/* ---- Allegro-style palette helpers ----------------------------------------- */

typedef unsigned char PALLETE[256][3];
void get_pallete(PALLETE p);
void set_pallete(PALLETE p);
void fade_out(int speed);

/* ---- Allegro-style samples ------------------------------------------------- */

typedef struct SAMPLE SAMPLE;
SAMPLE *load_sample(const char *name);
void play_sample(SAMPLE *spl, int vol, int pan, int freq, int loop);
void stop_sample(SAMPLE *spl);
void stop_all_samples(void);
const char *sample_name(const SAMPLE *spl);   /* the name it was loaded with */

/* ---- misc Allegro ------------------------------------------------------- */

/* load_bitmap() + blit() of a 320x200 PCX centred on the screen (menu). */
void show_pcx_screen(const char *name, PALLETE pal);
void play_fli(const char *name);

/* ---- files -------------------------------------------------------------- */

/* fopen() for the game's "dane/..." paths: case-insensitive lookup inside
 * opt.data_dir; *.sav markers live in the user's save directory instead. */
FILE *dos_fopen(const char *name, const char *mode);
const char *save_dir(void);

#endif
