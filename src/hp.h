/*
 * Hotline Pabianitze - game state.
 *
 * Every global below is a variable from the original START.EXE (main.cc of
 * "Niszczyciel" by Tomasz Raniszewski, 1999, reworked in 2013). Names follow
 * the original symbol table; see re/NOTES.md for addresses. Naming rules:
 *   _foo   in the binary  -> foo
 *   __foo  in the binary  -> p_foo  (C identifier `_foo`; image buffers)
 */
#ifndef HP_H
#define HP_H

#include "platform.h"

/* struct Tsprite, 0x1c bytes */
typedef struct {
    int x, y;              /* 0x00 0x04  world position, 128 units per cell */
    int size;              /* 0x08  half width on screen (x 1/256 of height) */
    int dist;              /* 0x0c  distance to player, filled by sort_sprites */
    unsigned char *image;  /* 0x10  128x128 image */
    int solid;             /* 0x14 */
    int angle;             /* 0x18  fire ball: direction, -1 = idle, -2 = hit */
} Tsprite;

/* struct Tmonster, 0x20 bytes */
typedef struct {
    int x, y;              /* 0x00 0x04 */
    int step;              /* 0x08  walk animation phase, +1 / -1 */
    int angle;             /* 0x0c  0..1920 */
    int dist;              /* 0x10 */
    unsigned char *image;  /* 0x14  current frame */
    int f18;               /* 0x18 */
    unsigned char state;   /* 0x1c  1 = walking, 2 = hit, ... */
} Tmonster;

#define ANGLE_360 1920
#define MUSIC_VOL 191   /* port: the music at 75% (the original played it at 0xff) */

/* Port: the 3D view is scr_w columns wide (320 = the original 4:3, up to
 * 427 = 16:9), one column per angle unit; scr_c is the centre column.
 * cos_table holds MAX_SCR_W (platform.h) entries around COS_CENTER. */
#define COS_CENTER 214
extern int scr_w, scr_c;
#define COS_COL(col) cos_table[COS_CENTER - scr_c + (col)]
#define CELL      128

/* ---- world -------------------------------------------------------------- */

extern int world[31][31];      /* [x][y], wall/object layer */
extern int world1[31][31];     /* [x][y], floor layer (LEVELn-P.MAP) */
extern int start_x, start_y;
extern int x, y, view_angle;
extern int num_monsters, num_objects;
extern Tmonster *monster;
extern Tsprite *object;
extern int close_sprites[100][2];
extern Tsprite fire_ball;
extern int explosion_state;
extern int zas[MAX_SCR_W];

/* ---- rendering tables and buffers ------------------------------------------ */

extern unsigned char *off_scr;
extern unsigned char *shade;
extern double *tan_table, *inv_tan_table, *y_step, *x_step;
extern double *cos_table, *sin_table, *inv_cos_table, *inv_sin_table;
extern int *cost, *sint, *magict;
extern unsigned char Palette[256][3];
extern int map_mode;
extern int max_x, max_y;
extern double inv_cell_size;

/* ---- images ----------------------------------------------------------------- */

extern unsigned char *wall_textures[17];   /* 1..16 */
extern unsigned char *p_miasto, *p_reka, *p_cel, *p_wycie, *p_miasto1, *p_floor, *p_ceiling,
    *p_kosz, *p_tree, *p_car, *p_pole1, *p_pole2, *p_pole3, *p_pole4, *p_cop, *p_lim, *p_lim1,
    *p_lim2, *p_ter, *p_ter1, *p_ter2, *p_ter4, *p_ter5, *p_vase1, *p_cop1, *p_cop2, *p_copdet,
    *p_pole5, *p_tree2, *p_polec, *p_car2, *p_car1, *p_men, *p_goni, *p_maska, *p_maska1,
    *p_maska2, *p_krew1, *p_krew2, *p_krew3, *p_blod, *p_reka1, *p_bom, *licz, *p_park,
    *p_park1, *p_park2, *p_reka2, *p_tree3, *p_firek, *p_firek1, *flaki, *flaki1, *flaki2,
    *flaki3, *p_polis, *p_polis1, *p_polis2, *p_polis3, *nic, *p_dach, *p_live, *p_live1,
    *p_kosz1, *p_vase, *p_pole, *p_fire_ball, *p_dym;
extern unsigned char *p_exp[3];
extern unsigned char *p_krew[3];
extern unsigned char *m_back1, *m_back2, *m_front1, *m_front2, *m_side1, *m_side2, *m_dead,
    *m_dead1, *n_back1, *n_back2, *n_front1, *n_front2, *n_side1, *n_side2, *n_dead;

/* ---- samples ------------------------------------------------------------------ */

