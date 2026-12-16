/*
 * main() of START.EXE (main @ 0x260c) and the game's global variables.
 *
 * The original main() is one big function that restarts itself recursively
 * (`main();`) to move on to the next mission, using `fifo`, `razk` and `sa`
 * as "already done" guards for the one-time parts. The port keeps that
 * structure but turns the recursion into a loop: game_stage() returns
 * STAGE_NEXT where the original called main(), and game_main() runs it again.
 */
#include "hp.h"

#include <math.h>
#include <setjmp.h>
#include <stdlib.h>
#include <string.h>

/* ====================================================================== */
/* globals                                                                 */
/* ====================================================================== */

int world[31][31];
int world1[31][31];
int start_x, start_y;
int x, y, view_angle;
int num_monsters, num_objects;
Tmonster *monster;
Tsprite *object;
int close_sprites[100][2];
Tsprite fire_ball;
int explosion_state;
int zas[MAX_SCR_W];

unsigned char *off_scr;
unsigned char *shade;
double *tan_table, *inv_tan_table, *y_step, *x_step;
double *cos_table, *sin_table, *inv_cos_table, *inv_sin_table;
int *cost, *sint, *magict;
unsigned char Palette[256][3];
int map_mode = -1;
int max_x = 3840, max_y = 3840;
double inv_cell_size = 1.0 / 128.0;

unsigned char *wall_textures[17];
unsigned char *p_miasto, *p_reka, *p_cel, *p_wycie, *p_miasto1, *p_floor, *p_ceiling,
    *p_kosz, *p_tree, *p_car, *p_pole1, *p_pole2, *p_pole3, *p_pole4, *p_cop, *p_lim, *p_lim1,
    *p_lim2, *p_ter, *p_ter1, *p_ter2, *p_ter4, *p_ter5, *p_vase1, *p_cop1, *p_cop2, *p_copdet,
    *p_pole5, *p_tree2, *p_polec, *p_car2, *p_car1, *p_men, *p_goni, *p_maska, *p_maska1,
    *p_maska2, *p_krew1, *p_krew2, *p_krew3, *p_blod, *p_reka1, *p_bom, *licz, *p_park,
    *p_park1, *p_park2, *p_reka2, *p_tree3, *p_firek, *p_firek1, *flaki, *flaki1, *flaki2,
    *flaki3, *p_polis, *p_polis1, *p_polis2, *p_polis3, *nic, *p_dach, *p_live, *p_live1,
    *p_kosz1, *p_vase, *p_pole, *p_fire_ball, *p_dym;
unsigned char *p_exp[3];
unsigned char *p_krew[3];
unsigned char *m_back1, *m_back2, *m_front1, *m_front2, *m_side1, *m_side2, *m_dead,
    *m_dead1, *n_back1, *n_back2, *n_front1, *n_front2, *n_side1, *n_side2, *n_dead;

SAMPLE *muzyka, *termi, *the_sample, *gun_fire, *moto;
int pan = 128, pitch = 1000;

volatile int keyb, keystate;

double sec, iki = 100.0, pozy1 = 4.0, pozx1 = 4.0, copx, copy, pozy, pozx, copx1, copy1,
    speed1, spede;
double klatki, pala, iki7, piko1;
int frames, liop = 30, first, second;
int ost2, onnie, iki8, fazk, buiu, buiu1, buiu2, hah, demol,
    stora, endra, rara, fifi, piro, firee1, gunes, detree, firee, piko, bobo, boba, klatka,
    licze, ziemia, fazyz, ikoa, min1, ruchu, obuz, min2, fifo, iki4, min3, fazok, kury, fiz,
    iki2, iki3, iki1, comam, foze, foze1, min4, fazer1, fazer, faza11, zada, speed2, mina,
    razk, sose, bum, hiha, guns, raz, xxx, star, rodz, xzx, radz, lud, etap, ala, psych, glin,
    glin1, forf, forf1, taim, cops1, copsh1, rad, pok, ruchy, akct, wybu, taka, kira, copsh,
    polz, infor, polz1, limu, oneh, czas, cops, sep, wyf, wyc, fan, wfan, odsam, xxy, yyx,
    para, last, last1, wlast, wlast1, ludx, niet, ludy, endof;
int ludzi[64];
int ludzi1[64];
int krw, texty, ani, ran, tak, sa, pol, pad, leci, kraw, faza, lava, ijg, ng, fore, fore1;
int pozycja1[10], pozycja2[10];
int wod[7];
int ok, bron, jest, wala, sam, pro, prof, nie, law, rach, ohno, kir, ruch, nie1,
    zycie, nie2, nie3, ciecz, prah, blood, tarn, wale, obr, blo, blo1, odpr, smier;

PALLETE the_pallete;

GameLocals gl = { 0, 0, 0, 0, 0, 0, 5 };

/* Where the first stage starts: -1 = original behaviour (menu.pcx / save
 * markers), 0 = new game, 1..6 = `pok` (--mission). Set by game_main(). */
static int start_pok = -1;

/* port: death, mission failure and the ending return to the title menu
 * instead of exiting the program */
static jmp_buf menu_jmp;

void game_over(void)
{
    stop_all_samples();
    longjmp(menu_jmp, 1);
}

/* ====================================================================== */
/* DJGPP random()                                                          */
/* ====================================================================== */

/* BSD/glibc TYPE_3 additive feedback generator with the default seed 1,
 * so monsters wander exactly as in the original. */
static struct {
    int32_t r[34];
    int f, b, init;
} rng;

void *dos_random_state(size_t *size)
{
    *size = sizeof rng;
    return &rng;
}

long dos_random(void)
{
    int32_t *r = rng.r;
    if (!rng.init) {
        int32_t s = 1;
        r[0] = s;
        for (int i = 1; i < 31; i++) {
            int32_t hi = s / 127773, lo = s % 127773;
            s = 16807 * lo - 2836 * hi;
            if (s < 0)
                s += 2147483647;
            r[i] = s;
        }
        rng.f = 3;
        rng.b = 0;
        /* rotate into ring buffer form: state[0..30], fptr = 3, rptr = 0 */
        rng.init = 1;
        for (int i = 0; i < 310; i++)
            dos_random();
    }
    r[rng.f] = (int32_t)((uint32_t)r[rng.f] + (uint32_t)r[rng.b]);
    long result = (long)((uint32_t)r[rng.f] >> 1);
    if (++rng.f >= 31)
        rng.f = 0;
    if (++rng.b >= 31)
        rng.b = 0;
    return result;
}

/* ====================================================================== */
/* helpers for the repeated text-mode screens                              */
/* ====================================================================== */


void wait_retrace_ticks(int n)
{
    int t = retrace_count();
    while (retrace_count() - t < n)
        sys_idle();
}

/* `do {} while (keyb != sc);` */
void wait_key(int sc)
{
    /* port: require a fresh press (the original could fall straight through
     * if the key was still down from gameplay) */
    keyb = 0;
    while (keyb != sc)
        sys_idle();
}

/* `_keyb = 1; do {} while (_keyb != 0x39);`
 *
 * Port fix: the original left keyb == 0x39 after the screen was dismissed,
 * so the next game frame still saw "Space pressed" and, while the player was
 * standing next to the trigger, opened the very same screen again - forever,
 * because dismissing it needs another Space. Wait for the release and clear
 * keyb so a dismissal is never also a trigger. See docs/DEVIATIONS.md. */
static void wait_space(void)
{
    keyb = 1;
    while (keyb != 0x39)
        sys_idle();
    while (keyb == 0x39)
        sys_idle();
    keyb = 0;
}

static void reload_palette(void)
{
    FILE *f = dos_fopen("dane/pal.dat", "rb");
    if (f) {
        if (fread(Palette, 0x300, 1, f) != 1)
            memset(Palette, 0, sizeof Palette);
        fclose(f);
    }
}

/* Back from a text screen: fopen pal.dat; fread; setmode(0x13); set_pal */
static void back_to_game(void)
{
    reload_palette();
    setmode(0x13);
    set_pal(Palette, gl.jasnosc);
}

