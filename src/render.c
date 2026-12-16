/*
 * Renderer and per-frame world logic from START.EXE:
 * ray_cast (walls, floor, skyline, HUD, vehicle cockpits, scripted events),
 * sort_sprites, draw_sprite, draw_monster, move_fire_ball,
 * check_bullet_collison_with_monster, monster_move, map.
 */
#include "hp.h"

#include <math.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#define ANGLE_STEP 0.00327249234791667   /* 2*pi / 1920 */
#define ANGLE_EPS  0.0003272

/* (int)double the way the x87 FIST instruction does it: out-of-range values
 * (including inf from a division by zero) give 0x80000000 instead of UB. */
static inline int ftoi(double d)
{
    if (!(d > -2147483649.0 && d < 2147483648.0))
        return INT_MIN;
    return (int)d;
}

int scr_w = 320, scr_c = 160;
/* Column where the original's 320-wide HUD layout starts in the (possibly
 * wider) frame: centred, or 0 / scr_w - 320 for the corner-anchored parts. */
static long hud_x;

/* Bounds-checked frame buffer write for the HUD/overlay code, which in the
 * original could scribble just outside off_scr. Offsets are in the original
 * 320x200 layout and land in its 4:3 area of the frame. */
static inline void put(long off, unsigned char c)
{
    if (off >= 0 && off < 64000)
        off_scr[(off / 320) * scr_w + off % 320 + hud_x] = c;
}

/* Port: width of the next frames' 3D view (320..MAX_SCR_W). */
void set_view_width(int w)
{
    scr_w = w;
    scr_c = w / 2;
    hud_x = (w - 320) / 2;
}

/* The same for the 3D view, whose offsets are already scr_w-based. */
static inline void put3d(long off, unsigned char c)
{
    if (off >= 0 && off < (long)scr_w * 200)
        off_scr[off] = c;
}

/* world[x][y] with the original's flat-array semantics for neighbour reads */
static inline int *cell(int cx, int cy)
{
    static int dummy;
    long i = (long)cx * 31 + cy;
    if (i < 0 || i >= 31 * 31) { dummy = 0; return &dummy; }
    return &world[0][0] + i;
}

static inline int *cell1(int cx, int cy)
{
    static int dummy;
    long i = (long)cx * 31 + cy;
    if (i < 0 || i >= 31 * 31) { dummy = 0; return &dummy; }
    return &world1[0][0] + i;
}

/* ====================================================================== */
/* monster_move__FP8Tmonster @ 0x127ac                                      */
/* ====================================================================== */

void monster_move(Tmonster *mon)
{
    double dx = cos((6.28 * (double)mon->angle) / 1920.0) * 5.0;
    double dy = sin((6.28 * (double)mon->angle) / 1920.0) * 5.0;
    int ox = mon->x, oy = mon->y;

    mon->x += (int)dx;
    mon->y += (int)dy;
    int cx = mon->x / 128, cy = mon->y / 128;
    int fx = mon->x & 0x7f, fy = mon->y & 0x7f;

    if (dx > 0) {
        if (*cell(cx + 1, cy) != 0 && fx > 0x40)
            mon->x = mon->x + 0x40 - fx;
    } else if (*cell(cx - 1, cy) != 0 && fx < 0x40) {
        mon->x = mon->x + 0x40 - fx;
    }
    if (dy > 0) {
        if (*cell(cx, cy + 1) != 0 && fy >= 0x41)
            mon->y = mon->y + 0x40 - fy;
    } else if (*cell(cx, cy - 1) != 0 && fy <= 0x3f) {
        mon->y = mon->y + 0x40 - fy;
    }

    long r;
    if (mon->x == ox && mon->y == oy) {
        r = dos_random();
    } else {
        r = dos_random();
        if (r % 100 > 0)
            return;
        r = dos_random();
    }
    if (r % 100 < 50)
        mon->angle -= 480;
    else
        mon->angle += 480;
    if (mon->angle < 0)
        mon->angle += ANGLE_360;
    else if (mon->angle > ANGLE_360)
        mon->angle -= ANGLE_360;
}

/* ====================================================================== */
/* map__Fv @ 0x129ec: overhead map (unused: map_mode stays -1)              */
/* ====================================================================== */

void map(void)
{
    const long base = 0x1f95;   /* row 25, column 85 */
    for (int i = 0; i < 150; i += 5) {
        for (int j = 0; j < 150; j += 5) {
            int v = world[i / 5][j / 5];
            int c = v < 0 ? 0xe0 : v != 0 ? 0x83 : -1;
            if (c < 0)
                continue;
            for (int r = 0; r < 5; r++)
                memset(off_scr + base + (j + r) * 320 + i, c, 5);
        }
    }
    put(base + (y * 5 / 128) * 320 + x * 5 / 128, 0x19);
    double cdx = cos((6.28 * view_angle) / 1920.0) * 50.0;
    double cdy = sin((6.28 * view_angle) / 1920.0) * 50.0;
    int px = (int)(cdx + x) * 5, py = (int)(cdy + y) * 5;
    put(base + (py / 128) * 320 + px / 128, '#');
    for (int i = 0; i < num_monsters; i++)
        put(base + (monster[i].y * 5 / 128) * 320 + monster[i].x * 5 / 128, '2');
}

/* ====================================================================== */
/* sprites                                                                 */
/* ====================================================================== */

/* Shared projection of draw_sprite / draw_monster: returns 0 if off screen. */
static int project(int sx, int sy, int dist, int *out_col, int *out_h)
{
    double a = atan2((double)(sy - y), (double)(sx - x));
    int ang = ftoi((a - ANGLE_EPS) / ANGLE_STEP);
    if (ang < 0)
        ang += ANGLE_360;
    else if (ang > ANGLE_360)
        ang -= ANGLE_360;

    /* sprites within 219 columns of the centre (59 past the 4:3 edge) */
    int lim = scr_c + 0x3b, rel = ang - view_angle;
    if ((unsigned)(rel + lim) > (unsigned)(2 * lim)) {
        int a2 = ang - 0x3c0;
        if (a2 < 0) a2 = ang + 0x3c0;
        int v2 = view_angle - 0x3c0;
        if (v2 < 0) v2 = view_angle + 0x3c0;
        rel = a2 - v2;
        if ((unsigned)(rel + lim) > (unsigned)(2 * lim))
            return 0;
    }
    int col = rel + scr_c;
    double c;
    if (col < scr_w)
        c = col < 0 ? COS_COL(0) : COS_COL(col);
    else
        c = COS_COL(scr_w - 1);
    *out_col = col;
    *out_h = ftoi(3.0 * (c / (double)dist));
    return 1;
}

/* draw_sprite__FPiP7Tsprite @ 0xe81c */
void draw_sprite(int *buf, Tsprite *spr)
{
    int col, h;
    if (!project(spr->x, spr->y, spr->dist, &col, &h))
        return;

    int lvl = 0;
    if (etap == 0 || etap == 3 || etap == 7)
        lvl = h * 3;
    if (etap == 2 || (unsigned)(etap - 4) < 2 || etap == 6)
        lvl = h * 7;
    if (lvl > 0xff)
        lvl = 0xff;
    lvl <<= 8;

    int step = ftoi(8388608.0 / (double)h);
    int top = 100 - (h >> 1), bottom = top + h, ty0;
    if (top < 0) {
        ty0 = -top * step;
        top = 0;
        bottom = 200;
    } else {
        ty0 = 0;
    }
    if (sam > 0 && bottom > 200 - ohno)
        bottom = 200 - ohno;

    int half = h * spr->size >> 8;
    int left = col - half, right = half + col;
    if (left < 0) left = 0; else if (left > scr_w - 1) left = scr_w - 1;
    if (right < 0) right = 0; else if (right > scr_w - 1) right = scr_w - 1;

    unsigned char *img = spr->image;
    int tx = 0x400000;
    for (int c = col; c <= right; c++) {
        if ((unsigned)c < (unsigned)scr_w && buf[c] < h) {
            unsigned char *dst = off_scr + c + top * scr_w;
            int ty = ty0;
            for (int r = top; r < bottom; r++) {
                unsigned char p = img[((ty >> 9) & 0x3f80) + ((tx >> 16) & 0x7f)];
                if (p)
                    *dst = shade[p + lvl];
                ty += step;
                dst += scr_w;
            }
        }
        tx += step;
    }

    tx = 0x400000;
    for (int c = col; left <= c; c--) {
        if ((unsigned)c < (unsigned)scr_w && buf[c] < h) {
            unsigned char *dst = off_scr + c + top * scr_w;
            int ty = ty0;
            for (int r = top; r < bottom; r++) {
                unsigned char p = img[((ty >> 9) & 0x3f80) + ((tx >> 16) & 0x7f)];
                if (p)
                    *dst = shade[p + lvl];
                if (p == 0xff) {
                    /* colour 255 glows; afterwards the column uses the x3 shade */
                    lvl = h * 0x1da;
                    if (lvl > 0xff) lvl = 0xff;
                    *dst = shade[lvl * 256 + 0xa0];
                    lvl = h * 3;
                    if (lvl > 0xff) lvl = 0xff;
                    lvl <<= 8;
                }
                ty += step;
                dst += scr_w;
            }
        }
        tx -= step;
    }
}

/* Death animation frames loaded per weapon while state counts up. */
static void dead_frames(Tmonster *mon, const char *fmt)
{
    char name[64];
    int s = mon->state;
    int n = s < 5 ? 1 : s == 5 ? 2 : s == 10 ? 3 : s == 15 ? 4 : s == 20 ? 5 : 0;
    if (!n)
        return;
    snprintf(name, sizeof name, fmt, n);
    load_pcx(name, m_dead1, 0x80);
}