extern SAMPLE *muzyka, *termi, *the_sample, *gun_fire, *moto;
extern int pan, pitch;

/* ---- keyboard --------------------------------------------------------------------- */

extern volatile int keyb, keystate;
#define KS_DOWN  0x01
#define KS_UP    0x02
#define KS_LEFT  0x04
#define KS_RIGHT 0x08
#define KS_CTRL  0x10

/* ---- game logic state (names as in the original) ---------------------------------- */

extern double sec, iki, pozy1, pozx1, copx, copy, pozy, pozx, copx1, copy1, speed1, spede;
extern double klatki, pala, iki7, piko1;
extern int frames, liop, first, second;
extern int ost2, onnie, iki8, fazk, buiu, buiu1, buiu2, hah, demol,
    stora, endra, rara, fifi, piro, firee1, gunes, detree, firee, piko, bobo, boba, klatka,
    licze, ziemia, fazyz, ikoa, min1, ruchu, obuz, min2, fifo, iki4, min3, fazok, kury, fiz,
    iki2, iki3, iki1, comam, foze, foze1, min4, fazer1, fazer, faza11, zada, speed2, mina,
    razk, sose, bum, hiha, guns, raz, xxx, star, rodz, xzx, radz, lud, etap, ala, psych, glin,
    glin1, forf, forf1, taim, cops1, copsh1, rad, pok, ruchy, akct, wybu, taka, kira, copsh,
    polz, infor, polz1, limu, oneh, czas, cops, sep, wyf, wyc, fan, wfan, odsam, xxy, yyx,
    para, last, last1, wlast, wlast1, ludx, niet, ludy, endof;
extern int ludzi[64];    /* original: 11 ints, indexed by monster */
extern int ludzi1[64];
extern int krw, texty, ani, ran, tak, sa, pol, pad, leci, kraw, faza, lava, ijg, ng, fore,
    fore1;
extern int pozycja1[10], pozycja2[10];
/* wod[1..5] hold hydrant object indices; the array runs into `pl`, which
 * the original therefore also used as wod[6]. Keep that memory layout. */
extern int wod[7];
#define pl wod[6]
extern int ok, bron, jest, wala, sam, pro, prof, nie, law, rach, ohno, kir, ruch, nie1,
    zycie, nie2, nie3, ciecz, prah, blood, tarn, wale, obr, blo, blo1, odpr, smier;

/* ---- port additions ------------------------------------------------------------ */

#define IMG_BUF_SIZE   131072   /* every image buffer (see allocate_mem) */
#define MAX_IMG_BLOCKS 192
#define IMG_HISTORY    4
typedef struct {
    unsigned char *mem;
    int nloads;
    struct { char name[40]; short pitch; } loads[IMG_HISTORY];
} ImgBlock;
extern ImgBlock img_blocks[MAX_IMG_BLOCKS];
extern int num_img_blocks;
int img_block_index(const unsigned char *p);

extern int kb_keystate, virt_keystate;
extern PALLETE the_pallete;

/* game.c state that lived in main()'s stack frame or in statics */
typedef struct {
    double speed, turn, strafe;   /* local_50, local_58, port: strafing */
    int cx, cy;                   /* EDI/ESI: player cell */
    int f11_held;                 /* bVar11 */
    int jasnosc;                  /* local_38: brightness */
} GameLocals;
extern GameLocals gl;
void *dos_random_state(size_t *size);

int  save_game(void);
int  load_game(void);
int  save_exists(void);
void snapshot_new_game(void);   /* remember the start-up state of all globals */
void reset_new_game(void);      /* ...and go back to it for "Nowa gra" */
void game_over(void);           /* death / failure / ending: back to the title menu */

/* ---- functions (original names) ------------------------------------------------ */

int  game_main(void);   /* returns when the player quits */
void ray_cast(void);
void set_view_width(int w);   /* port: 320 (4:3) .. MAX_SCR_W */
void sort_sprites(int *buf);
void draw_sprite(int *buf, Tsprite *spr);
void draw_monster(int *buf, Tmonster *mon);
void loadmap(const char *name);
void loadmap2(const char *name);
void move_fire_ball(Tsprite *spr);
void check_bullet_collison_with_monster(Tsprite *spr);
void monster_move(Tmonster *mon);
void map(void);
void allocate_mem(void);
void load_gfx_data(void);
void setmode(short mode);
void load_pcx(const char *name, unsigned char *dst, short pitch);
void set_pal(unsigned char pal[][3], int add);
void build_tables(void);
void keyboard_handler(uint8_t scancode);

/* DJGPP random(): 31-bit, glibc-compatible additive generator */
long dos_random(void);

#endif