static void stop_all(void)
{
    stop_sample(muzyka);
    stop_sample(the_sample);
    stop_sample(gun_fire);
    stop_sample(moto);
}

static void screen_title(const char *misja)
{
    setmode(3);
    con_textcolor(0xe);
    con_cprintf("%s", misja);
    con_printf("\n");
}

static void screen_prompt(void)
{
    con_textcolor(0xf);
    con_cprintf("\n<SPACJA>     ");
}

static void say(const char *wav)
{
    the_sample = load_sample(wav);
    play_sample(the_sample, 0xff, pan, pitch, 0);
}

static void play_music(void)
{
    play_sample(muzyka, MUSIC_VOL, 0x80, 1000, -1);
}

/* Mission failure screens end the program, as in the original. */
void mission_failed(const char *misja, const char *line1, const char *line2, const char *wav)
{
    screen_title(misja);
    con_printf("%s", line1);
    con_printf("%s", line2);
    screen_prompt();
    stop_sample(moto);
    stop_sample(gun_fire);
    stop_sample(the_sample);
    say(wav);
    wait_space();
    game_over();
}

static void load_exp(const char *a, const char *b, const char *c)
{
    load_pcx(a, p_exp[0], 0x80);
    load_pcx(b, p_exp[1], 0x80);
    load_pcx(c, p_exp[2], 0x80);
}

static void exp_fireball(void)
{
    load_pcx("dane/fireball.pcx", p_fire_ball, 0x80);
    load_exp("dane/fireball.pcx", "dane/fireball.pcx", "dane/fireball.pcx");
}

static void shoot(void)
{
    if (ani == 0)
        blood = 0;
    fire_ball.x = x;
    fire_ball.y = y;
    fire_ball.image = p_fire_ball;
    fire_ball.size = 0x14;
    fire_ball.angle = view_angle;
    move_fire_ball(&fire_ball);
}

static void leave_vehicle(int idx, unsigned char *img, int code, int *lx, int *ly)
{
    stop_sample(moto);
    sam = 0;
    odsam = 0;
    object[idx].y = ludy << 7 | 0x40;
    object[idx].x = ludx << 7 | 0x40;
    object[idx].image = img;
    world[ludx][ludy] = code;
    *lx = ludx;
    *ly = ludy;
}

/* Weapon set used when a mission starts with the shotgun (Misja 2..5). */
static void arm_shotgun(void)
{
    load_pcx("dane/fireball.pcx", p_fire_ball, 0x80);
    load_exp("dane/exp1.pcx", "dane/exp2.pcx", "dane/exp3.pcx");
    gun_fire = load_sample("dane/wav/dubeltow.wav");
    load_pcx("dane/1.pcx", p_reka, 100);
    bron = 2;
}

static void arm_bazooka(void)
{
    gun_fire = load_sample("dane/wav/firebazo.wav");
    load_pcx("dane/bazook.pcx", p_reka, 100);
    load_pcx("dane/rakieta.pcx", p_fire_ball, 0x80);
    load_exp("dane/exp1b.pcx", "dane/exp2b.pcx", "dane/exp3b.pcx");
    bron = 6;
}

static void enter_vehicle(int kind, const char *engine, const char *wycie, short wycie_pitch,
                          const char *m0, const char *m1, short p1, const char *m2, short p2)
{
    tak = 0;
    sam = kind;
    moto = load_sample(engine);
    exp_fireball();
    load_pcx(wycie, p_wycie, wycie_pitch);
    load_pcx(m0, p_maska, 0x140);
    load_pcx(m1, p_maska1, p1);
    load_pcx(m2, p_maska2, p2);
}

/* Neighbour cells as the original addressed them (world is [x][y]). */
static int *wcell(int cx, int cy)
{
    static int dummy;
    long i = (long)cx * 31 + cy;
    if (i < 0 || i >= 31 * 31) { dummy = 0; return &dummy; }
    return &world[0][0] + i;
}

/* `cell < 1` test on the neighbour of (fx, fy) used by the chasing NPCs */
static int free_cell(int fx, int fy) { return *wcell(fx, fy) < 1; }
static int empty_cell(int fx, int fy) { return *wcell(fx, fy) == 0; }

/* ====================================================================== */
/* one run of main()                                                       */
/* ====================================================================== */

enum { STAGE_QUIT, STAGE_NEXT };

static void intro(void)
{
    static const char L26[] = "\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4";
    static const char L20[] = "\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4";
    static const char L32[] = "\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4";

    setmode(0x13);
    setmode(3);
    con_textbackground(0);
    con_textcolor(0xf);
    for (int i = 0; i < 10; i++) con_printf("\n");
    con_textcolor(0); con_cprintf(L32);
    con_textcolor(0xf); con_cprintf("Wykop GameDev  \n");
    con_textcolor(0); con_cprintf(L32);
    con_printf("\n"); con_printf("\n");
    con_cprintf("\n"); con_cprintf(L26);
    con_textcolor(0xf); con_cprintf("    KWEJK Arts Studio     \n");
    con_textcolor(0);
    wait_retrace_ticks(100);
    get_pallete(the_pallete);
    fade_out(1);
    set_pallete(the_pallete);
    con_clrscr();
    con_textbackground(0);
    con_textcolor(0xf);
    for (int i = 0; i < 12; i++) con_printf("\n");
    con_cprintf("\n"); con_cprintf(L20);
    con_textcolor(0xf); con_cprintf("prezentuja gre pod tytulem \n");
    con_textcolor(0);
    wait_retrace_ticks(100);
    fade_out(1);
    stop_sample(muzyka);
}

static int file_exists(const char *name)
{
    FILE *f = dos_fopen(name, "r");
    if (!f)
        return 0;
    fclose(f);
    return 1;
}

static void touch(const char *name)
{
    FILE *f = dos_fopen(name, "w");
    if (f)
        fclose(f);
}

/* The "next mission" screens (endof > 140). Returns 1 if one was shown. */
static int next_mission(void)
{
    struct M {
        int from_etap, from_pok, to;
        const char *title, *l1, *l2, *l3, *wav, *music;
    };
    static const struct M ms[] = {
        { 6, 6, 7, "Misja 7\n", "Przy naszym pojezdzie dostaniesz dalsze info i\n",
          "ostatnie zlecenie - zabic Karola Wojtyle. \n", NULL, "dane/wav/gadka14.wav", "dane/muzyka1.wav" },
        { 5, 5, 6, "Misja 6\n", "WOJTYLA: Ale mnie wkurwiles, ide spuscic wpierdol dla ciebie!\n",
          "Nigdy nie uda ci sie uwolnic dzieci, ktore zamknalem w katakumbach!         \n", NULL,
          "dane/wav/gadka22.wav", "dane/muzyka1.wav" },
        { 4, 4, 5, "Misja 5\n", "Przy naszym pojezdzie dostaniesz dalsze info i\n",
          "opatrzysz rany. Po drodze przeszukaj kosze na smieci.  \n", NULL,
          "dane/wav/gadka16.wav", "dane/muzyka1.wav" },
        { 3, 3, 4, "Misja 4\n", "Przy naszym pojezdzie dostaniesz dalsze info i\n",
          "duzo ladnych rzeczy. \n", NULL, "dane/wav/gadka14.wav", "dane/muzyka1.wav" },
        { 2, 2, 3, "Misja 3\n", "Czas nasrac Wojtyle na wycieraczke xD Zestaw \n",
          "czterech soczystych stolcow  \n", "znajdziesz w koszach na smieci. \n",
          "dane/wav/gadka9.wav", NULL },
        { 0, 1, 2, "Misja 2\n", "WIADOMOSC: Nowa partia dzieci przybedzie   \n",
          "dzis do miasta. Znajdz nasz grozny spychacz - \n", "dostaniesz nowe zlecenie.\n",
          "dane/wav/gadka14.wav", NULL },
    };

    for (size_t i = 0; i < sizeof ms / sizeof ms[0]; i++) {
        const struct M *m = &ms[i];
        if (!(endof > 0x8c && (etap == m->from_etap || pok == m->from_pok)))
            continue;
        endof = 0;
        stop_all();
        if (m->to == 7)
            stop_sample(termi);
        screen_title(m->title);
        con_printf("%s", m->l1);
        con_printf("%s", m->l2);
        if (m->l3)
            con_printf("%s", m->l3);
        screen_prompt();
        if (m->to >= 6) {
            arm_bazooka();
        } else {
            arm_shotgun();
        }
        if (m->to == 7)
            pol = 0x46;
        ruch = 0;
        rach = 0;
        ani = 0;
        sam = 0;
        odsam = 0;
        say(m->wav);
        wait_space();
        stop_sample(the_sample);
        back_to_game();
        if (m->to >= 6)
            gunes = 2;
        zycie = 0;
        sa = 1;
        ijg = 0;
        ng = 0;
        if (m->to >= 4)
            guns = 3;
        etap = m->to;
        if (m->music)
            muzyka = load_sample(m->music);
        play_music();
        return 1;
    }
    return 0;
}