/* draw_monster__FPiP8Tmonster @ 0xee6c */
void draw_monster(int *buf, Tmonster *mon)
{
    int col, h;
    if (!project(mon->x, mon->y, mon->dist, &col, &h))
        return;

    int lvl = h * 3;
    if (lvl > 0xff)
        lvl = 0xff;
    int step = ftoi(8388608.0 / (double)h);
    int xstep = 0;

    if (frames % 10 == 0)
        mon->step = -mon->step;
    int rot = view_angle - mon->angle - 0xf0;
    while (rot < 0)
        rot += ANGLE_360;

    if (mon->state < 2) {
        int skin = ludzi[lud];
        unsigned char *side1 = skin == 0 ? m_side1 : n_side1, *side2 = skin == 0 ? m_side2 : n_side2;
        unsigned char *front1 = skin == 0 ? m_front1 : n_front1, *front2 = skin == 0 ? m_front2 : n_front2;
        unsigned char *back1 = skin == 0 ? m_back1 : n_back1, *back2 = skin == 0 ? m_back2 : n_back2;
        int pos = 1;   /* texture x direction */
        int known = 1;
        if (skin != 0 && skin != 1)
            known = 0;
        else if (rot < 0x1e0)
            mon->image = mon->step == 1 ? side1 : side2;
        else if ((unsigned)(rot - 0x1e0) < 0x1e0)
            mon->image = mon->step == 1 ? front1 : front2;
        else if ((unsigned)(rot - 0x3c0) < 0x1e0) {
            mon->image = mon->step == 1 ? side1 : side2;
            pos = -1;
        } else if ((unsigned)(rot - 0x5a0) <= 0x1e0)
            mon->image = mon->step == 1 ? back1 : back2;
        xstep = known ? pos * step : step;
    } else {
        unsigned char st = monster[lud].state;
        if ((unsigned char)(st - 2) < 0x17) {
            monster[lud].state = (unsigned char)(st + 1);
            blood = 1;
        }
        if ((bron < 5 && etap < 7) || (sam == 0 && etap == 7)) {
            if (ludzi[lud] == 0 && etap > 3)
                dead_frames(mon, "dane/odead%d.pcx");
            if (etap <= 3) {
                if ((unsigned)(bron - 1) < 3 && ludzi[lud] == 0)
                    dead_frames(mon, "dane/mdead%d.pcx");
                if (bron == 0 && ludzi[lud] == 0) {
                    dead_frames(mon, "dane/ndead%d.pcx");
                    if (mon->state == 5 && bron == 0)
                        kraw++;
                }
                if (bron == 4 && ludzi[lud] == 0)
                    dead_frames(mon, "dane/sdead%d.pcx");
            }
            if (ludzi[lud] == 1)
                dead_frames(mon, "dane/au%d.pcx");
        }
        if (bron == 5) {
            int s = mon->state;
            if (s < 5 || s == 10 || s == 20) load_pcx("dane/firemen.pcx", m_dead1, 0x80);
            if (s == 5 || s == 15) load_pcx("dane/firemen1.pcx", m_dead1, 0x80);
        }
        if (bron == 6 || (sam == 3 && etap == 7))
            dead_frames(mon, "dane/flak%d.pcx");

        if (mon->state > 0x18) {
            if (ludzi[lud] == 0 && ludzi1[lud] == 0)
                mon->image = m_dead;
            if (mon->state > 0x18) {
                if (ludzi[lud] == 1 && ludzi1[lud] == 0)
                    mon->image = n_dead;
                if (mon->state > 0x18 && ludzi1[lud] == 1)
                    mon->image = flaki;
            }
        }
        if (fiz == 0) {
            fiz = 1;
            if (++fazok > 1) {
                if (++fazk == 4)
                    fazk = 1;
                fazok = 0;
            }
        }
        if (mon->state > 0x18 && ludzi1[lud] == 2) {
            if (fazk == 1) mon->image = flaki1;
            if (fazk == 2) mon->image = flaki2;
            if (fazk == 3) mon->image = flaki3;
        }
        if (mon->state < 0x19)
            mon->image = m_dead1;
        else if (etap == 7 && sam == 3 && ludzi1[lud] == 1)
            mon->image = flaki;
        if (monster[lud].state > 0x13)
            blood = 0;
        xstep = step;
    }

    int top = 100 - (h >> 1), bottom = top + h, ty0;
    if (top < 0) {
        ty0 = -top * step;
        top = 0;
        bottom = 200;
    } else {
        ty0 = 0;
    }
    if (sam > 0 && bottom > 200 - ohno)
        bottom = 200 - ohno;

    int left = col - (h >> 1), right = left + h;
    if (left < 0) left = 0; else if (left > scr_w - 1) left = scr_w - 1;
    if (right < 0) right = 0; else if (right > scr_w - 1) right = scr_w - 1;

    unsigned char *img = mon->image;
    if (!img)
        return;
    int tx = 0x400000;
    for (int c = col; c <= right; c++) {
        if ((unsigned)c < (unsigned)scr_w && buf[c] < h) {
            unsigned char *dst = off_scr + c + top * scr_w;
            int ty = ty0;
            for (int r = top; r < bottom; r++) {
                unsigned char p = img[((ty >> 9) & 0x3f80) + ((tx >> 16) & 0x7f)];
                if (p)
                    *dst = shade[p + lvl * 256];
                ty += step;
                dst += scr_w;
            }
        }
        tx += xstep;
    }
    tx = 0x400000;
    for (int c = col; left <= c; c--) {
        if ((unsigned)c < (unsigned)scr_w && buf[c] < h) {
            unsigned char *dst = off_scr + c + top * scr_w;
            int ty = ty0;
            for (int r = top; r < bottom; r++) {
                unsigned char p = img[((ty >> 9) & 0x3f80) + ((tx >> 16) & 0x7f)];
                if (p)
                    *dst = shade[p + lvl * 256];
                ty += step;
                dst += scr_w;
            }
        }
        tx -= xstep;
    }
}

