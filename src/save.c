/*
 * Quick save / load (port addition, F5 / F6) and the "Nowa gra" reset.
 *
 * The original had no saves beyond empty marker files. A saved game here is
 * the complete state of the original's globals, plus what lived on main()'s
 * stack. Image buffers are not stored pixel by pixel: every buffer remembers
 * which PCX files were last loaded into it (see load_pcx), and loading a
 * game replays those loads. Pointers into the buffers are stored as
 * (buffer index, offset).
 */
#include "hp.h"

#include <stdlib.h>
#include <string.h>

#define SAVE_NAME    "dane/zapis.sav"   /* goes to the user save directory */
#define SAVE_MAGIC   "HPSAVE\x1a"
#define SAVE_VERSION 1

/* ---- tables of everything that is saved ------------------------------------ */

#define V(v) { (void *)&(v), sizeof(v) }
static const struct { void *p; size_t n; } plain[] = {
    V(world), V(world1), V(start_x), V(start_y), V(x), V(y), V(view_angle), V(num_monsters),
    V(num_objects), V(close_sprites), V(explosion_state),
    { (void *)zas, 320 * sizeof(int) },   /* the original's 320 columns; keeps the save format */
    V(Palette), V(map_mode),
    V(pan), V(pitch), V(the_pallete), V(keyb), V(keystate), V(sec), V(iki), V(pozy1), V(pozx1),
    V(copx), V(copy), V(pozy), V(pozx), V(copx1), V(copy1), V(speed1), V(spede), V(klatki),
    V(pala), V(iki7), V(piko1), V(frames), V(liop), V(first), V(second), V(ost2), V(onnie),
    V(iki8), V(fazk), V(buiu), V(buiu1), V(buiu2), V(hah), V(demol), V(stora), V(endra),
    V(rara), V(fifi), V(piro), V(firee1), V(gunes), V(detree), V(firee), V(piko), V(bobo),
    V(boba), V(klatka), V(licze), V(ziemia), V(fazyz), V(ikoa), V(min1), V(ruchu), V(obuz),
    V(min2), V(fifo), V(iki4), V(min3), V(fazok), V(kury), V(fiz), V(iki2), V(iki3), V(iki1),
    V(comam), V(foze), V(foze1), V(min4), V(fazer1), V(fazer), V(faza11), V(zada), V(speed2),
    V(mina), V(razk), V(sose), V(bum), V(hiha), V(guns), V(raz), V(xxx), V(star), V(rodz),
    V(xzx), V(radz), V(lud), V(etap), V(ala), V(psych), V(glin), V(glin1), V(forf), V(forf1),
    V(taim), V(cops1), V(copsh1), V(rad), V(pok), V(ruchy), V(akct), V(wybu), V(taka), V(kira),
    V(copsh), V(polz), V(infor), V(polz1), V(limu), V(oneh), V(czas), V(cops), V(sep), V(wyf),
    V(wyc), V(fan), V(wfan), V(odsam), V(xxy), V(yyx), V(para), V(last), V(last1), V(wlast),
    V(wlast1), V(ludx), V(niet), V(ludy), V(endof), V(ludzi), V(ludzi1), V(krw), V(texty),
    V(ani), V(ran), V(tak), V(sa), V(pol), V(pad), V(leci), V(kraw), V(faza), V(lava), V(ijg),
    V(ng), V(fore), V(fore1), V(pozycja1), V(pozycja2), V(wod), V(ok), V(bron), V(jest),
    V(wala), V(sam), V(pro), V(prof), V(nie), V(law), V(rach), V(ohno), V(kir), V(ruch),
    V(nie1), V(zycie), V(nie2), V(nie3), V(ciecz), V(prah), V(blood), V(tarn), V(wale), V(obr),
    V(blo), V(blo1), V(odpr), V(smier),
    V(ludzi), V(ludzi1), V(pozycja1), V(pozycja2), V(wod), V(gl),
};
#undef V