static int game_loop(void);

static int game_stage(void)
{
    if (fifo == 0) {
        fifo = 1;
        /* INT 9 hook, allegro_init, install_timer, install_sound: sys_init() */
    }
    if (razk == 0) {
        razk = 1;
        intro();
    }
    gun_fire = load_sample("dane/wav/szum.wav");

    /* progress markers: an empty file per mission reached */
    if (etap == 2) touch("dane/misja2.sav");
    if (etap == 3) touch("dane/kuku3.sav");
    if (etap == 4) touch("dane/hahana4.sav");
    if (etap == 5) touch("dane/oo_na5.sav");
    if (etap == 6) touch("dane/hoho.sav");
    if (etap == 7) touch("dane/ostatni7.sav");

    if (file_exists("dane/misja2.sav")) {
        pok = 1;
        texty = 1;
        endof = 0x8c;
    }
    if (onnie == 0) {
        if (file_exists("dane/kuku3.sav")) pok = 2;
        if (file_exists("dane/hahana4.sav")) pok = 3;
        if (file_exists("dane/oo_na5.sav")) pok = 4;
        if (file_exists("dane/hoho.sav")) pok = 5;
        if (file_exists("dane/ostatni7.sav")) pok = 6;
    }
    if (etap > 0 || onnie == 1) {
        texty = 0;
        endof = 0;
    }
    int chosen = 0;
    if (etap == 0 && start_pok >= 0) {
        /* port: the title menu (or --mission) already chose; it stands
         * in for the menu.pcx "1 - nowa gra / 2 - kontynuuj" prompt below */
        if (start_pok == 0) {
            onnie = 1;
            pok = 0;
            texty = 0;
            endof = 0;
        } else {
            pok = start_pok;
            texty = 1;
            endof = 0x8c;
            onnie = 1;   /* keep this pok instead of the highest save */
        }
        start_pok = -1;
        chosen = 1;
    }
    if (etap == 0 && texty == 1 && !chosen) {
        show_pcx_screen("dane/menu.pcx", the_pallete);
        set_pallete(the_pallete);
        while (keyb < 2 || keyb > 3)
            sys_idle();
        if (keyb == 2) {
            onnie = 1;
            pok = 0;
            texty = 0;
            endof = 0;
        }
    }

    allocate_mem();
    con_clrscr();
    con_textbackground(1);
    con_textcolor(0xe);
    con_textbackground(0);
    con_textcolor(0xe);
    con_printf("\n");
    load_gfx_data();
    build_tables();
    if (sa == 0) {
        setmode(0x13);
        setmode(3);
        con_textbackground(1);
        con_textcolor(0xe);
        con_cprintf("Niszczyciel (C) Tomasz Raniszewski 1999 r.\n");
        con_textbackground(0);
        con_textcolor(0xe);
        con_printf("\n");
        con_cprintf("\nSterowanie\n");
        con_printf("\n");
        con_printf("Strzalki................ruch\n");
        con_printf("Ctrl..................strzal\n");
        con_printf("Spacja......wejdz do pojazdu\n");
        con_printf("W................Wycieraczki\n");
        con_printf("F11..................swiatlo\n");
        con_cprintf("\n<SPACJA> ");
        /* Unreachable in practice: allocate_mem() above already set sa = 1,
         * so the original never showed this screen either. Should it ever
         * run, the original waits for 'S' (0x1f) although the screen says
         * <SPACJA>; the port accepts both. */
        while (keyb != 0x1f && keyb != 0x39)
            sys_idle();
        while (keyb == 0x1f || keyb == 0x39)
            sys_idle();
        keyb = 0;
    }

    lava = 0;
    if (etap == 0) loadmap2("dane/level2-p.map");
    if (etap == 2) loadmap2("dane/level1-p.map");
    if (etap == 0) loadmap("dane/level1.map");
    if (etap == 2) { loadmap("dane/level2.map"); guns = 3; }
    if (etap == 3) { loadmap2("dane/level3-p.map"); loadmap("dane/level3.map"); guns = 3; }
    if (etap == 4) { loadmap2("dane/level4-p.map"); loadmap("dane/level4.map"); guns = 3; }
    if (etap == 5) { loadmap2("dane/level5-p.map"); loadmap("dane/level5.map"); guns = 3; }
    if (etap == 6) {
        loadmap2("dane/levelx-p.map"); loadmap("dane/levelx.map"); gunes = 2; guns = 3;
        /* port: the Papanator starts at his initial cell. The original walked
         * pozx1/pozy1 towards the player in every mission and only reset them
         * when the program started, so after missions 1-5 he could start
         * inside the sealed-off rooms of this map. */
        pozx1 = 4.0;
        pozy1 = 4.0;
    }
    if (etap == 7) { loadmap2("dane/level6-p.map"); loadmap("dane/level6.map"); gunes = 2; guns = 3; }

    if (etap == 0) {
        if (texty == 0) {
            screen_title("Misja 1\n");
            con_printf("W miescie grasuje grozna szajka pedofili\n");
            con_printf("Musisz uratowac biedne dzieci... \n");
            con_textcolor(10);
            con_cprintf("\nPoszukaj UZI w 3. smietniku\n");
            con_printf("\n");
            screen_prompt();
            the_sample = load_sample("dane/wav/gadka1.wav");
            play_sample(the_sample, 0xff, pan, 1000, 0);
            wait_space();
            stop_sample(the_sample);
        }
        muzyka = load_sample("dane/muzyka.wav");
        play_music();
    }

    setmode(0x13);
    gl.jasnosc = 5;
    set_pal(Palette, gl.jasnosc);
    x = start_x << 7 | 0x40;
    y = start_y << 7 | 0x40;
    view_angle = 0x1e0;
    fire_ball.angle = -1;
    first = (int)dos_clock();
    gl.speed = gl.turn = gl.strafe = 0;   /* fresh locals in each main() */
    gl.f11_held = 0;
    return game_loop();
}

/* Development aid: HP_SNAP="N,M,..." writes the raw frame buffer at those
 * frame numbers to HP_SHOTDIR/snap_N.raw, for exact before/after diffs of
 * renderer changes (deterministic without input: frames drive everything). */
static void debug_snapshot(void)
{
    static const char *list;
    static int init;
    if (!init) {
        init = 1;
        list = getenv("HP_SNAP");
    }
    if (!list)
        return;
    char key[16];
    snprintf(key, sizeof key, ",%d,", frames);
    char buf[512];
    snprintf(buf, sizeof buf, ",%s,", list);
    if (!strstr(buf, key))
        return;
    const char *dir = getenv("HP_SHOTDIR");
    char path[1024];
    snprintf(path, sizeof path, "%s/snap_%d.raw", dir ? dir : ".", frames);
    FILE *f = fopen(path, "wb");
    if (f) {
        fwrite(off_scr, 1, (size_t)scr_w * 200, f);
        fclose(f);
    }
}

/* The frame loop of main(). Entered from game_stage() or after loading a
 * saved game; returns STAGE_NEXT for the next mission, STAGE_QUIT on Esc. */