/* sort_sprites__FPi @ 0xe52c: back-to-front by distance */
void sort_sprites(int *buf)
{
    int n = 0;
    for (int i = 0; i < num_objects; i++) {
        int dy = object[i].y - y, dx = object[i].x - x;
        object[i].dist = (int)sqrt((double)(dy * dy + dx * dx));
        if ((unsigned)(object[i].dist - 0x3d) < 0x987 && n < 100) {
            close_sprites[n][0] = 1;
            close_sprites[n][1] = i;
            n++;
        }
    }
    for (int i = 0; i < num_monsters; i++) {
        int dy = monster[i].y - y, dx = monster[i].x - x;
        monster[i].dist = (int)sqrt((double)(dy * dy + dx * dx));
        if ((unsigned)(monster[i].dist - 0x3d) < 0x987 && n < 100) {
            close_sprites[n][0] = 2;
            close_sprites[n][1] = i;
            n++;
        }
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = i; j < n; j++) {
            int di = close_sprites[i][0] == 1 ? object[close_sprites[i][1]].dist : monster[close_sprites[i][1]].dist;
            int dj = close_sprites[j][0] == 1 ? object[close_sprites[j][1]].dist : monster[close_sprites[j][1]].dist;
            if (di < dj) {
                int t0 = close_sprites[j][0], t1 = close_sprites[j][1];
                close_sprites[j][0] = close_sprites[i][0];
                close_sprites[j][1] = close_sprites[i][1];
                close_sprites[i][0] = t0;
                close_sprites[i][1] = t1;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        lud = close_sprites[i][1];
        if (close_sprites[i][0] == 1)
            draw_sprite(buf, &object[lud]);
        else
            draw_monster(buf, &monster[lud]);
    }
}

/* ====================================================================== */
/* check_bullet_collison_with_monster__FP7Tsprite @ 0x1251c                 */
/* ====================================================================== */

void check_bullet_collison_with_monster(Tsprite *spr)
{
    for (int i = 0; i < num_monsters; i++) {
        int dy = monster[i].y - spr->y, dx = monster[i].x - spr->x;
        int d = (int)sqrt((double)(dy * dy + dx * dx));
        if (!(d < ohno + 0x32 && monster[i].state < 2))
            continue;

        endra = 1;
        if (etap < 4) {
            if (ludzi[i] == 0)
                the_sample = load_sample("dane/wav/aaa.wav");
            if (ludzi[i] == 1)
                the_sample = load_sample("dane/wav/aaa2.wav");
        } else {
            the_sample = load_sample("dane/wav/aaa2.wav");
        }
        if (bron == 6) {
            the_sample = load_sample("dane/wav/aaa2.wav");
            play_sample(the_sample, 0xff, pan, pitch, 0);
        }
        if (sam == 3) {
            psych++;
            if (psych == 1) load_pcx("dane/wal3k1.pcx", p_maska2, 0x140);
            if (psych == 2) load_pcx("dane/wal3k2.pcx", p_maska2, 0x140);
            if (psych == 3) load_pcx("dane/wal3k3.pcx", p_maska2, 0x140);
        }
        play_sample(the_sample, 0xff, pan, pitch, 0);
        ludzi1[i] = 0;
        if (bron == 6)
            ludzi1[i] = 1;
        if (etap == 7 && sam == 3)
            ludzi1[i] = 1;
        if (bron == 5)
            ludzi1[i] = 2;
        monster[i].state = 2;
        tarn = i;
        if (sam == 1)
            krw++;
        if (texty == 0)
            pol += 8;
        spr->angle = -2;
        explosion_state = 0;
    }
}

/* ====================================================================== */
/* move_fire_ball__FP7Tsprite @ 0x109bc                                    */
/* ====================================================================== */

static int ball_cell(Tsprite *spr) { return *cell(spr->x / 128, spr->y / 128); }
static void set_ball_cell(Tsprite *spr, int v) { *cell(spr->x / 128, spr->y / 128) = v; }

static void ending(void)
{
    static const char L20[] = "\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4";
    static const char L23[] = "\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4";
    static const char L26[] = "\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4";
    static const char L27[] = "\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4";
    static const char L32[] = "\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4";
    extern void wait_retrace_ticks(int n);

    stop_sample(the_sample);
    stop_sample(gun_fire);
    stop_sample(moto);
    play_fli("dane/koniec.fli");
    the_sample = load_sample("dane/wav/end.wav");
    play_sample(the_sample, 0xff, pan, 1000, 0);
    wait_retrace_ticks(150);
    fade_out(1);
    setmode(3);
    con_textbackground(0);
    con_textcolor(15);
    set_pallete(the_pallete);
    for (int i = 0; i < 10; i++) con_printf("\n");
    con_textcolor(0); con_cprintf(L32);
    con_textcolor(15); con_cprintf("Wykop GameDev  \n");
    con_textcolor(0); con_cprintf(L32);
    con_printf("\n"); con_printf("\n");
    con_cprintf("\n"); con_cprintf(L26);
    con_textcolor(15); con_cprintf("    KWEJK Arts Studio     \n");
    con_textcolor(0);
    wait_retrace_ticks(200);
    get_pallete(the_pallete);
    fade_out(1);
    set_pallete(the_pallete);
    con_clrscr();
    con_textbackground(0); con_textcolor(15);
    for (int i = 0; i < 10; i++) con_printf("\n");
    con_textcolor(0); con_cprintf(L27);
    con_textcolor(15); con_cprintf("Karol Wojtyla wydostal sie z\n");
    con_textcolor(0); con_cprintf(L32);
    con_printf("\n"); con_printf("\n");
    con_cprintf("\n"); con_cprintf(L20);
    con_textcolor(15); con_cprintf("zasadzki i odlecial na Marsa porywajac \n");
    con_textcolor(0);
    wait_retrace_ticks(400);
    get_pallete(the_pallete);
    fade_out(1);
    set_pallete(the_pallete);
    con_clrscr();
    con_textbackground(0); con_textcolor(15);
    for (int i = 0; i < 10; i++) con_printf("\n");
    con_textcolor(0); con_cprintf(L23);
    con_textcolor(15); con_cprintf("osmioletnia Anie. Jeszcze cie \n");
    con_textcolor(0); con_cprintf(L32);
    con_printf("\n"); con_printf("\n");
    con_cprintf("\n"); con_cprintf(L20);
    con_textcolor(15); con_cprintf("dopadne, Wojtyla!   \n");
    con_textcolor(0);
    wait_retrace_ticks(500);
    get_pallete(the_pallete);
    fade_out(1);
    game_over();   /* port: back to the title menu (the original exited) */
}

extern void mission_failed(const char *misja, const char *line1, const char *line2, const char *wav);

static void ball_back(Tsprite *spr, double dx, double dy)
{
    spr->angle = -2;
    spr->x -= (int)dx;
    spr->y -= (int)dy;
    explosion_state = 0;
}

void move_fire_ball(Tsprite *spr)
{
    double dx = cos((6.28 * (double)spr->angle) / 1920.0) * 100.0;
    double dy = sin((6.28 * (double)spr->angle) / 1920.0) * 100.0;
    spr->x += (int)dx;
    spr->y += (int)dy;

    for (int i = 0; i < num_objects; i++) {
        Tsprite *o = &object[i];
        int ddy = o->y - spr->y, ddx = o->x - spr->x;
        int d = (int)sqrt((double)(ddy * ddy + ddx * ddx));

        if (d < ohno + 100) {
            if (rad > 7 && infor == 1)
                infor = 2;
            if (o->size == 0x7d && o->solid == 0 && infor == 1) {
                int r = rad;
                rad = r + 1;
                if (bron == 2)
                    rad = r + 3;
                the_sample = load_sample("dane/wav/zbitka2.wav");
                play_sample(the_sample, 0xff, pan, pitch, 0);
            }
        }
        if (!(d < ohno + 0x32))
            continue;

        if (ball_cell(spr) < 0)
            endra = 1;
        if (sam > 1 || bron == 6) {
            if (ball_cell(spr) == -6) {
                set_ball_cell(spr, -0x16);
                if (o->size == 0x32) {
                    o->image = p_vase1;
                    the_sample = load_sample("dane/wav/zbitka1.wav");
                    play_sample(the_sample, 0xff, pan, pitch, 0);
                }
            }
        }
        if (o->solid != 0)
            continue;

        spr->angle = -2;
        explosion_state = 0;
        if (ball_cell(spr) == -0x25 && etap == 7 && sam > 1) {
            set_ball_cell(spr, -0x16);
            if (o->size == 0x81) {
                the_sample = load_sample("dane/wav/zbitka1.wav");
                play_sample(the_sample, 0xff, pan, 1000, 0);
                o->image = p_polis3;
                ost2 = i;
                kury = 1;
                o->solid = 1;
                if (++demol > 0xb)
                    ending();
            }
        }
        if (o->size == 0x80 && sam == 0) {
            if (etap != 5 || bron == 6)
                o->image = p_car2;
            if (texty == 0 && etap != 5) {
                pol += 2;
            } else if (etap == 5 && bron == 6) {
                texty = 9;
                stora = 0;
            }
            if (bron > 5 && etap == 5 && last < 0x19 && last1 < 0x19) {
                stop_sample(muzyka);
                stop_sample(the_sample);
                stop_sample(gun_fire);
                mission_failed("Misja 5\n", "Nie przy ludziach pedale!\n", "Fiasko misji.        \n", "dane/wav/gadka18.wav");
            }
        }
        if (o->size == 0x7b && etap == 6) {
            if (bron == 6)
                odpr++;
            if (odpr == 10) {
                load_pcx("dane/teer.pcx", p_ter, 0x80);
                load_pcx("dane/teer1.pcx", p_ter1, 0x80);
                load_pcx("dane/teer2.pcx", p_ter2, 0x80);
                load_pcx("dane/teer4.pcx", p_ter4, 0x80);
                load_pcx("dane/teer5.pcx", p_ter5, 0x80);
            }
            if (odpr == 0x14) {
                ruchy = 0;
                load_pcx("dane/trer1.pcx", p_ter, 0x80);
                load_pcx("dane/trer2.pcx", p_ter1, 0x80);
                load_pcx("dane/trer4.pcx", p_ter2, 0x80);
            }
            if (bron == 6)
                the_sample = load_sample("dane/wav/bum.wav");
            if (bron < 6) {
                the_sample = load_sample("dane/wav/ha.wav");
                play_sample(the_sample, 0xff, pan, pitch, 0);
                play_sample(the_sample, 0xff, pan, pitch, 0);
            }
            play_sample(the_sample, 0xff, pan, pitch, 0);
        }
        if (ball_cell(spr) == -0xc && (etap != 4 || bobo == 1)) {
            set_ball_cell(spr, -0x16);
            if (o->size == 0x4d && o->solid == 0) {
                wale = 1;
                pad = 3;
                pol = 0x3c;
                load_pcx("dane/men1.pcx", p_men, 0x80);
                o->solid = 1;
                texty = 9;
            }
            if (o->size == 0x7b) {
                if (o->solid == 0 && etap == 4 && sam == 3) {
                    o->solid = 0;
                    psych++;
                    if (psych == 1) load_pcx("dane/wal3k1.pcx", p_maska2, 0x140);
                    if (psych == 2) load_pcx("dane/wal3k2.pcx", p_maska2, 0x140);
                    if (psych == 3) load_pcx("dane/wal3k3.pcx", p_maska2, 0x140);
                    texty = 9;
                    load_pcx("dane/plama.pcx", p_men, 0x80);
                    o->image = p_men;
                    the_sample = load_sample("dane/wav/aaa.wav");
                    play_sample(the_sample, 0xff, pan, pitch, 0);
                }
                if (o->size == 0x7b && o->solid == 0 && etap == 4 && sam != 3 && bobo == 1) {
                    stop_sample(muzyka);
                    mission_failed("Misja 4\n", "Ale walcem, kurwa! Walcem!\n", "Fiasko misji.        \n", "dane/wav/gadka13.wav");
                }
            }
        }
        if (o->size == 0x5b && o->solid == 0 && bron == 5)
            piro = i;
        if (ball_cell(spr) == -8 && bron != 5) {
            set_ball_cell(spr, -0x17);
            if (o->size == 0x5b && o->solid == 0) {
                piro = -4;
                wale = 1;
                pad = 1;
                load_pcx("dane/kosz2.pcx", p_kosz1, 0x80);
                o->solid = 1;
                o->image = p_kosz1;
                the_sample = load_sample("dane/wav/woda.wav");
                play_sample(the_sample, 0xff, pan, pitch, 0);
            }
        }
        if (o->size == 0x55 && o->solid == 0 && sam == 0) {
            if (texty == 0)
                pol++;
            o->image = p_park1;
            the_sample = load_sample("dane/wav/din.wav");
            play_sample(the_sample, 0xff, pan, pitch, 0);
        }
        if (ball_cell(spr) == -0x1d && sam > 0) {
            set_ball_cell(spr, -0x16);
            if (o->size == 0x55 && o->solid == 0) {
                if (texty == 0)
                    pol++;
                o->solid = 1;
                o->image = p_park2;
                the_sample = load_sample("dane/wav/woda.wav");
                play_sample(the_sample, 0xff, pan, pitch, 0);
            }
        }
        if (ball_cell(spr) == -9) {
            if (bron != 5)
                set_ball_cell(spr, -0x16);
            if (o->size == 0x7f && o->solid == 0) {
                if (texty == 0)
                    pol += 4;
                pad = 2;
                wale = 1;
                if (bron == 5)
                    load_pcx("dane/firetree.pcx", p_tree2, 0x80);
                else
                    load_pcx("dane/tree1.pcx", p_tree2, 0x80);
                detree = i;
                o->solid = 1;
                o->image = p_tree2;
                if (bron < 5) {
                    the_sample = load_sample("dane/wav/tree.wav");
                    play_sample(the_sample, 0xff, pan, pitch, 0);
                }
                if (bron == 5) {
                    the_sample = load_sample("dane/wav/fire.wav");
                    play_sample(the_sample, 0xff, pan, pitch, 0);
                }
                if (bron == 6 || (sam == 3 && sose == 1 && etap == 7)) {
                    the_sample = load_sample("dane/wav/bum.wav");
                    play_sample(the_sample, 0xff, pan, pitch, 0);
                }
            }
        }
        if (o->size == 0x7e && o->solid == 0 && bron != 5) {
            o->solid = 1;
            o->image = p_polec;
            ciecz = 1;
            prah = i;
            if (texty == 0)
                pol += 4;
        }
        for (int k = 0; k < 2; k++) {
            /* the two cops (fore / fore1) */
            int size = k == 0 ? 0x44 : 0x45;
            if (!(o->size == size && o->solid == 0 && pol > 0x1e))
                continue;
            int *fazer_p = k == 0 ? &fazer1 : &fazer;
            int *polz_p = k == 0 ? &polz : &polz1;
            if (*fazer_p == 0) {
                *fazer_p = 1;
                the_sample = load_sample("dane/wav/aaa3.wav");
                play_sample(the_sample, 0xff, pan, pitch, 0);
            }
            int pz = *polz_p;
            *polz_p = pz + 1;
            if (bron > 2)
                *polz_p = pz + 6;
            blood = 1;
            pad = k == 0 ? 4 : 5;
            wale = 1;
            if (bron == 5)
                load_pcx("dane/firemen.pcx", p_cop, 0x80);
            else
                load_pcx("dane/copo.pcx", p_cop, 0x80);
            o->image = p_cop;
        }
        if (ball_cell(spr) > 0 && bron == 6)
            ball_back(spr, dx, dy);
        if (ball_cell(spr) != 0 && bron != 6)
            ball_back(spr, dx, dy);
    }

    int c = ball_cell(spr);
    if (c > 0) {
        int hit_ok = (sam == 0 && bron != 5) || (etap == 7 && sam == 3 && sose == 1);
        if (c == 6 && hit_ok) {
            the_sample = load_sample("dane/wav/aaa.wav");
            play_sample(the_sample, 0xff, pan, pitch, 0);
            if (texty == 0)
                pol += 8;
            set_ball_cell(spr, 7);
            if (bron == 0)
                kraw++;
            blood = 1;
        }
        hit_ok = (sam == 0 && bron != 5) || (etap == 7 && sam == 3 && sose == 1);
        if (ball_cell(spr) == 1 && hit_ok) {
            the_sample = load_sample("dane/wav/szyba.wav");
            play_sample(the_sample, 0xff, pan, pitch, 0);
            set_ball_cell(spr, 0xb);
            if (texty == 0)
                pol++;
        }
        if (ball_cell(spr) != 0 && bron == 6) {
            the_sample = load_sample("dane/wav/bum.wav");
            play_sample(the_sample, 0xff, pan, pitch, 0);
        }
        if (ball_cell(spr) != 0 && sam == 3 && etap == 7 && sose == 1) {
            the_sample = load_sample("dane/wav/bum.wav");
            play_sample(the_sample, 0xff, pan, pitch, 0);
        }
        hit_ok = (sam == 0 && bron != 5) || (etap == 7 && sam == 3 && sose == 1);
        if (ball_cell(spr) == 9 && hit_ok) {
            the_sample = load_sample("dane/wav/szyba.wav");
            play_sample(the_sample, 0xff, pan, pitch, 0);
            set_ball_cell(spr, 0xd);
            if (texty == 0)
                pol++;
        }
        if (bron == 6) {
            if (ball_cell(spr) > 0)
                ball_back(spr, dx, dy);
        } else {
            ball_back(spr, dx, dy);
        }
    }

    if (++leci > 1) {
        if (sose == 0) {
            leci = 0;
            if (bron == 4 || bron == 0 || sam > 0 || bron == 5)
                ball_back(spr, dx, dy);
        }
        if (leci > 1 && sose == 0) {
            leci = 0;
            if (bron == 5)
                ball_back(spr, dx, dy);
        }
    }
}

/* ====================================================================== */
/* ray_cast__Fv @ 0x8d1c                                                   */
/* ====================================================================== */

static void cops_anim(int *cnt, int *cnt1, int idx)
{
    if (wale == 0)
        (*cnt)++;
    if (*cnt < 0x15) {
        if (++*cnt1 == 1) object[idx].image = p_cop;
        if (*cnt1 == 4) object[idx].image = p_cop1;
        if (*cnt1 == 8) object[idx].image = p_cop;
        if (*cnt1 == 0xc) object[idx].image = p_cop2;
        if (*cnt1 > 0xd) *cnt1 = 0;
    }
    if (*cnt > 0x28) {
        *cnt = 0;
        load_pcx("dane/COP1.pcx", p_cop1, 0x80);
        load_pcx("dane/COP2.pcx", p_cop2, 0x80);
    }
    if (*cnt == 0x14) {
        *cnt = 0x15;
        load_pcx("dane/COPs.pcx", p_cop1, 0x80);
        load_pcx("dane/COPs1.pcx", p_cop2, 0x80);
        object[idx].image = p_cop1;
    }
    if (*cnt == 0x18) object[idx].image = p_cop2;
    if (*cnt == 0x1c) object[idx].image = p_cop1;
    if (*cnt == 0x20) object[idx].image = p_cop;
}

static void cop_hit_frames(int faz)
{
    static const char *const copu[] = { NULL, "dane/COPu.pcx", "dane/COPu1.pcx", "dane/COPu2.pcx", "dane/COPu3.pcx", "dane/COPu4.pcx" };
    static const char *const fire[] = { NULL, "dane/firemen.pcx", "dane/firemen1.pcx", "dane/firemen.pcx", "dane/firemen1.pcx", "dane/firemen.pcx" };
    if (faz >= 1 && faz <= 5)
        load_pcx(bron == 5 ? fire[faz] : copu[faz], p_cop, 0x80);
}

static void cop_flak_frames(int faz)
{
    static const char *const flak[] = { NULL, "dane/flak1.pcx", "dane/flak2.pcx", "dane/flak3.pcx", "dane/flak4.pcx", "dane/flak5.pcx" };
    if (faz == 1) {
        endra = 1;
        load_pcx(flak[1], p_cop, 0x80);
        if (bron == 6 || (sam == 3 && sose == 1 && etap == 7)) {
            the_sample = load_sample("dane/wav/bum.wav");
            play_sample(the_sample, 0xff, pan, pitch, 0);
        }
    } else if (faz >= 2 && faz <= 5) {
        load_pcx(flak[faz], p_cop, 0x80);
    }
}

static void blit_key(const unsigned char *src, int w, int h, int sw, long dst, int key)
{
    for (int i = 0; i < w; i++)
        for (int j = 0; j < h; j++) {
            unsigned char c = src[j * sw + i];
            if (c != key)
                put(dst + j * 320 + i, c);
        }
}

/* Hydrant animation: object wod[n] cycles pole1..pole5 driven by pl */
static void pole_anim(int idx)
{
    if (pl == 1) object[idx].image = p_pole1;
    if (pl == 3) object[idx].image = p_pole2;
    if (pl == 5) object[idx].image = p_pole3;
    if (pl == 7) object[idx].image = p_pole4;
    if (pl > 8) object[idx].image = p_pole5;
}

void ray_cast(void)
{
    static int last_h, last_v;   /* map values of the last hits; they persist across columns */
    int depth[MAX_SCR_W];
    double hx, vy, hd, vd;
    int tex_x, i, r;

    /* --- hydrant gush, police building, delayed re-loads ------------------ */
    if (ciecz > 0) {
        ciecz++;
        if (ciecz == 2) {
            load_pcx("dane/ole1.pcx", p_polec, 0x80);
            the_sample = load_sample("dane/wav/woda.wav");
            play_sample(the_sample, 0xff, pan, pitch, 0);
        }
        if (ciecz == 5) load_pcx("dane/ole2.pcx", p_polec, 0x80);
        if (ciecz == 8) load_pcx("dane/ole3.pcx", p_polec, 0x80);
        if (ciecz == 10) load_pcx("dane/ole4.pcx", p_polec, 0x80);
        if (ciecz == 0xc) load_pcx("dane/ole5.pcx", p_polec, 0x80);
        if (ciecz == 0xd) {
            ijg++;
            if (ijg >= 1 && ijg <= 6)
                wod[ijg] = prah;
            ciecz = 0;
        }
        object[prah].image = p_polec;
    }
    if (kury > 0)
        kury++;
    if (kury > 3) {
        kury = 0;
        object[ost2].image = ++hah < 2 ? p_polis1 : p_polis2;
        if (hah > 2)
            hah = 0;
    }
    if (wale > 0)
        wale++;
    if (wale > 7) {
        if (pad == 1)
            load_pcx("dane/kosz1.pcx", p_kosz1, 0x80);
        if (pad == 2) {
            if (bron != 5)
                load_pcx("dane/tree2.pcx", p_tree2, 0x80);
            if (pad == 2 && bron == 5) {
                object[detree].image = p_tree3;
                load_pcx("dane/tree2.pcx", p_tree2, 0x80);
            }
        }
        if (pad == 3)
            load_pcx("dane/mdead.pcx", p_men, 0x80);
        if (pad == 4 || pad == 5) {
            int *pz = pad == 4 ? &polz : &polz1;
            load_pcx("dane/cop.pcx", p_cop, 0x80);
            if (bron == 2 || bron > 4)
                *pz += 10;
            if (sam > 0)
                *pz += 0xc;
        }
        wale = 0;
    }

    /* --- walls (world) ----------------------------------------------------- */
    int a0 = view_angle - scr_c;
    if (a0 < 0)
        a0 += ANGLE_360;
    unsigned yc = (unsigned)y & 0xffffff80u, xc = (unsigned)x & 0xffffff80u;

    int a = a0;
    for (int col = 0; col < scr_w; col++) {
        int ystep, yoff, xstep, xoff;
        int ybound, xbound;
        if (a < 0x3c0) {
            hx = inv_tan_table[a] * (double)(int)(yc + 0x80 - (unsigned)y) + (double)x;
            ystep = 0x80; yoff = 0; ybound = (int)(yc + 0x80);
        } else {
            hx = inv_tan_table[a] * (double)(int)(yc - (unsigned)y) + (double)x;
            ystep = -0x80; yoff = -1; ybound = (int)yc;
        }
        if ((unsigned)(a - 0x1e0) < 0x3c0) {
            vy = tan_table[a] * (double)(int)(xc - (unsigned)x) + (double)y;
            xstep = -0x80; xoff = -1; xbound = (int)xc;
        } else {
            vy = tan_table[a] * (double)(int)(xc + 0x80 - (unsigned)x) + (double)y;
            xstep = 0x80; xoff = 0; xbound = (int)(xc + 0x80);
        }

        hd = 1000000.0;
        for (; hx <= (double)max_x && 0.0 <= hx; hx += x_step[a]) {
            last_h = *cell(ftoi(hx * inv_cell_size), yoff + ftoi(inv_cell_size * (double)ybound));
            if (last_h > 0) {
                hd = (hx - (double)x) * inv_cos_table[a];
                break;
            }
            ybound += ystep;
        }
        vd = 1000000.0;
        for (; vy <= (double)max_y && 0.0 <= vy; vy += y_step[a]) {
            last_v = *cell(xoff + ftoi(inv_cell_size * (double)xbound), ftoi(vy * inv_cell_size));
            if (last_v > 0) {
                vd = (vy - (double)y) * inv_sin_table[a];
                break;
            }
            xbound += xstep;
        }

        int id;
        double scale;
        if (vd <= hd) {
            tex_x = 0x80 - ftoi(vy);
            scale = COS_COL(col) / vd;
            id = last_v;
        } else {
            tex_x = ftoi(hx);
            scale = COS_COL(col) / hd;
            id = last_h;
        }
        tex_x &= 0x7f;
        int hh = ftoi(3.0 * scale);
        int h = (hh - (hh >> 31)) & ~1;   /* rounded down to even */
        depth[col] = fazyz + h;
        int top = fazyz - (hh / 2 - 100);
        zas[col] = top + 2;
        int bottom = top + h;
        if (id > 16)
            id = 1;
        int lvl = 0;
        if (etap == 0 || etap == 3 || etap == 7) lvl = h * 3;
        if (etap == 2 || (unsigned)(etap - 4) < 2 || etap == 6) lvl = h * 7;
        if (lvl > 0xff) lvl = 0xff;
        lvl <<= 8;
        double tstep = 8388608.0 / (double)h;
        int ty;
        if (top < 0) {
            ty = -top * ftoi(tstep);
            top = 0;
            bottom = 200;
        } else {
            ty = 0;
        }
        if (sam > 0 && bottom > 200 - ohno)
            bottom = 200 - ohno;

        unsigned char *tex = wall_textures[id];
        unsigned char *dst = off_scr + col + top * scr_w;
        int ist = ftoi(tstep);
        if (tex && top >= 0) {
            for (r = top; r < bottom && r < 200; r++) {
                *dst = shade[tex[((ty >> 9) & 0x3f80) + tex_x] + lvl];
                dst += scr_w;
                ty += ist;
            }
        }

        /* floor */
        if (bottom != 200) {
            long off = col + (long)bottom * scr_w;
            int sn = sint[a], cs = cost[a];
            int fr = bottom - 100;
            long mi = (long)abs(a - view_angle) * 100 + fr;
            int fl = fr * 0x600;
            while (fr < 100 - ohno) {
                if (fl > 0xff00)
                    fl = 0xff00;
                int m = (mi >= 0 && mi < ANGLE_360 * 100) ? magict[mi] : 0;
                /* 32-bit wrap-around products, as imul gave them */
                int u = (int)((uint32_t)sn * (uint32_t)m) >> 20, v = (int)((uint32_t)m * (uint32_t)cs) >> 20;
                unsigned char p = p_floor[((u + y) & 0x7f) + ((v + x) & 0x7f) * 0x80];
                put3d(off, shade[p + fl]);
                off += scr_w;
                fr++;
                mi++;
                fl += 0x600;
            }
        }
        if (++a > 0x77f)
            a = 0;
    }

    /* --- tall features of the floor layer (world1: 8 = invisible, 9/13 drawn) --- */
    a = a0;
    for (int col = 0; col < scr_w; col++) {
        int ystep, yoff, xstep, xoff, ybound, xbound;
        if (a < 0x3c0) {
            hx = inv_tan_table[a] * (double)(int)(yc + 0x80 - (unsigned)y) + (double)x;
            ystep = 0x80; yoff = 0; ybound = (int)(yc + 0x80);
        } else {
            hx = inv_tan_table[a] * (double)(int)(yc - (unsigned)y) + (double)x;
            ystep = -0x80; yoff = -1; ybound = (int)yc;
        }
        if ((unsigned)(a - 0x1e0) < 0x3c0) {
            vy = tan_table[a] * (double)(int)(xc - (unsigned)x) + (double)y;
            xstep = -0x80; xoff = -1; xbound = (int)xc;
        } else {
            vy = tan_table[a] * (double)(int)(xc + 0x80 - (unsigned)x) + (double)y;
            xstep = 0x80; xoff = 0; xbound = (int)(xc + 0x80);
        }
        hd = 1000000.0;
        for (; hx <= (double)max_x && 0.0 <= hx; hx += x_step[a]) {
            last_h = *cell1(ftoi(hx * inv_cell_size), yoff + ftoi(inv_cell_size * (double)ybound));
            if (last_h == 9 || last_h == 8 || last_h == 0xd) {
                hd = (hx - (double)x) * inv_cos_table[a];
                break;
            }
            ybound += ystep;
        }
        vd = 1000000.0;
        for (; vy <= (double)max_y && 0.0 <= vy; vy += y_step[a]) {
            last_v = *cell1(xoff + ftoi(inv_cell_size * (double)xbound), ftoi(vy * inv_cell_size));
            if (last_v == 9 || last_v == 8 || last_v == 0xd) {
                vd = (vy - (double)y) * inv_sin_table[a];
                break;
            }
            xbound += xstep;
        }
        int id = hd < vd ? last_h : last_v;
        if (id == 9 || id == 0xd) {
            double scale;
            if (vd <= hd) {
                tex_x = 0x80 - ftoi(vy);
                scale = COS_COL(col) / vd;
            } else {
                tex_x = ftoi(hx);
                scale = COS_COL(col) / hd;
            }
            tex_x &= 0x7f;
            int h = ftoi(3.0 * scale);
            int top = ftoi(100.0 - 1.45 * (double)h);
            int bottom = top + h;
            if (id > 16)
                id = 1;
            int lvl = 0;
            if (etap == 0 || etap == 3 || etap == 7) lvl = h * 3;
            if (etap == 2 || (unsigned)(etap - 4) < 2 || etap == 6) lvl = h * 7;
            if (lvl > 0xff) lvl = 0xff;
            lvl <<= 8;
            double tstep = 8388608.0 / (double)h;
            int ty;
            if (top < 0) {
                ty = -top * ftoi(tstep);
                top = 0;
                bottom = 100 - (h >> 1);
            } else {
                ty = 0;
            }
            unsigned char *tex = wall_textures[id];
            int ist = ftoi(tstep);
            for (r = top; r < bottom; r++) {
                if (r < zas[col])
                    put3d(col + (long)r * scr_w, shade[tex[((ty >> 9) & 0x3f80) + tex_x] + lvl]);
                ty += ist;
            }
            if (top + 2 < zas[col])
                zas[col] = top + 1;
        }
        if (++a > 0x77f)
            a = 0;
    }

    /* --- skyline (two 160x100 halves, repeating every 320 angle units) ------ */
    if (raz == 0) {
        raz = 1;
        /* The original drew sky column i at offset r * 320 + v, straight into
         * the 320 columns of the view. The port first notes which sky column
         * lands in each of those 320 columns, and how many rows up the offset
         * arithmetic moved it, then repeats that pattern across scr_w. */
        const unsigned char *sky_col[320] = { 0 };
        int lift[320];
        for (int half = 0; half < 2; half++) {
            unsigned char *sky = half == 0 ? p_miasto : p_miasto1;
            int shift = half == 0 ? 0x140 : 0xa0;
            for (i = 0; i < 0xa0; i++) {
                int v = i - shift - obr;
                para = v;
                for (int k = 1; para < 0 && k <= 7; k++)
                    para = v + 0x140 * k;
                if (para >= 0 && para < 320) {
                    sky_col[para] = sky + i;
                    lift[para] = (para - v) / 0x140;
                }
            }
        }
        for (int col = 0; col < scr_w; col++) {
            int p = (int)(((col - hud_x) % 320 + 320) % 320);
            if (!sky_col[p])
                continue;
            for (r = lift[p]; r < 100; r++) {
                unsigned char c = sky_col[p][r * 0xa0];
                if (r < zas[col] && c != 0xff)
                    off_scr[(r - lift[p]) * scr_w + col] = c;
            }
            zas[col] = 100;
        }
    }

    sort_sprites(depth);

    /* --- fire ball / explosion -------------------------------------------- */
    if (fire_ball.angle < 0) {
        if (fire_ball.angle == -2) {
            fire_ball.size = 0x54;
            int f = explosion_state / 4;
            if (f < 0) f = 0;
            if (f > 2) f = 2;
            fire_ball.image = p_exp[f];
            if (blood == 1 && bron != 6 && etap < 6)
                fire_ball.image = p_krew[f];
            explosion_state++;
            if (explosion_state == 10) {
                fire_ball.angle = -1;
                if (endra == 1 && (bron == 6 || (sam == 3 && etap == 7 && sose == 1))) {
                    fire_ball.image = p_fire_ball;
                    fire_ball.size = 0x14;
                    fire_ball.angle = view_angle;
                    move_fire_ball(&fire_ball);
                }
                endra = 0;
                sose = 0;
                if (sam == 3 && etap == 7) {
                    load_pcx("dane/fireball.pcx", p_fire_ball, 0x80);
                    load_pcx("dane/fireball.pcx", p_exp[0], 0x80);
                    load_pcx("dane/fireball.pcx", p_exp[1], 0x80);
                    load_pcx("dane/fireball.pcx", p_exp[2], 0x80);
                }
            }
            int ddy = fire_ball.y - y, ddx = fire_ball.x - x;
            fire_ball.dist = (int)sqrt((double)(ddy * ddy + ddx * ddx));
            if ((unsigned)(fire_ball.dist - 0x29) < 0x99b)
                draw_sprite(depth, &fire_ball);
        }
    } else {
        int ddy = fire_ball.y - y, ddx = fire_ball.x - x;
        fire_ball.dist = (int)sqrt((double)(ddy * ddy + ddx * ddx));
        if ((unsigned)(fire_ball.dist - 0x29) < 0x99b)
            draw_sprite(depth, &fire_ball);
        move_fire_ball(&fire_ball);
        check_bullet_collison_with_monster(&fire_ball);
    }

    /* --- hydrant animations -------------------------------------------------- */
    pl++;
    for (int n = 1; n <= 6; n++)
        if (ijg >= n)
            pole_anim(wod[n]);
    if (pl > 9)
        pl = 0;

    /* --- weapon animations (on foot) ------------------------------------------ */
    if (sam == 0) {
        radz++;
        if (bron == 6) {
            ruch = -0x6e;
            rach = 0;
            if (wala > 0) {
                if (++ani == 2) {
                    gun_fire = load_sample("dane/wav/firebazo.wav");
                    play_sample(gun_fire, 0xff, pan, pitch, 0);
                }
                if (ani > 3) {
                    ani = 0;
                    wala = 0;
                }
            }
        }
        if (piro > 0 && etap > 4) {
            if (++firee1 == 2)
                object[piro].image = p_firek1;
            if (firee1 > 3) {
                object[piro].image = p_firek;
                firee1 = 0;
            }
        }
        if (bron == 5) {
            firee++;
            if (firee == 2)
                p_reka = p_reka1;
            if (firee > 3) {
                p_reka = p_reka2;
                firee = 0;
            }
            if (wala > 0) {
                if (++ani == 1) {
                    gun_fire = load_sample("dane/wav/fire.wav");
                    play_sample(gun_fire, 0xff, pan, pitch, -1);
                    load_pcx("dane/firee1.pcx", p_reka1, 100);
                    load_pcx("dane/firee2.pcx", p_reka2, 100);
                }
                if (ani == 4 && jest == 1)
                    ani = 2;
                if (ani == 7) {
                    wala = 0;
                    ani = 0;
                    stop_sample(gun_fire);
                    load_pcx("dane/fire1.pcx", p_reka1, 100);
                    load_pcx("dane/fire2.pcx", p_reka2, 100);
                }
            }
        }
        if (bron == 4 && wala > 0) {
            ruch = -0x46;
            rach = 0;
            if (++ani == 1) {
                play_sample(gun_fire, 0xff, pan, pitch, -1);
                if (blood < 1) load_pcx("dane/p2.pcx", p_reka, 100);
                if (blood > 0) load_pcx("dane/op2.pcx", p_reka, 100);
                ruch--;
            }
            if (ani == 3) load_pcx(blood < 1 ? "dane/p3.pcx" : "dane/op3.pcx", p_reka, 100);
            if (ani == 5) load_pcx(blood < 1 ? "dane/p4.pcx" : "dane/op4.pcx", p_reka, 100);
            int an = ani;
            if (an == 2) ruch++;
            if (an == 3) ruch--;
            if (an == 4) ruch++;
            if (an == 5) ruch--;
            if (an == 6) {
                ruch++;
                if (jest == 1)
                    ani = 1;
            }
            if (ani > 7) {
                ruch = 0;
                stop_sample(gun_fire);
                load_pcx("dane/p1.pcx", p_reka, 100);
                ani = 0;
                wala = 0;
            }
        }
        if ((unsigned)(kraw - 2) < 0x12 && bron == 0) {
            kraw = 0x1e;
            load_pcx("dane/beka.pcx", p_reka, 100);
        } else if ((unsigned)(kraw - 2) >= 0x12 && bron == 0 && wala > 0) {
            if (++ani == 1) {
                play_sample(gun_fire, 0xff, pan, pitch, 0);
                load_pcx(kraw < 2 ? "dane/reka1.pcx" : "dane/beka1.pcx", p_reka, 100);
                ruch -= 0x32;
            }
            if (ani == 3) {
                ruch -= 0x32;
                load_pcx(kraw < 2 ? "dane/reka2.pcx" : "dane/beka2.pcx", p_reka, 100);
            }
            if (ani == 5) {
                ruch -= 0x32;
                load_pcx(kraw < 2 ? "dane/reka3.pcx" : "dane/beka3.pcx", p_reka, 100);
            }
            if (ani == 7) {
                ruch += 0x96;
                load_pcx("dane/reka4.pcx", p_reka, 100);
            }
            if (ani > 7) {
                load_pcx(kraw < 2 ? "dane/reka.pcx" : "dane/beka.pcx", p_reka, 100);
                ani = 0;
                wala = 0;
            }
        }
        if (bron == 3 && wala == 1) {
            if (ani == 0)
                play_sample(gun_fire, 0xff, pan, pitch, -1);
            if (++ani == 7 && jest == 1)
                ani = 1;
            if (ani == 1) load_pcx("dane/ma1.pcx", p_reka, 100);
            if (ani == 3) load_pcx("dane/ma2.pcx", p_reka, 100);
            if (ani == 5) load_pcx("dane/ma3.pcx", p_reka, 100);
            if (ani > 6) {
                stop_sample(gun_fire);
                load_pcx("dane/ma.pcx", p_reka, 100);
                ani = 0;
                wala = 0;
            }
        }
        if (bron == 1 && wala == 1) {
            if (++ani == 1) {
                load_pcx("dane/pis1.pcx", p_reka, 100);
                play_sample(gun_fire, 0xff, pan, pitch, 0);
            }
            if (ani == 3) load_pcx("dane/pis2.pcx", p_reka, 100);
            if (ani == 5) load_pcx("dane/pis3.pcx", p_reka, 100);
            if (ani == 7) load_pcx("dane/pis4.pcx", p_reka, 100);
            if (ani > 7) {
                load_pcx("dane/pis.pcx", p_reka, 100);
                ani = 0;
                wala = 0;
            }
        }
        if (bron == 2 && wala == 1) {
            if (++ani == 1) {
                load_pcx("dane/2.pcx", p_reka, 100);
                gun_fire = load_sample("dane/wav/dubeltow.wav");
                play_sample(gun_fire, 0xff, pan, pitch, 0);
            }
            if (ani == 3) load_pcx("dane/3.pcx", p_reka, 100);
            if (ani == 5) load_pcx("dane/4.pcx", p_reka, 100);
            if (ani == 7) load_pcx("dane/5.pcx", p_reka, 100);
            if (ani == 9) load_pcx("dane/6.pcx", p_reka, 100);
            if (ani == 0xb) load_pcx("dane/1.pcx", p_reka, 100);
            if (ani == 0x12) {
                load_pcx("dane/7.pcx", p_reka, 100);
                gun_fire = load_sample("dane/wav/mymmag.wav");
                play_sample(gun_fire, 0xff, pan, pitch, 0);
            }
            if (ani == 0x14) load_pcx("dane/8.pcx", p_reka, 100);
            if (ani == 0x16) load_pcx("dane/9.pcx", p_reka, 100);
            if (ani > 0x16) {
                load_pcx("dane/1.pcx", p_reka, 100);
                ani = 0;
                wala = 0;
            }
        }
    }

    /* weapon bob while walking */
    int rc = rach;
    if (rc > 0x14) kir = 1;
    if (rc < 1) kir = 0;
    if (keystate & KS_UP) {
        if (kir < 1) {
            ruch += 0x280;
            rc += 2;
        } else {
            ruch -= 0x280;
            rc -= 2;
        }
        rach = rc;
    }

    /* --- death screen ------------------------------------------------------- */
    if (zycie > 0x50 && akct > 200) {
            show_pcx_screen("dane/blodi.pcx", the_pallete);
        set_pallete(the_pallete);
        extern void wait_key(int sc);
        wait_key(0x39);
        game_over();   /* port: back to the title menu (the original exited) */
    }

    /* --- life bar ---------------------------------------------------------- */
    if (sam == 0) {
        long centre = hud_x;
        hud_x = 0;   /* port: top left corner of a wide view */
        blit_key(p_live, 0x50, 0x23, 0x50, 0, 0xff);
        blit_key(p_live1, 0x50 - zycie > 0 ? 0x50 - zycie : 0, 0x23, 0x50, 0, 0xff);
        hud_x = centre;
    }

    /* --- vehicles ------------------------------------------------------------ */
    if (ani > 0 && sam == 3 && etap == 7)
        ani++;
    if (ani < 4 || (sam == 3 && etap == 7 && (ani = 0, 1))) {
        if (sam == 3) {
            if ((keystate & KS_CTRL) && ani == 0 && etap == 7) {
                /* tank cannon */
                ani = 1;
                gun_fire = load_sample("dane/wav/firebazo.wav");
                play_sample(gun_fire, 0xff, pan, pitch, 0);
                load_pcx("dane/rakieta.pcx", p_fire_ball, 0x80);
                load_pcx("dane/exp1b.pcx", p_exp[0], 0x80);
                load_pcx("dane/exp2b.pcx", p_exp[1], 0x80);
                load_pcx("dane/exp3b.pcx", p_exp[2], 0x80);
                fire_ball.x = x;
                fire_ball.y = y;
                fire_ball.image = p_fire_ball;
                fire_ball.size = 0x14;
                fire_ball.angle = view_angle;
                move_fire_ball(&fire_ball);
                sose = 1;
            }
            if (sam == 3 && etap == 7) {
                /* tank */
                ohno = 0x14;
                buiu1++;
                if (speed1 > 1.0) {
                    if (buiu1 > 3 && buiu2 == 0) {
                        buiu++;
                        buiu1 = 0;
                    }
                    if (speed1 > 1.0 && buiu1 > 3 && buiu2 == 1) {
                        buiu--;
                        buiu1 = 0;
                    }
                }
                if (buiu > 3) buiu2 = 1;
                if (buiu < 1) buiu2 = 0;
                for (i = 0; i < 320; i++)
                    for (r = 0; r < 50; r++) {
                        unsigned char c = p_maska1[i + r * 320];
                        if (c)
                            put(r * 320 + 16000 - buiu * 320 + i, c);
                    }
                blit_key(p_maska, 320, 50, 320, 48000, 0xff);
                blit_key(p_maska, 320, 50, 320, 0, 0xff);
            }
            if (sam == 3 && etap < 6) {
                /* road roller */
                ohno = 0x14;
                for (i = 0; i < 320; i++)
                    for (r = 0x1e; r < 0x32; r++) {
                        unsigned char c = p_maska[r * 320 + i];
                        if (c != 0xff)
                            put(r * 320 + i + 48000, c);
                    }
                pala += spede;
                if (pala > 50.0)
                    pala = 0;
                for (int col = 0; col < 320; col++) {
                    klatki = pala;
                    for (r = 0; r < 0x1e; r++) {
                        if (klatki > 49.0)
                            klatki = 1.0;
                        if (klatki < 0.0)
                            klatki = 49.0;
                        klatka = (int)klatki;
                        if (p_maska1[r * 320 + col])
                            put(r * 320 + col + 48000, p_maska2[(int)klatki * 320 + col]);
                        klatki = klatki + 1.0;
                    }
                }
            }
        }
    }

    if (sam == 4) {
        /* crane */
        if (keystate & KS_DOWN) liop--;
        if (keystate & KS_UP) liop++;
        iki2++;
        if ((iki > 100.0 && view_angle < 0x5dc && (keystate & KS_RIGHT)) || (ikoa == 1 && view_angle < 0x5dc)) {
            ikoa = 1;
            double old = iki;
            iki = old - 4.0;
            iki2 += 9;
            if (old - 4.0 < 100.0 && view_angle < 0x5aa)
                iki4 = 1;
        }
        if (view_angle < 0x578 && (keystate & KS_RIGHT) && iki2 > 10)
            iki4 = 1;
        if (view_angle > 0x5dc && iki4 == 1 && iki > 80.0) {
            ikoa = 0;
            iki3++;
            iki4 = 0;
            iki2 = 0;
            ziemia = 1;
            gun_fire = load_sample("dane/wav/bum.wav");
            play_sample(gun_fire, 0xff, pan, pitch, 0);
            play_sample(gun_fire, 0xff, pan, pitch, 0);
            play_sample(gun_fire, 0xff, pan, pitch, 0);
        }
        if (iki3 == 1) world[27][3] = 0xd;
        if (iki3 == 2) world[27][3] = 0x10;
        if (iki3 == 3) {
            world[27][2] = 0x10; world[27][4] = 0x10; world[29][4] = 0x10;
            world1[27][2] = 0xd; world1[27][3] = 0xd; world1[27][4] = 0xd;
            world1[28][4] = 0xd; world1[29][4] = 0xd;
        }
        if (iki3 == 7) {
            world[27][2] = 0x10; world[27][3] = 0x10; world[27][4] = 0x10;
            world[28][4] = 0x10; world[29][4] = 0x10;
            world1[28][2] = 0xd; world1[29][3] = 0xd;
        }
        if (iki3 == 6) {
            load_pcx("dane/kblok.pcx", wall_textures[16], 0x80);
            world1[27][2] = 0; world1[27][3] = 0; world1[27][4] = 0;
            world1[28][4] = 0; world1[29][4] = 0;
            world[27][2] = 0xd; world[27][3] = 0xd; world[27][4] = 0xd;
            world[28][4] = 0xd; world[29][4] = 0xd;
        }
        if (iki3 == 5) {
            load_pcx("dane/kblok2.pcx", wall_textures[16], 0x80);
            iki3 = 6;
        }
        if (iki3 == 4) {
            load_pcx("dane/kblok1.pcx", wall_textures[16], 0x80);
            iki3 = 5;
        }
        if ((unsigned)(view_angle - 0x259) < 999) {
            if (keystate & KS_LEFT) {
                ikoa = 0;
                iki2 = 0;
                iki = 2.0 + iki;
            }
            if (keystate & KS_RIGHT) {
                iki2 = 0;
                iki = iki - 2.0;
            }
        }
        if (iki2 > 0x1e) iki2 = 0x1e;
        if (iki < 100.0) iki = iki + (double)iki2;
        if (100.0 < iki) iki = iki - (double)iki2;
        iki1 = (int)iki;
        if (liop > 100) liop = 100;
        if (liop < -0x50) liop = -0x50;

        /* cable */
        iki7 = 0;
        for (i = 0; i < 100; i++) {
            if (iki1 < 0x96) iki7 = iki7 - (100.0 - iki) / 100.0;
            if (iki1 > 0x96) iki7 = (iki - 100.0) / 100.0 + iki7;
            iki8 = (int)iki7;
            if ((unsigned)(iki8 + 0x95) < 0x13f) {
                long o = iki8 + i * 320 + liop * 320;
                put(o - 0x7c6a, 0);
                put(o - 0x7c69, 0);
                put(o - 0x7daa, 0);
            }
        }
        /* hook */
        iki7 = 0;
        piko1 = 20.0;
        for (i = 0; i < 100; i++) {
            if (iki1 < 0x96) iki7 = iki7 - (100.0 - iki) / 100.0;
            if (iki1 > 0x96) iki7 = (iki - 100.0) / 100.0 + iki7;
            for (r = 0; r < 100; r++) {
                iki8 = (int)iki7;
                piko = (int)((double)i / piko1);
                unsigned char c = p_wycie[i * 100 + r];
                if (c != 0xff) {
                    int xo = (int)iki7 + iki1;
                    if (r + xo < 320)
                        put((long)liop * 320 + xo + i * 320 + r, c);
                }
            }
        }
        /* cab frame */
        for (i = 0; i < 0xaa; i++) {
            for (r = 0; r < i / 5 + 10; r++) {
                unsigned o1 = (unsigned)(r + 100 - i);
                if (o1 < 320)
                    put(o1 + i * 320, 0xa3);
                if (i + 200 + r < 320)
                    put(i * 0x141 + r + 200, 0xa3);
            }
        }
    }

    if (sam == 2) {
        /* bulldozer */
        ohno = 0x32;
        for (i = 0; i < 320; i++)
            for (r = 0; r < 0x32; r++)
                put(r * 320 + i + 48000, p_maska[r * 320 + i]);
        yyx = 0;
        xxy = 0;
        if (keystate & KS_UP) {
            if (keystate & KS_LEFT) { yyx = 2; xxy = 1; }
            if (keystate & KS_RIGHT) { xxy = 2; yyx = 1; }
            if (yyx == 0 && xxy == 0) { yyx = 1; xxy = 1; }
        }
        if (keystate & KS_DOWN) {
            if (keystate & KS_RIGHT) { yyx = 1; xxy = 2; }
            if (keystate & KS_LEFT) { xxy = 1; yyx = 2; }
            if (yyx == 0 && xxy == 0) { yyx = 2; xxy = 2; }
        }
        for (i = 0; i < 0x32; i++)
            for (r = 0; r < 0x32; r++) {
                if (yyx == 1) put(r * 320 + i + 0xbb92, p_maska2[i + r * 0x32]);
                if (yyx == 2) put(r * 320 + i + 0xbb92, p_maska1[i + r * 0x32]);
            }
        for (i = 0; i < 0x32; i++)
            for (r = 0; r < 0x32; r++) {
                if (xxy == 1) put(r * 320 + i + 0xbbde, p_maska2[i + r * 0x32]);
                if (xxy == 2) put(r * 320 + i + 0xbbde, p_maska1[i + r * 0x32]);
            }
        blit_key(p_wycie, 0x8c, 0x8c, 0x8c, 0xd2a, 0xa8);
        xxx = star;
        if (speed1 > 1.0)
            star = (int)(speed1 + (double)(xxx + 6));
        if (speed1 < 2.0)
            star += 6;
        if (star > 0x14)
            star = 0;
        for (xzx = 0; xzx < 4; xzx++) {
            for (i = 0; i < 0x32; i++) {
                for (r = 0; r < 0x32; r++) {
                    unsigned char c = p_dym[i + r * 0x32];
                    if (c != 0xff) {
                        int o = r * 320 + 0x2a30 + i - xxx * 320;
                        if (o > -1 && speed2 + 0x122 < 0x140)
                            put(o + speed2, c);
                    }
                    speed2 = (int)((speed1 * (double)xxx) / 6.0);
                }
            }
            xxx += 0x14;
        }
    }

    if (sam == 1) {
        /* car */
        ohno = 0x32;
        if (keystate != KS_LEFT && keystate != KS_RIGHT)
            blit_key(p_maska, 320, 0x32, 320, 48000, 0x100 /* opaque */);
        if (keystate & KS_RIGHT)
            blit_key(p_maska1, 320, 0x32, 320, 48000, 0x100);
        if (keystate & KS_LEFT)
            blit_key(p_maska2, 320, 0x32, 320, 48000, 0x100);
        static const long blood_pos[3] = { 0x39d0, 0x708, 20000 };
        static const int blood_add[3] = { 5, 3, 2 };
        for (int k = 0; k < 3; k++) {
            if (krw <= k)
                continue;
            unsigned char *img = k == 0 ? p_krew1 : k == 1 ? p_krew2 : p_krew3;
            for (i = 0; i < 0x50; i++) {
                if (wyc > 2)
                    blo1++;
                if (blo1 > 3)
                    blo1 = 0;
                for (r = 0; r < 0x50; r++) {
                    if (blo1 > 2)
                        blo += blood_add[k];
                    if (k == 0) {
                        unsigned char c = p_krew1[r * 0x50 + i];
                        if (c) {
                            put(i + r * 320 + blood_pos[0], c);
                            c = p_krew1[r * 0x50 + i];
                            if (c && blo > 0)
                                put(blo + i + r * 320 + blood_pos[0], c);
                        }
                    } else {
                        unsigned char c = img[i + r * 0x50];
                        if (c)
                            put(r * 320 + i + blood_pos[k], c);
                        c = p_krew1[i + r * 0x50];
                        if (c && blo > 0)
                            put(r * 320 + i + blo + blood_pos[k], c);
                    }
                }
                blo = 0;
            }
        }
        if (krw > 3)
            for (i = 0; i < 0x50; i++)
                for (r = 0; r < 0x50; r++)
                    if (p_krew2[r * 0x50 + i])
                        put(r * 320 + i + 9000, p_krew2[r * 0x50 + i]);
        if (krw > 4)
            for (i = 0; i < 0x50; i++)
                for (r = 0; r < 0x50; r++)
                    if (p_krew1[r * 0x50 + i])
                        put(r * 320 + i + 22000, p_krew1[r * 0x50 + i]);
        blo1 = 0;
        blit_key(p_dach, 320, 0x32, 320, 0, 0xff);
    }

    if (sam == 0) {
        /* crosshair and weapon in hand */
        ohno = 0;
        blit_key(p_cel, 0x14, 0x14, 0x14, 0x7116, 0);
        for (i = 0; i < 100; i++)
            for (r = 0; r < 99 - rach; r++) {
                unsigned char c = p_reka[i + r * 100];
                if (c != 0xff)
                    put((long)r * 320 + ruch + i + 0x7f1c, c);
            }
    }
    if (pol > 0x1e && etap != 7)
        blit_key(p_goni, 0x50, 0x3c, 0x50, 0x3a02, 0xff);   /* "wanted" badge */

    /* --- wipers ----------------------------------------------------------- */
    if (wyc > 4)
        krw = 0;
    if (wyc > 5) {
        wyc = 0;
        load_pcx("dane/wyc.pcx", p_wycie, 0x8c);
    }
    if ((unsigned)(wyc - 3) < 2) {
        load_pcx("dane/wyc2.pcx", p_wycie, 0x8c);
        blit_key(p_wycie, 0x8c, 0x8c, 0x8c, 0xc80, 0xa8);
        blit_key(p_wycie, 0x8c, 0x8c, 0x8c, 0xd16, 0xa8);
    }
    if (wyc < 2 && sam == 1) {
        blit_key(p_wycie, 0x8c, 0x8c, 0x8c, 0xc80, 0xa8);
        blit_key(p_wycie, 0x8c, 0x8c, 0x8c, 0xd16, 0xa8);
    }
    if (wyc == 2 || wyc == 5) {
        load_pcx("dane/wyc1.pcx", p_wycie, 0x8c);
        blit_key(p_wycie, 0x8c, 0x8c, 0x8c, 0xc80, 0xa8);
        blit_key(p_wycie, 0x8c, 0x8c, 0x8c, 0xd16, 0xa8);
    }
    if (wyc > 0) {
        if (++wyf > 2) {
            wyf = 0;
            wyc++;
        }
    }

    /* --- hurt flash ---------------------------------------------------------- */
    if (ala == 1) {
        ala = 0;
        /* the original: for (ran = 0; ran < 64000; ran++) { if (++blo1 > 0)
         * { off_scr[ran] = 0xb0 (if ...); blo1 = 0; } }, i.e. the whole view */
        if (etap != 7 || sam == 0)
            memset(off_scr, 0xb0, (size_t)scr_w * 200);
        ran = 64000;
        blo1 = 0;
    }

    /* --- police patrols ---------------------------------------------------- */
    if (pol < 0x1f) {
        object[fore].image = nic;
        object[fore1].image = nic;
    } else {
        cops_anim(&cops, &cops1, fore);
        cops_anim(&copsh, &copsh1, fore1);
    }
    if (polz > 10) {
        if (++foze1 > 1) {
            faza++;
            foze1 = 0;
        }
        if (sam == 1 && faza == 1)
            krw++;
        if (bron < 5)
            cop_hit_frames(faza);
        if (bron == 5)
            cop_hit_frames(faza);
        if (bron == 6)
            cop_flak_frames(faza);
        if (faza > 5) {
            load_pcx("dane/COP.pcx", p_cop, 0x80);
            fazer1 = 0;
            if (bron == 6)
                faza = 0;
            polz = 0;
            pol -= 5;
            if (pol < 0x1f)
                pol = 0;
            object[fore].image = nic;
            object[forf].x = (int)(copx * 128.0 + 64.0);
            object[forf].y = (int)(128.0 * copy + 64.0);
            oneh = 0;
            if (++glin > 6)
                glin = 1;
            copy = (double)pozycja2[glin];
            copx = (double)pozycja1[glin];
        }
        object[fore].image = p_cop;
    }
    if (polz1 > 10) {
        if (++foze > 1) {
            faza11++;
            foze = 0;
        }
        if (sam == 1 && faza == 1)
            krw++;
        cop_hit_frames(faza11);
        if (bron == 6)
            cop_flak_frames(faza11);
        if (faza11 > 5) {
            load_pcx("dane/COP.pcx", p_cop, 0x80);
            fazer = 0;
            faza11 = 0;
            polz1 = 0;
            if (sam == 1)
                krw++;
            pol -= 5;
            if (pol < 0x1f)
                pol = 0;
            object[fore1].image = nic;
            object[forf1].x = (int)(copx1 * 128.0 + 64.0);
            object[forf1].y = (int)(128.0 * copy1 + 64.0);
            if (--glin1 < 1)
                glin1 = 6;
            copy1 = (double)pozycja2[glin1];
            copx1 = (double)pozycja1[glin1];
        }
        object[fore1].image = p_cop;
    }

    /* --- Papamobile driving round the block (mission 2) -------------------- */
    if (etap == 2 && infor == 1) {
        object[limu].x = (int)(pozx * 128.0 + 64.0);
        object[limu].y = (int)(128.0 * pozy + 64.0);
        double px = pozx, py = pozy;
        if (kira == 0) pozx = 0.4 + px;
        if (kira == 1) pozy = py - 0.4;
        if (kira == 2) pozx = pozx - 0.4;
        if (kira == 3) pozy = 0.4 + pozy;
        if (pozy > 25.0 && kira == 3) kira = 0;
        if (pozx < 3.0 && kira == 2) { pozx = 0.1 + pozx; kira = 3; }
        if (pozx > 27.0 && kira == 0) { pozx = pozx - 0.1; kira = 1; }
        if (pozy < 13.0 && kira == 1) { pozy = 0.1 + pozy; kira = 2; }
    }
    if (bum > 0x8c && etap != 3) {
        texty = 9;
        bum = 0;
    }
    if (bum > 0)
        bum++;

    /* --- dying ----------------------------------------------------------------- */
    if (zycie > 0x50) {
        akct += 3;
        if (++taka == 1)
            load_pcx("dane/blod.pcx", p_blod, 0x140);
        if (taka == 3) {
            taka = -1;
            load_pcx("dane/blod1.pcx", p_blod, 0x140);
        }
        /* the curtain spans the whole view; its 320-wide edge repeats */
        for (i = 0; i < scr_w; i++)
            for (r = 0; r < akct && r < 200; r++)
                off_scr[r * scr_w + i] = 0xb0;
        for (i = 0; i < scr_w; i++)
            for (r = 0; r < 0x14 && akct + r < 200; r++) {
                unsigned char c = p_blod[r * 320 + (int)(((i - hud_x) % 320 + 320) % 320)];
                if (c != 0xff)
                    off_scr[(akct + r) * scr_w + i] = c;
            }
    }

    /* mines counter (mission 3) */
    if (etap == 3 && mina > 0) {
        long centre = hud_x;
        hud_x = scr_w - 320;   /* port: top right corner of a wide view */
        blit_key(licz, 0x46, 0x46, 0x46, 0xfa, 0);
        hud_x = centre;
    }

    fiz = 0;

    /* --- the terminator (mission 6) ------------------------------------------- */
    if (etap == 6) {
        object[pro].x = (int)(pozx1 * 128.0 + 64.0);
        object[pro].y = (int)(128.0 * pozy1 + 64.0);
        if (odpr < 0x14) {
            ruchu++;
            if (fifi < 5) {
                if (ruchu == 1) object[pro].image = p_ter1;
                if (ruchu == 6) object[pro].image = p_ter;
                if (ruchu == 0xc) object[pro].image = p_ter2;
                if (ruchu == 0x12) object[pro].image = p_ter;
            }
            if (fifi == 5) {
                if (ruchu == 1) object[pro].image = p_ter4;
                if (ruchu == 6) {
                    object[pro].image = p_ter5;
                    the_sample = load_sample("dane/wav/dubeltow.wav");
                    play_sample(the_sample, 0xff, pan, 1000, 0);
                }
                if (ruchu == 0xc) object[pro].image = p_ter4;
                if (ruchu == 0x12) object[pro].image = p_ter;
            }
            if (ruchu == 0x17) {
                ruchu = 0;
                if (fifi == 5)
                    fifi = 0;
                fifi++;
            }
        } else {
            if (smier == 0x14) {
                if (++ruchu == 1) {
                    object[pro].solid = 1;
                    load_pcx("dane/tr1.pcx", p_ter, 0x80);
                    the_sample = load_sample("dane/wav/bum.wav");
                    for (int k = 0; k < 4; k++)
                        play_sample(the_sample, 0xff, pan, pitch, 0);
                }
                if (ruchu == 5) load_pcx("dane/tr2.pcx", p_ter, 0x80);
                if (ruchu == 10) load_pcx("dane/tr3.pcx", p_ter, 0x80);
                if (ruchu == 0xf) load_pcx("dane/tr4.pcx", p_ter, 0x80);
                if (ruchu == 0x14) load_pcx("dane/tr5.pcx", p_ter, 0x80);
                if (ruchu == 0x19) load_pcx("dane/tr6.pcx", p_ter, 0x80);
                if (ruchu == 0x1e) {
                    smier = 0x19;
                    load_pcx("dane/tr7.pcx", p_ter, 0x80);
                }
                object[pro].image = p_ter;
            }
            if (odpr > 0x13 && smier < 0x14) {
                ruchu++;
                stop_sample(termi);
                if (ruchu == 1) object[pro].image = p_ter;
                if (ruchu == 2) object[pro].image = p_ter1;
                if (ruchu == 3) object[pro].image = p_ter2;
                if (ruchu > 2) {
                    ruchu = 0;
                    smier++;
                    if (smier == 0x14)
                        ruchu = 0;
                    if (smier == 10) {
                        the_sample = load_sample("dane/wav/back.wav");
                        for (int k = 0; k < 4; k++)
                            play_sample(the_sample, 0xff, pan, pitch, 0);
                    }
                }
            }
        }
    }

    /* --- earthquake after the crane drops a block ---------------------------- */
    if (ziemia > 0)
        ziemia++;
    if (ziemia == 2) fazyz = 4;
    if (ziemia == 3) fazyz = -2;
    if (ziemia == 4) fazyz = 2;
    if (ziemia == 5) fazyz = -1;
    if (ziemia == 6) fazyz = 4;
    if (ziemia > 6) {
        ziemia = 0;
        fazyz = 0;
    }
    if (smier > 0x18 && iki3 > 5 && texty == 0 && etap == 6)
        texty = 9;
    jest = 0;
    raz = 0;

    /* engine sound pitch follows speed */
    if (sam > 0) {
        if (++czas > 5) {
            stop_sample(moto);
            play_sample(moto, 0xff, pan, sep + 1000, -1);
            czas = 0;
        }
    }
}