static unsigned char **const ptrs[] = {
    &wall_textures[0], &wall_textures[1], &wall_textures[2], &wall_textures[3],
    &wall_textures[4], &wall_textures[5], &wall_textures[6], &wall_textures[7],
    &wall_textures[8], &wall_textures[9], &wall_textures[10], &wall_textures[11],
    &wall_textures[12], &wall_textures[13], &wall_textures[14], &wall_textures[15],
    &wall_textures[16], &p_miasto, &p_reka, &p_cel, &p_wycie, &p_miasto1, &p_floor, &p_ceiling,
    &p_kosz, &p_tree, &p_car, &p_pole1, &p_pole2, &p_pole3, &p_pole4, &p_cop, &p_lim, &p_lim1,
    &p_lim2, &p_ter, &p_ter1, &p_ter2, &p_ter4, &p_ter5, &p_vase1, &p_cop1, &p_cop2, &p_copdet,
    &p_pole5, &p_tree2, &p_polec, &p_car2, &p_car1, &p_men, &p_goni, &p_maska, &p_maska1,
    &p_maska2, &p_krew1, &p_krew2, &p_krew3, &p_blod, &p_reka1, &p_bom, &licz, &p_park,
    &p_park1, &p_park2, &p_reka2, &p_tree3, &p_firek, &p_firek1, &flaki, &flaki1, &flaki2,
    &flaki3, &p_polis, &p_polis1, &p_polis2, &p_polis3, &nic, &p_dach, &p_live, &p_live1,
    &p_kosz1, &p_vase, &p_pole, &p_fire_ball, &p_dym, &p_exp[0], &p_exp[1], &p_exp[2],
    &p_krew[0], &p_krew[1], &p_krew[2], &m_back1, &m_back2, &m_front1, &m_front2, &m_side1,
    &m_side2, &m_dead, &m_dead1, &n_back1, &n_back2, &n_front1, &n_front2, &n_side1, &n_side2,
    &n_dead,
};

#define NPLAIN (sizeof plain / sizeof plain[0])
#define NPTRS  (sizeof ptrs / sizeof ptrs[0])

/* ---- byte buffer ---------------------------------------------------------- */

typedef struct {
    unsigned char *p;
    size_t n, cap, pos;
    int bad;
} Buf;

static void put(Buf *b, const void *src, size_t n)
{
    if (b->n + n > b->cap) {
        size_t cap = b->cap ? b->cap * 2 : 65536;
        while (cap < b->n + n)
            cap *= 2;
        unsigned char *p = realloc(b->p, cap);
        if (!p) { b->bad = 1; return; }
        b->p = p;
        b->cap = cap;
    }
    memcpy(b->p + b->n, src, n);
    b->n += n;
}

static void put32(Buf *b, int32_t v) { put(b, &v, 4); }

/* Reads n bytes into dst (dst may be NULL to skip). */
static void get(Buf *b, void *dst, size_t n)
{
    if (b->bad || b->pos + n > b->n) {
        b->bad = 1;
        if (dst) memset(dst, 0, n);
        return;
    }
    if (dst)
        memcpy(dst, b->p + b->pos, n);
    b->pos += n;
}

static int32_t get32(Buf *b) { int32_t v; get(b, &v, 4); return v; }

static void put_ptr(Buf *b, const unsigned char *p)
{
    int i = p ? img_block_index(p) : -1;
    put32(b, i);
    put32(b, i < 0 ? 0 : (int32_t)(p - img_blocks[i].mem));
}

static unsigned char *get_ptr(Buf *b)
{
    int32_t i = get32(b), off = get32(b);
    if (i < 0 || i >= num_img_blocks || off < 0 || off >= IMG_BUF_SIZE)
        return NULL;
    return img_blocks[i].mem + off;
}

static void put_str(Buf *b, const char *s)
{
    int32_t n = s ? (int32_t)strlen(s) : -1;
    put32(b, n);
    if (n > 0)
        put(b, s, (size_t)n);
}

static void get_str(Buf *b, char *dst, size_t cap)
{
    int32_t n = get32(b);
    dst[0] = 0;
    if (n < 0)
        return;
    if ((size_t)n >= cap) { b->bad = 1; return; }
    get(b, dst, (size_t)n);
    dst[n] = 0;
}

static void put_sprite(Buf *b, const Tsprite *s)
{
    int32_t v[6] = { s->x, s->y, s->size, s->dist, s->solid, s->angle };
    put(b, v, sizeof v);
    put_ptr(b, s->image);
}

static void get_sprite(Buf *b, Tsprite *s)
{
    int32_t v[6];
    get(b, v, sizeof v);
    s->x = v[0]; s->y = v[1]; s->size = v[2]; s->dist = v[3]; s->solid = v[4]; s->angle = v[5];
    s->image = get_ptr(b);
}