static int game_loop(void)
{
    double dx, dy;   /* local_40, local_48 */
    ModernInput in;

    for (;;) {
        if (keyb == 1) {
            second = (int)dos_clock();
            sec = (double)((second - first) / DOS_CLOCKS_PER_SEC);   /* integer division, as in the original */
            return STAGE_QUIT;
        }
        /* port: quick save / load */
        if (keyb == 0x3f) {
            keyb = 0;
            osd_message(save_game() ? "Zapisano gre" : "Nie udalo sie zapisac gry");
        }
        if (keyb == 0x40) {
            keyb = 0;
            if (load_game())
                osd_message("Wczytano gre");
            else
                osd_message("Brak zapisu");
        }
        dx = 0;
        dy = 0;
        /* port: on foot the view follows the window up to 16:9; vehicles
         * keep the original 4:3 (their cockpits are 320 pixels wide) */
        set_view_width(sam == 0 ? vga_view_columns() : 320);
        ray_cast();
        if (map_mode == 1)
            map();
        debug_snapshot();
        for (int i = 0; i < num_monsters; i++)
            if (monster[i].state == 1)
                monster_move(&monster[i]);
        vga_present_frame(off_scr, scr_w);
        frames++;

        /* port: WASD / mouse / gamepad on top of the original keys */
        input_poll(&in);
        virt_keystate = (in.forward ? KS_UP : 0) | (in.back ? KS_DOWN : 0) | (in.fire ? KS_CTRL : 0);
        if (sam > 0)   /* in a vehicle, A/D and the sticks steer */
            virt_keystate |= (in.strafe_left || in.steer_left ? KS_LEFT : 0) |
                             (in.strafe_right || in.steer_right ? KS_RIGHT : 0);
        keystate = kb_keystate | virt_keystate;
        int key_this_frame = keyb;

        /* vehicles run people over: an invisible shot ahead while moving */
        if (sam > 0 && gl.speed > 10.0 && sose == 0)
            shoot();

        /* --- mission 3: placing the four "mines" ----------------------- */
        if (taim > 0)
            taim--;
        if (zada == 1 && mina == 0) {
            load_pcx("dane/1.pcx", p_reka, 100);
            zada = 2;
            taim = 0x96;
        }
        if (pol > 0 && texty > 0)
            zada = 0;
        if (zada == 2 && taim < 0x15) {
            if (taim == 0x14)
                load_pcx("dane/1b.pcx", p_bom, 0x80);
            if (taim == 0xf) {
                load_pcx("dane/2b.pcx", p_bom, 0x80);
                gun_fire = load_sample("dane/wav/bum.wav");
                play_sample(gun_fire, 0xff, pan, pitch, 0);
                play_sample(gun_fire, 0xff, pan, pitch, 0);
                play_sample(gun_fire, 0xff, pan, pitch, 0);
                world[2][4] = 0xd;
                world[4][4] = 0xd;
                world[4][3] = 0xd;
                world[4][2] = 0xd;
                world1[2][4] = 0xd;
                world1[3][4] = 0xd;
                world1[4][4] = 0xd;
                world1[4][3] = 0xd;
                world1[4][2] = 0xd;
            }
            if (taim == 10)
                load_pcx("dane/3b.pcx", p_bom, 0x80);
            if (taim == 5)
                load_pcx("dane/4b.pcx", p_bom, 0x80);
            if (taim == 0) {
                load_pcx("dane/5b.pcx", p_bom, 0x80);
                zada = 0;
                texty = 9;
            }
            object[min1].image = p_bom;
            object[min2].image = p_bom;
            object[min3].image = p_bom;
            object[min4].image = p_bom;
        }
        if ((keystate & KS_CTRL) && zada == 1 && taim == 0) {
            if (gl.cx > 5 || gl.cy > 5) {
                stop_sample(muzyka);
                mission_failed("Misja 3\n", "Patrz gdzie stawiasz kloce.    \n",
                               "Fiasko misji.        \n", "dane/wav/gadka12.wav");
            }
            taim = 10;
            int m = mina == 4 ? min1 : mina == 3 ? min2 : mina == 2 ? min3 : mina == 1 ? min4 : -1;
            if (m >= 0) {
                object[m].x = gl.cx << 7 | 0x40;
                object[m].y = gl.cy << 7 | 0x40;
            }
            gun_fire = load_sample("dane/wav/mymmag.wav");
            play_sample(gun_fire, 0xff, pan, pitch, 0);
            mina--;
            if (mina == 1) load_pcx("dane/1l.pcx", licz, 0x46);
            if (mina == 2) load_pcx("dane/2l.pcx", licz, 0x46);
            if (mina == 3) load_pcx("dane/3l.pcx", licz, 0x46);
        }

        /* --- fire ------------------------------------------------------- */
        if ((keystate & KS_CTRL) && zada == 0) {
            jest = 1;
            wala = 1;
            if (ani == 0)
                ok = 1;
            if (bron == 4 || (bron == 5 && ani == 2))
                ok = 1;
            if (bron == 3 && ani == 1)
                ok = 1;
            if (ok == 1) {
                leci = 0;
                shoot();
            }
            ok = 0;
        }

        /* --- getting out of a vehicle ------------------------------------ */
        if (keyb == 0x39 && sam == 1 && odsam > 0x32)
            leave_vehicle(fan, p_car, -10, &last, &last1);
        if (keyb == 0x39 && sam > 1 && odsam > 0x32)
            leave_vehicle(wfan, p_car1, -0xb, &wlast, &wlast1);

        if (mina > 3 && zada == 0 && comam == 0) {
            stop_sample(muzyka);
            comam = 1;
            screen_title("Misja 3\n");
            con_printf("Znajdz duzy walec po \n");
            con_printf("duzo ladnych rzeczy. \n");
            screen_prompt();
            stop_sample(moto);
            stop_sample(gun_fire);
            stop_sample(the_sample);
            say("dane/wav/gadka11.wav");
            wait_space();
            stop_sample(the_sample);
            back_to_game();
            play_music();
        }

        /* --- mission complete -> next mission ---------------------------- */
        if (texty == 1 && pol < 0x1e)
            endof++;
        if (next_mission())
            return STAGE_NEXT;

        if (smier == 0x19 && texty == 0 && etap == 6) {
            smier = 0x1a;
            stop_sample(muzyka);
            screen_title("Misja 6\n");
            con_printf("To byl Papanator! Zniszcz katakumby.   \n");
            screen_prompt();
            stop_sample(moto);
            stop_sample(gun_fire);
            stop_sample(the_sample);
            wait_space();
            stop_sample(the_sample);
            back_to_game();
            play_music();
        }
        if (texty == 9) {
            if (++obuz > 0x14) {
                obuz = 0;
                texty = 1;
                stop_sample(muzyka);
                pol = 0x46;
                screen_title("Misja 1\n");
                con_printf("Dobra robota.\n");
                if (etap == 0) con_printf("Taki niezywy xDDD \n");
                if (etap == 2) con_printf("Ale uwazaj!     ");
                if (etap == 3) con_printf("Jeblo smrodem xD\n");
                if (etap == 4) con_printf("Dobrze, ze zdech.   ");
                con_printf("Pilnuj dupski\n");
                con_printf("swoje bo sciga cie bojowka Cenzopapistow! \n");
                screen_prompt();
                stop_sample(moto);
                if (etap == 2 || etap == 4) {
                    sam = 0;
                    odsam = 0;
                    object[wfan].y = ludy << 7 | 0x40;
                    object[wfan].x = ludx << 7 | 0x40;
                    object[wfan].image = p_car1;
                    world[ludx][ludy] = -0xb;
                    wlast = ludx;
                    wlast1 = ludy;
                }
                stop_sample(gun_fire);
                stop_sample(the_sample);
                say("dane/wav/gadka5.wav");
                wait_space();
                stop_sample(the_sample);
                back_to_game();
                play_music();
            }
        }

        /* --- Space next to the bulldozer / roller / tank ----------------- */
        if (keyb == 0x39 && etap == 3 && tak == 2 && mina > 3) {
            stop_sample(muzyka);
            screen_title("Misja 3\n");
            zada = 1;
            load_pcx("dane/mina.pcx", p_reka, 100);
            con_printf("Fekal jest z ciebie dumny\n");
            con_printf("Zanies kupsztale pod dom Wojtyly i rozstaw je wokol budynku    \n");
            con_printf("ADRES: Zgoda 18/2 95-200 Pabianice\n");
            screen_prompt();
            stop_sample(the_sample);
            stop_sample(gun_fire);
            say("dane/wav/gadka10.wav");
            wait_space();
            stop_sample(the_sample);
            back_to_game();
            play_music();
        }
        if ((keyb == 0x39 && tak == 2 && guns < 3 && etap != 4) ||
            (keyb == 0x39 && tak == 2 && mina < 4 && etap == 3)) {
            stop_sample(muzyka);
            screen_title("Misja 1\n");
            con_printf("Spychacz twardo co xD \n");
            con_printf("Wroc tu jak ogarniesz bron ziomeczku.\n");
            screen_prompt();
            stop_sample(the_sample);
            stop_sample(gun_fire);
            say("dane/wav/gadka4.wav");
            wait_space();
            stop_sample(the_sample);
            back_to_game();
            play_music();
        }
        if (keyb == 0x39 && tak == 2 && guns == 3 && etap == 0) {
            stop_sample(muzyka);
            screen_title("Misja 1\n");
            con_printf("Spychacz twardo co xD \n");
            con_printf("Zabij prof. Bialkova\n");
            con_printf("\n");
            con_printf("Znajdziesz go pod siedziba jego pedofilskiego portalu\n");
            stop_sample(the_sample);
            screen_prompt();
            stop_sample(gun_fire);
            say("dane/wav/gadka3.wav");
            wait_space();
            stop_sample(the_sample);
            back_to_game();
            object[pro].image = p_men;
            object[pro].solid = 0;
            prof = 1;
            play_music();
        }
        if (keyb == 0x11 && sam == 1 && wyc == 0)
            wyc = 1;

        if (keyb == 0x39 && tak == 2 && etap == 2) {
            if (infor < 2) {
                infor = 1;
                object[limu].image = p_lim;
                screen_title("Misja 2\n");
                con_printf("Karol J. Wojtyla\n");
                con_printf("po dokonaniu gwaltu probuje uciec  \n");
                con_printf("ale cos mu sie pojebalo. \n");
                con_printf("Zgubil droge i zapierdala wokol miasta jak szalony \n");
                con_printf("w swoim Papamobile - bialym Passacie TDI w gazie rocznik 1999. \n");
                con_printf("Musisz go rozjebac zanim ucieknie, elo\n");
                screen_prompt();
                stop_sample(the_sample);
                stop_sample(gun_fire);
                say("dane/wav/gadka7.wav");
                stop_sample(muzyka);
                wait_space();
                stop_sample(the_sample);
                back_to_game();
                play_sample(muzyka, 0xff, pan, pitch, -1);
            }
        }
        if (etap == 2 && infor == 2) {
            infor = 3;
            load_pcx("dane/pal1.pcx", p_lim, 0x80);
            load_pcx("dane/pal2.pcx", p_lim1, 0x80);
            load_pcx("dane/pal3.pcx", p_lim2, 0x80);
            screen_title("Misja 2\n");
            con_printf("Wojtyla spierdolil ale Papamobile tak\n");
            con_printf("bardzo rozjebane. Idz po spychacz i\n");
            con_printf("rozpierdol je do konca. \n");
            screen_prompt();
            stop_sample(the_sample);
            stop_sample(gun_fire);
            say("dane/wav/gadka8.wav");
            stop_sample(muzyka);
            wait_space();
            stop_sample(the_sample);
            back_to_game();
            play_sample(muzyka, 0xff, pan, pitch, -1);
        }
        if (keyb == 0x39 && tak == 2 && etap == 4 && texty == 0) {
            if (bobo == 0) {
                object[boba].image = p_men;
                stop_all();
                screen_title("Misja 4\n");
                con_printf("Bialkov przezyl poprzedni   \n");
                con_printf("zamach! Przejedz skurwysyna walcem.\n");
                screen_prompt();
                say("dane/wav/gadka15.wav");
                wait_space();
                stop_sample(the_sample);
                back_to_game();
                bobo = 1;
                play_music();
            }
            psych = 0;
            enter_vehicle(3, "dane/wav/k2.wav", "dane/komin.pcx", 0x8c,
                          "dane/wal1.pcx", "dane/wal2.pcx", 0x140, "dane/wal3.pcx", 0x140);
        }
        if (keyb == 0x39 && tak == 2 && etap == 7 && texty == 0) {
            stop_all();
            screen_title("Misja 7\n");
            con_printf("Wojtyla ukrywa sie w koszach\n");
            con_printf("za budynkiem policji!  \n");
            screen_prompt();
            say("dane/wav/gadka20.wav");
            wait_space();
            stop_sample(the_sample);
            back_to_game();
            play_music();
            enter_vehicle(3, "dane/wav/k2.wav", "dane/komin.pcx", 0x8c,
                          "dane/tank.pcx", "dane/tank1.pcx", 0x140, "dane/wal3.pcx", 0x140);
        }
        if (keyb == 0x39 && tak == 2 && etap == 2 && infor == 3)
            enter_vehicle(2, "dane/wav/k2.wav", "dane/komin.pcx", 0x8c,
                          "dane/bul1.pcx", "dane/bul2.pcx", 0x32, "dane/bul3.pcx", 0x32);
        if (keyb == 0x39 && tak == 2 && etap == 6) {
            enter_vehicle(4, "dane/wav/k2.wav", "dane/desto.pcx", 100,
                          "dane/bul1.pcx", "dane/bul2.pcx", 0x32, "dane/bul3.pcx", 0x32);
            view_angle = 0x578;
        }
        if (keyb == 0x39 && tak == 1)
            enter_vehicle(1, "dane/wav/silnik.wav", "dane/wyc.pcx", 0x8c,
                          "dane/maska1.pcx", "dane/maska2.pcx", 0x140, "dane/maska3.pcx", 0x140);
        tak = 0;

        if (sam > 0 && rara == 0) {
            rara = 1;
            ruch = 0;
            rach = 0;
            if (etap > 0) {
                the_sample = load_sample("dane/wav/dubeltow.wav");
                load_pcx("dane/1.pcx", p_reka, 100);
                bron = 2;
                load_pcx("dane/fireball.pcx", p_fire_ball, 0x80);
            }
        }

        /* --- weapon selection (on foot) ---------------------------------- */
        if (sam == 0) {
            rara = 0;
            if (keyb == 2 && ani == 0) {
                ruch = 0;
                rach = 0;
                exp_fireball();
                if (radz > 5)
                    radz = 0;
                if (radz == 1)
                    rodz++;
                if (rodz == 3)
                    rodz = 1;
                if (rodz == 1) {
                    gun_fire = load_sample("dane/wav/pila.wav");
                    load_pcx("dane/p1.pcx", p_reka, 100);
                    bron = 4;
                }
                if (rodz == 2) {
                    gun_fire = load_sample("dane/wav/szum.wav");
                    if (kraw < 2)
                        load_pcx("dane/reka.pcx", p_reka, 100);
                    if (kraw > 1)
                        load_pcx("dane/beka.pcx", p_reka, 100);
                    bron = 0;
                }
            }
            if (keyb == 5 && ani == 0 && guns > 2) {
                ruch = 0;
                rach = 0;
                gun_fire = load_sample("dane/wav/machina.wav");
                load_pcx("dane/ma.pcx", p_reka, 100);
                bron = 3;
                load_pcx("dane/fireball.pcx", p_fire_ball, 0x80);
                load_exp("dane/exp1p.pcx", "dane/exp2p.pcx", "dane/exp3p.pcx");
            }
            if (keyb == 3 && ani == 0 && guns > 0) {
                ruch = 0;
                rach = 0;
                gun_fire = load_sample("dane/wav/strzal.wav");
                load_pcx("dane/pis.pcx", p_reka, 100);
                bron = 1;
                load_pcx("dane/fireball.pcx", p_fire_ball, 0x80);
                load_exp("dane/exp1p.pcx", "dane/exp2p.pcx", "dane/exp3p.pcx");
            }
            if (keyb == 6 && ani == 0 && gunes > 0) {
                ruch = 0;
                rach = 0;
                the_sample = load_sample("dane/wav/fire.wav");
                bron = 5;
                load_pcx("dane/fire2.pcx", p_reka1, 100);
                load_pcx("dane/fire1.pcx", p_reka2, 100);
                load_pcx("dane/fire1.pcx", p_reka, 100);
                exp_fireball();
            }
            if (keyb == 7 && ani == 0 && gunes > 1) {
                ruch = 0;
                rach = 0;
                arm_bazooka();
            }
            if (keyb == 4 && ani == 0 && guns > 1) {
                ruch = 0;
                rach = 0;
                the_sample = load_sample("dane/wav/dubeltow.wav");
                load_pcx("dane/1.pcx", p_reka, 100);
                bron = 2;
                load_pcx("dane/fireball.pcx", p_fire_ball, 0x80);
                load_exp("dane/exp1.pcx", "dane/exp2.pcx", "dane/exp3.pcx");
            }
            tak = 0;

            /* --- picking things up from the bins (lava) ------------------ */
            if (lava == 1) {
                if (ani == 0 && etap > 4) {
                    keyb = 0x39;
                    lava = 0;
                    if (++gunes == 1) {
                        load_pcx("dane/fire2.pcx", p_reka1, 100);
                        load_pcx("dane/fire1.pcx", p_reka2, 100);
                        load_pcx("dane/fire1.pcx", p_reka, 100);
                        load_exp("dane/fireball.pcx", "dane/fireball.pcx", "dane/fireball.pcx");
                        bron = 5;
                    }
                    if (gunes == 2) {
                        load_pcx("dane/bazook.pcx", p_reka, 100);
                        load_pcx("dane/rakieta.pcx", p_fire_ball, 0x80);
                        load_exp("dane/exp1b.pcx", "dane/exp2b.pcx", "dane/exp3b.pcx");
                        bron = 6;
                        stop_all();
                        screen_title("Misja 5\n");
                        con_printf("Karol J. Wojtyla\n");
                        con_printf("kupil poloneza caro pick-up do porywania\n");
                        con_printf("dzieci. Ukradnij go i wysadz w powietrze.    \n");
                        screen_prompt();
                        fire_ball.angle = -1;
                        object[fan].image = p_car;
                        object[fan].solid = 0;
                        world[last][last1] = -10;
                        stora = 1;
                        say("dane/wav/gadka17.wav");
                        wait_space();
                        stop_sample(the_sample);
                        back_to_game();
                        play_music();
                    }
                }
                if (lava == 1) {
                    if (ani == 0 && etap == 3) {
                        keyb = 0x39;
                        lava = 0;
                        mina++;
                        if (mina == 1) load_pcx("dane/1l.pcx", licz, 0x46);
                        if (mina == 2) load_pcx("dane/2l.pcx", licz, 0x46);
                        if (mina == 3) load_pcx("dane/3l.pcx", licz, 0x46);
                        if (mina == 4) load_pcx("dane/4l.pcx", licz, 0x46);
                    }
                    if (lava == 1 && ani == 0 && etap == 0) {
                        keyb = 0x39;
                        guns++;
                        lava = 0;
                        if (guns == 3) {
                            stop_sample(muzyka);
                            screen_title("Misja 1\n");
                            con_printf("Zlecenie dostaniesz przy takim duzym \n");
                            con_printf("spychaczu. Boje sie go. Szybko, bo dzieciom dupy pekna! \n");
                            screen_prompt();
                            stop_sample(the_sample);
                            say("dane/wav/gadka2.wav");
                            wait_space();
                            stop_sample(the_sample);
                            back_to_game();
                            play_music();
                            gun_fire = load_sample("dane/wav/machina.wav");
                            load_pcx("dane/ma.pcx", p_reka, 100);
                            bron = 3;
                            load_pcx("dane/fireball.pcx", p_fire_ball, 0x80);
                            load_exp("dane/exp1p.pcx", "dane/exp2p.pcx", "dane/exp3p.pcx");
                        }
                        if (guns == 1) {
                            gun_fire = load_sample("dane/wav/strzal.wav");
                            load_pcx("dane/pis.pcx", p_reka, 100);
                            bron = 1;
                            load_pcx("dane/fireball.pcx", p_fire_ball, 0x80);
                            load_exp("dane/exp1p.pcx", "dane/exp2p.pcx", "dane/exp3p.pcx");
                        }
                        if (guns == 2) {
                            gun_fire = load_sample("dane/wav/dubeltow.wav");
                            load_pcx("dane/1.pcx", p_reka, 100);
                            bron = 2;
                            load_pcx("dane/fireball.pcx", p_fire_ball, 0x80);
                            load_exp("dane/exp1.pcx", "dane/exp2.pcx", "dane/exp3.pcx");
                        }
                    }
                }
            }
        }

        /* --- F11: brightness 0 / 5 / 10 ---------------------------------- */
        if (keyb != 0x57 || gl.f11_held) {
            if (keyb == 0xd7)
                gl.f11_held = 0;
        } else {
            gl.jasnosc = gl.jasnosc == 0 ? 5 : gl.jasnosc == 5 ? 10 : 0;
            reload_palette();
            set_pal(Palette, gl.jasnosc);
            gl.f11_held = 1;
        }

        /* --- steering ----------------------------------------------------- */
        if (keystate & KS_LEFT) {
            if (gl.turn < 5.0) gl.turn = 5.0;
            else if (gl.turn < 30.0) gl.turn = gl.turn + gl.turn;
        } else if (keystate & KS_RIGHT) {
            if (gl.turn > -5.0) gl.turn = -5.0;
            else if (gl.turn > -30.0) gl.turn = gl.turn + gl.turn;
        } else {
            gl.turn = 0.6 * gl.turn;
        }
        if (keystate & KS_DOWN) {
            if (gl.speed > -5.0) gl.speed = -5.0;
            else if (gl.speed > -30.0) gl.speed = 1.1 * gl.speed;
        } else if (keystate & KS_UP) {
            if (gl.speed < 5.0) gl.speed = 5.0;
            else if (gl.speed < 30.0) gl.speed = 1.1 * gl.speed;
        } else {
            gl.speed = 0.8 * gl.speed;
        }
        spede = gl.speed / 10.0;
        speed1 = gl.speed / 10.0;
        if (sam > 0) {
            if (gl.speed > 10.0) sep += 5;
            if (gl.speed < 10.0) sep -= 0x28;
            if (sep > 1000) sep = 1000;
            if (sep < 0) sep = 0;
        }
        if (sam > 0) {
            double d = 35.0 - gl.speed;
            if (d == 0.0)
                d = 0.01;
            if (etap != 7) {
                if (gl.speed > 0.0)
                    view_angle = (int)((double)view_angle - 2.5 * ((double)(int)gl.turn / d));
                if (gl.speed < -10.0)
                    gl.speed = -10.0;
                if (gl.speed < 0.0)
                    view_angle -= (int)gl.turn / 2;
            } else {
                if (gl.speed > 0.0)
                    view_angle = (int)((double)view_angle - (double)(int)gl.turn / d);
                if (gl.speed < -10.0)
                    gl.speed = -10.0;
                if (gl.speed < 0.0)
                    view_angle -= (int)gl.turn / 4;
            }
        }
        if (sam == 0)
            view_angle -= (int)gl.turn / 2;
        if (sam == 0)
            view_angle += in.turn;   /* port: mouse look / right stick */
        if (sam == 4)
            view_angle -= (int)gl.turn / 2;
        if (view_angle < 0)
            view_angle += 0x780;
        else if (view_angle > 0x780)
            view_angle -= 0x780;

        double a = (6.28 * (double)view_angle) / 1920.0;
        if (sam == 0) { dx = cos(a) * gl.speed; dy = sin(a) * gl.speed; }
        if (sam == 1) { dx = cos(a) * gl.speed * 1.5; dy = 1.5 * sin(a) * gl.speed; }
        if (sam == 2) { dx = cos(a) * gl.speed; dy = sin(a) * gl.speed; }
        if (sam == 3) { dx = (cos(a) * gl.speed) / 1.5; dy = (sin(a) * gl.speed) / 1.5; }

        /* port: strafing on foot, accelerating like walking does */
        if (sam == 0 && in.strafe_left != in.strafe_right) {
            double dir = in.strafe_right ? 1.0 : -1.0;
            if (gl.strafe * dir < 5.0) gl.strafe = 5.0 * dir;
            else if (gl.strafe * dir < 30.0) gl.strafe = 1.1 * gl.strafe;
        } else {
            gl.strafe = sam == 0 ? 0.8 * gl.strafe : 0.0;
        }
        if (sam == 0) {
            double side = (6.28 * (double)(view_angle + 480)) / 1920.0;   /* 90 degrees right */
            dx += cos(side) * gl.strafe;
            dy += sin(side) * gl.strafe;
        }

        /* crane: fixed position, limited swing */
        if (view_angle > 0x640 && sam == 4 && (keystate & KS_RIGHT))
            view_angle = 0x640;
        if (view_angle < 600 && sam == 4 && (keystate & KS_LEFT))
            view_angle = 600;
        if (sam == 4) {
            x = 0xd40;
            y = 0x240;
        }
        obr = view_angle;
        while (obr > 0x140)
            obr -= 0x140;

        if (sam == 1) {
            world[last][last1] = 0;
            object[fan].image = nic;
            if (++odsam > 2000)
                odsam = 2000;
        }
        if (sam > 1) {
            world[wlast][wlast1] = 0;
            object[wfan].image = nic;
            if (++odsam > 2000)
                odsam = 2000;
        }

        /* --- move ---------------------------------------------------------- */
        x += (int)dx;
        y += (int)dy;
        gl.cx = x / 128;
        gl.cy = y / 128;
        int fx = x & 0x7f, fy = y & 0x7f;

        /* Papamobile sprite facing (mission 2) */
        if (etap == 2) {
            if (infor == 4)
                object[limu].image = p_lim;
            if (infor == 3) {
                if (++ruchy == 1) object[limu].image = p_lim;
                if (ruchy == 3) object[limu].image = p_lim1;
                if (ruchy == 5) {
                    object[limu].image = p_lim2;
                    ruchy = -1;
                }
            }
        }
        if (infor == 1) {
            double py = (double)gl.cy;
            if (kira == 0 || kira == 2) {
                unsigned char *lo = kira == 0 ? p_lim : p_lim1, *hi = kira == 0 ? p_lim1 : p_lim;
                if (pozy < py) object[limu].image = lo;
                if (py < pozy) object[limu].image = hi;
                if (pozy < (double)(gl.cy + 2) && (double)(gl.cy - 2) < pozy)
                    object[limu].image = p_lim2;
            }
            if (kira == 1 || kira == 3) {
                object[limu].image = p_lim2;
                if (pozy < (double)(gl.cy + 3) && (double)(gl.cy - 3) < pozy)
                    object[limu].image = p_lim;
            }
        }

        /* the terminator walks towards the player (mission 6) */
        if (odpr < 0x14 && fifi < 5) {
            if ((double)gl.cx < pozx1 - 1.0 && free_cell((int)pozx1 - 1, (int)pozy1))
                pozx1 = pozx1 - 0.12;
            if (pozx1 + 1.0 < (double)gl.cx && free_cell((int)pozx1 + 1, (int)pozy1))
                pozx1 = 0.12 + pozx1;
            if ((double)gl.cy < pozy1 - 1.0 && free_cell((int)pozx1, (int)pozy1 - 1))
                pozy1 = pozy1 - 0.12;
            if (pozy1 + 1.0 < (double)gl.cy && free_cell((int)pozx1, (int)pozy1 + 1))
                pozy1 = 0.12 + pozy1;
        }
        ludy = gl.cy;
        ludx = gl.cx;
        if (ruchu == 6 && fifi == 5 && etap == 6) {
            if ((double)gl.cx < pozx1 + 4.0 && pozx1 - 4.0 < (double)gl.cx &&
                (double)gl.cy < pozy1 + 4.0 && pozy1 - 4.0 < (double)gl.cy) {
                zycie += 10;
                the_sample = load_sample("dane/wav/aaa4.wav");
                play_sample(the_sample, 0xff, pan, 1000, 0);
                ala = 1;
            }
        }
        if (ruchu == 0x10 && fifi == 5 && etap == 6) {
            if ((double)gl.cx < pozx1 + 1.0 && pozx1 - 1.0 < (double)gl.cx &&
                (double)gl.cy < pozy1 + 1.0 && pozy1 - 1.0 < (double)gl.cy) {
                ala = 1;
                zycie += 100;
            }
        }
        endra = 0;
        if ((double)gl.cx < pozx1 + 1.0 && pozx1 - 1.0 < (double)gl.cx &&
            (double)gl.cy < pozy1 + 1.0 && pozy1 - 1.0 < (double)gl.cy && etap == 6)
            endra = 1;
        if (pozx1 + 6.0 < (double)gl.cx || (double)gl.cx < pozx1 - 6.0 ||
            pozy1 + 6.0 < (double)gl.cy || (double)gl.cy < pozy1 - 6.0) {
            if (licze == 1 && etap == 6) {
                stop_sample(termi);
                licze = 0;
            }
        }
        if ((double)gl.cx < pozx1 + 6.0 && pozx1 - 6.0 < (double)gl.cx &&
            (double)gl.cy < pozy1 + 6.0 && pozy1 - 6.0 < (double)gl.cy && etap == 6 && licze == 0) {
            termi = load_sample("dane/wav/hod.wav");
            play_sample(termi, 0xff, pan, pitch, -1);
            licze = 1;
        }

        /* hitting the Papamobile */
        if ((double)gl.cx < pozx + 0.7 && pozx - 0.7 < (double)gl.cx &&
            (double)gl.cy < pozy + 0.7 && pozy - 0.7 < (double)gl.cy) {
            if (etap == 2 && infor == 3 && sam == 2 && bum == 0) {
                bum = 1;
                the_sample = load_sample("dane/wav/zbitka1.wav");
                play_sample(the_sample, 0xff, pan, 1000, 0);
                load_pcx("dane/crash.pcx", p_lim, 0x80);
                infor = 4;
            }
            if (etap == 2 && infor == 1) {
                zycie = 0x51;
                the_sample = load_sample("dane/wav/zbitka1.wav");
                play_sample(the_sample, 0xff, pan, 1000, 0);
                the_sample = load_sample("dane/wav/aaa.wav");
                play_sample(the_sample, 0xff, pan, 1000, 0);
            }
        }

        /* --- the two cops chase you once pol > 30 --------------------------- */
        if (pol > 0x1e) {
            object[fore1].y = (int)(copy1 * 128.0 + 64.0);
            object[fore1].x = (int)(128.0 * copx1 + 64.0);
            if (copsh == 0x18 && (double)gl.cx < copx1 + 3.0 && copx1 - 3.0 < (double)gl.cx &&
                (double)gl.cy < copy1 + 3.0 && copy1 - 3.0 < (double)gl.cy) {
                the_sample = load_sample("dane/wav/strzal.wav");
                play_sample(the_sample, 0xff, pan, 1000, 0);
            }
            if ((double)gl.cx < copx1 + 3.0 && copx1 - 3.0 < (double)gl.cx &&
                (double)gl.cy < copy1 + 3.0 && copy1 - 3.0 < (double)gl.cy && copsh == 0x18) {
                copsh = 0x19;
                if (sam == 0) {
                    zycie += 5;
                    the_sample = load_sample("dane/wav/aaa4.wav");
                    play_sample(the_sample, 0xff, pan, 1000, 0);
                }
                ala = 1;
            }
            if (copsh < 0x14 && wale == 0) {
                if ((double)gl.cx < copx1 - 1.0 && empty_cell((int)copx1 - 1, (int)copy1))
                    copx1 = copx1 - 0.12;
                if (copx1 + 1.0 < (double)gl.cx && empty_cell((int)copx1 + 1, (int)copy1))
                    copx1 = 0.12 + copx1;
                if ((double)gl.cy < copy1 - 1.0 && empty_cell((int)copx1, (int)copy1 - 1))
                    copy1 = copy1 - 0.12;
                if (copy1 + 1.0 < (double)gl.cy && empty_cell((int)copx1, (int)copy1 + 1))
                    copy1 = 0.12 + copy1;
            }
            if (pol > 0x1e) {
                object[fore].y = (int)(copy * 128.0 + 64.0);
                object[fore].x = (int)(128.0 * copx + 64.0);
                if (cops == 0x18 && (double)gl.cx < copx + 4.0 && copx - 4.0 < (double)gl.cx &&
                    (double)gl.cy < copy + 4.0 && copy - 4.0 < (double)gl.cy) {
                    the_sample = load_sample("dane/wav/strzal.wav");
                    play_sample(the_sample, 0xff, pan, 1000, 0);
                }
                if ((double)gl.cx < copx + 4.0 && copx - 4.0 < (double)gl.cx &&
                    (double)gl.cy < copy + 4.0 && copy - 4.0 < (double)gl.cy && oneh == 0 && polz < 10) {
                    oneh = 1;
                    the_sample = load_sample("dane/wav/policja.wav");
                    play_sample(the_sample, 0xff, pan, 1000, 0);
                }
                if ((double)gl.cx < copx + 3.0 && copx - 3.0 < (double)gl.cx &&
                    (double)gl.cy < copy + 3.0 && copy - 3.0 < (double)gl.cy && cops == 0x18) {
                    cops = 0x19;
                    if (sam == 0) {
                        zycie += 5;
                        the_sample = load_sample("dane/wav/aaa4.wav");
                        play_sample(the_sample, 0xff, pan, 1000, 0);
                    }
                    ala = 1;
                }
                if (cops < 0x14 && wale == 0) {
                    if ((double)gl.cx < copx - 1.0 && empty_cell((int)copx - 1, (int)copy))
                        copx = copx - 0.1;
                    if (copx + 1.0 < (double)gl.cx && empty_cell((int)copx + 1, (int)copy))
                        copx = 0.1 + copx;
                    if ((double)gl.cy < copy - 1.0 && empty_cell((int)copx, (int)copy - 1))
                        copy = copy - 0.1;
                    if (copy + 1.0 < (double)gl.cy && empty_cell((int)copx, (int)copy + 1))
                        copy = 0.1 + copy;
                }
            }
        }

        /* --- what is next to the player ------------------------------------ */
        nie = nie1 = nie2 = nie3 = 0;
        int *e = wcell(gl.cx + 1, gl.cy), *w = wcell(gl.cx - 1, gl.cy), *s = wcell(gl.cx, gl.cy + 1), *n = wcell(gl.cx, gl.cy - 1);
        if (ani == 0) {
            /* -0x17: a bin with something in it (shot open earlier) */
            if (*e == -0x17) { *e = -0x16; lava = 1; }
            if (*w == -0x17) { *w = -0x16; lava = 1; }
            if (*s == -0x17) { *s = -0x16; lava = 1; }
            if (*n == -0x17) { *n = -0x16; lava = 1; }
        }
        if (*e == -0x16) nie = 1;
        if (*w == -0x16) nie1 = 1;
        if (*s == -0x16) nie2 = 1;
        if (*n == -0x16) nie3 = 1;
        if (etap != 5 || stora == 1) {
            if (*e == -10 || *w == -10 || *s == -10 || *n == -10)
                tak = 1;
        }
        if (*e == -0xb || *w == -0xb || *s == -0xb || *n == -0xb)
            tak = 2;
        if (prof == 0) {
            if (*e == -0xc) nie = 1;
            if (*w == -0xc) nie1 = 1;
            if (*s == -0xc) nie2 = 1;
            if (*n == -0xc) nie3 = 1;
        }
        if (sam == 3 && etap == 7) {
            if (*e < 0) nie = 1;
            if (*w < 0) nie1 = 1;
            if (*s < 0) nie2 = 1;
            if (*n < 0) nie3 = 1;
        }

        /* --- wall collision ------------------------------------------------- */
        if (dx <= 0.0) {
            if (nie1 == 0 && *w != 0 && fx < 0x40)
                x = x + 0x40 - fx;
        } else if (nie == 0 && *e != 0 && fx > 0x40) {
            x = x + 0x40 - fx;
        }
        if (dy <= 0.0) {
            if (nie3 == 0 && *n != 0 && fy < 0x40)
                y = y + 0x40 - fy;
        } else if (nie2 == 0 && *s != 0 && fy > 0x40) {
            y = y + 0x40 - fy;
        }

        /* port: a key press acts in one frame only. keyb is "the last
         * scancode", so in the original a press kept counting until the next
         * key event - e.g. the Space that picking up an item fakes above
         * (keyb = 0x39) stayed active and entered/left vehicles or started
         * story screens later on. With arrow keys the next press overwrote
         * it; with WASD or the mouse nothing does. Releases (bit 7) are kept,
         * the F11 latch waits for one; Esc, F5 and F6 are handled at the top
         * of the next frame. */
        if (keyb == key_this_frame && keyb > 1 && keyb < 0x80 && keyb != 0x3f && keyb != 0x40)
            keyb = 0;
    }
}