static void put_monster(Buf *b, const Tmonster *m)
{
    int32_t v[7] = { m->x, m->y, m->step, m->angle, m->dist, m->f18, m->state };
    put(b, v, sizeof v);
    put_ptr(b, m->image);
}

static void get_monster(Buf *b, Tmonster *m)
{
    int32_t v[7];
    get(b, v, sizeof v);
    m->x = v[0]; m->y = v[1]; m->step = v[2]; m->angle = v[3]; m->dist = v[4]; m->f18 = v[5];
    m->state = (unsigned char)v[6];
    m->image = get_ptr(b);
}

/* ---- save ------------------------------------------------------------------ */

static SAMPLE **const samples[] = { &muzyka, &termi, &the_sample, &gun_fire, &moto };
#define NSAMPLES (sizeof samples / sizeof samples[0])

int save_exists(void)
{
    FILE *f = dos_fopen(SAVE_NAME, "rb");
    if (!f)
        return 0;
    fclose(f);
    return 1;
}

int save_game(void)
{
    Buf b = { 0 };
    size_t rng_n;
    void *rng = dos_random_state(&rng_n);

    put(&b, SAVE_MAGIC, 8);
    put32(&b, SAVE_VERSION);
    put32(&b, (int32_t)NPLAIN);
    for (size_t i = 0; i < NPLAIN; i++) {
        put32(&b, (int32_t)plain[i].n);
        put(&b, plain[i].p, plain[i].n);
    }
    put32(&b, (int32_t)rng_n);
    put(&b, rng, rng_n);
    put32(&b, (int32_t)NPTRS);
    for (size_t i = 0; i < NPTRS; i++)
        put_ptr(&b, *ptrs[i]);
    for (int i = 0; i < num_objects; i++)
        put_sprite(&b, &object[i]);
    for (int i = 0; i < num_monsters; i++)
        put_monster(&b, &monster[i]);
    put_sprite(&b, &fire_ball);
    put32(&b, num_img_blocks);
    for (int i = 0; i < num_img_blocks; i++) {
        put32(&b, img_blocks[i].nloads);
        for (int k = 0; k < img_blocks[i].nloads; k++) {
            put_str(&b, img_blocks[i].loads[k].name);
            put32(&b, img_blocks[i].loads[k].pitch);
        }
    }
    for (size_t i = 0; i < NSAMPLES; i++)
        put_str(&b, sample_name(*samples[i]));

    int ok = !b.bad;
    if (ok) {
        FILE *f = dos_fopen(SAVE_NAME, "wb");
        ok = f && fwrite(b.p, 1, b.n, f) == b.n;
        if (f && fclose(f) != 0)
            ok = 0;
    }
    free(b.p);
    return ok;
}

/* ---- load ------------------------------------------------------------------ */