/* ====================================================================== */
/* title menu, new game, save / load                                       */
/* ====================================================================== */

/* menu.pcx: "1 - Nowa gra / 2 - Kontynuuj". Kontynuuj loads the saved game
 * (F5); without one it is dimmed. Returns 1 new game, 2 load, 0 quit. */
static int title_menu(void)
{
    int can_load = save_exists();
    show_pcx_screen("dane/menu.pcx", the_pallete);
    if (!can_load) {
        unsigned char dim[256];
        for (int i = 0; i < 256; i++) {
            int best = 0, bd = 1 << 30;
            for (int j = 0; j < 256; j++) {
                int dr = the_pallete[j][0] - the_pallete[i][0] / 3;
                int dg = the_pallete[j][1] - the_pallete[i][1] / 3;
                int db = the_pallete[j][2] - the_pallete[i][2] / 3;
                int d = dr * dr + dg * dg + db * db;
                if (d < bd) { bd = d; best = j; }
            }
            dim[i] = (unsigned char)best;
        }
        unsigned char *v = vga_vram();
        for (int yy = 88; yy < 120; yy++)
            for (int xx = 0; xx < 112; xx++)
                v[yy * 320 + xx] = dim[v[yy * 320 + xx]];
    }
    set_pallete(the_pallete);
    keyb = 0;
    for (;;) {
        sys_idle();
        int k = keyb, choice = -1;
        if (k == 1) choice = 0;
        if (k == 2 || k == 0x39 || k == 0x1c) choice = 1;   /* 1, Space/A, Enter */
        if ((k == 3 || k == 0x40) && can_load) choice = 2;   /* 2, F6/RB */
        if (choice < 0)
            continue;
        while (keyb == k)
            sys_idle();
        keyb = 0;
        return choice;
    }
}

int game_main(void)
{
    int r;

    if (razk == 0) {
        razk = 1;
        intro();
    }
    allocate_mem();
    build_tables();
    snapshot_new_game();
    setjmp(menu_jmp);
    for (;;) {
        stop_all_samples();
        int choice = opt.mission >= 2 && opt.mission <= 7 ? 1 : title_menu();
        if (choice == 0)
            return 0;
        if (choice == 1) {
            reset_new_game();
            start_pok = opt.mission >= 2 && opt.mission <= 7 ? opt.mission - 1 : 0;
            opt.mission = 0;
            r = game_stage();
        } else {
            if (!load_game())
                continue;
            r = game_loop();
        }
        while (r == STAGE_NEXT)
            r = game_stage();
        keyb = 0;   /* Esc: back to the title menu */
    }
}