/* Parses the file; with apply == 0 it only validates. */
static int parse(Buf *b, int apply)
{
    char magic[8];
    size_t rng_n;
    void *rng = dos_random_state(&rng_n);

    b->pos = 0;
    get(b, magic, 8);
    if (memcmp(magic, SAVE_MAGIC, 8) || get32(b) != SAVE_VERSION || get32(b) != (int32_t)NPLAIN)
        return 0;
    for (size_t i = 0; i < NPLAIN && !b->bad; i++) {
        if (get32(b) != (int32_t)plain[i].n)
            return 0;
        get(b, apply ? plain[i].p : NULL, plain[i].n);
    }
    if (get32(b) != (int32_t)rng_n)
        return 0;
    get(b, apply ? rng : NULL, rng_n);
    if (get32(b) != (int32_t)NPTRS)
        return 0;
    for (size_t i = 0; i < NPTRS; i++) {
        unsigned char *p = get_ptr(b);
        if (apply)
            *ptrs[i] = p;
    }
    if (b->bad)
        return 0;

    /* num_objects / num_monsters were just read (or are in the file) */
    int nobj = num_objects, nmon = num_monsters;
    if (!apply) {
        /* re-read the counts from the plain block without applying */
        size_t pos = b->pos;
        b->pos = 8 + 4 + 4;
        for (size_t i = 0; i < NPLAIN; i++) {
            get32(b);
            if (plain[i].p == (void *)&num_objects) get(b, &nobj, sizeof nobj);
            else if (plain[i].p == (void *)&num_monsters) get(b, &nmon, sizeof nmon);
            else get(b, NULL, plain[i].n);
        }
        b->pos = pos;
    }
    if (nobj < 0 || nmon < 0 || nobj > 4096 || nmon > 4096)
        return 0;
    if (apply) {
        free(object);
        free(monster);
        object = calloc((size_t)nobj + 64, sizeof *object);
        monster = calloc((size_t)nmon + 64, sizeof *monster);
    }
    Tsprite ts;
    Tmonster tm;
    for (int i = 0; i < nobj; i++)
        get_sprite(b, apply ? &object[i] : &ts);
    for (int i = 0; i < nmon; i++)
        get_monster(b, apply ? &monster[i] : &tm);
    get_sprite(b, apply ? &fire_ball : &ts);

    int nblocks = get32(b);
    if (nblocks != num_img_blocks)
        return 0;
    PALLETE pal;
    if (apply) {
        memcpy(pal, Palette, sizeof pal);
        load_gfx_data();   /* shade/fog table and the stage's textures */
    }
    for (int i = 0; i < nblocks && !b->bad; i++) {
        int n = get32(b);
        if (n < 0 || n > IMG_HISTORY)
            return 0;
        if (apply) {
            memset(img_blocks[i].mem, 0, IMG_BUF_SIZE);
            img_blocks[i].nloads = 0;   /* the replay below records the list again */
        }
        for (int k = 0; k < n; k++) {
            char name[40];
            get_str(b, name, sizeof name);
            short pitch = (short)get32(b);
            if (apply && !b->bad)
                load_pcx(name, img_blocks[i].mem, pitch);
        }
    }
    if (apply)
        memcpy(Palette, pal, sizeof pal);   /* load_pcx overwrote it */

    for (size_t i = 0; i < NSAMPLES; i++) {
        char name[64];
        get_str(b, name, sizeof name);
        if (apply)
            *samples[i] = name[0] ? load_sample(name) : NULL;
    }
    return !b->bad;
}

int load_game(void)
{
    FILE *f = dos_fopen(SAVE_NAME, "rb");
    if (!f)
        return 0;
    Buf b = { 0 };
    unsigned char chunk[65536];
    size_t n;
    while ((n = fread(chunk, 1, sizeof chunk, f)) > 0)
        put(&b, chunk, n);
    fclose(f);

    int ok = !b.bad && parse(&b, 0);
    if (ok) {
        stop_all_samples();
        parse(&b, 1);
        keyb = 0;
        keystate = kb_keystate | virt_keystate;
        /* The screen palette in a mission is always pal.dat + brightness
         * (every set_pal in the game re-reads pal.dat first). The saved
         * Palette variable is usually the raw 8-bit palette of whatever PCX
         * was loaded last, so it must not go to the DAC. */
        PALLETE dac;
        FILE *pf = dos_fopen("dane/pal.dat", "rb");
        if (!pf || fread(dac, sizeof dac, 1, pf) != 1)
            memcpy(dac, Palette, sizeof dac);
        if (pf)
            fclose(pf);
        setmode(0x13);
        set_pal(dac, gl.jasnosc);
        play_sample(muzyka, MUSIC_VOL, 0x80, 1000, -1);
        if (licze == 1 && etap == 6)
            play_sample(termi, 0xff, pan, pitch, -1);
    }
    free(b.p);
    return ok;
}

/* ---- new game ----------------------------------------------------------------- */

/* Snapshot of all plain globals and image pointers right after allocation,
 * i.e. what a freshly started START.EXE had. */
static Buf fresh;

void snapshot_new_game(void)
{
    size_t rng_n;
    void *rng = dos_random_state(&rng_n);
    fresh.n = 0;
    for (size_t i = 0; i < NPLAIN; i++)
        put(&fresh, plain[i].p, plain[i].n);
    put(&fresh, rng, rng_n);
    for (size_t i = 0; i < NPTRS; i++)
        put(&fresh, ptrs[i], sizeof *ptrs[i]);
}

void reset_new_game(void)
{
    size_t rng_n;
    void *rng = dos_random_state(&rng_n);
    fresh.pos = 0;
    for (size_t i = 0; i < NPLAIN; i++)
        get(&fresh, plain[i].p, plain[i].n);
    get(&fresh, rng, rng_n);
    for (size_t i = 0; i < NPTRS; i++)
        get(&fresh, ptrs[i], sizeof *ptrs[i]);
    fire_ball = (Tsprite){ 0 };
    muzyka = termi = the_sample = gun_fire = moto = NULL;
    keyb = 0;
    keystate = kb_keystate | virt_keystate;
}
