/*
 * Loaders and helpers from START.EXE: setmode, load_pcx, set_pal,
 * build_tables, keyboard_handler, loadmap, loadmap2, allocate_mem,
 * load_gfx_data. Addresses refer to the original binary (see re/).
 */
#include "hp.h"

#include <SDL3/SDL_stdinc.h>

#include <math.h>
#include <stdlib.h>
#include <string.h>

/* setmode__Fs @ 0x14600: INT 10h, AH=0 */
void setmode(short mode)
{
    vga_setmode(mode);
}

/* load_pcx__FPcPUcs @ 0x14640
 * Decodes an 8-bit RLE PCX into dst with the given row pitch, and (as a side
 * effect the game relies on being harmless) overwrites Palette with the
 * file's 8-bit palette. Like the original it ignores bytes_per_line. */

/* port: every image buffer from allocate_mem() is registered here, along
 * with the last few PCX files loaded into it, so a saved game can rebuild
 * the buffers by replaying those loads instead of storing ~15 MB of pixels. */
ImgBlock img_blocks[MAX_IMG_BLOCKS];
int num_img_blocks;

int img_block_index(const unsigned char *p)
{
    for (int i = 0; i < num_img_blocks; i++)
        if (p >= img_blocks[i].mem && p < img_blocks[i].mem + IMG_BUF_SIZE)
            return i;
    return -1;
}

static void note_load(const char *name, unsigned char *dst, short pitch)
{
    int b = img_block_index(dst);
    if (b < 0 || dst != img_blocks[b].mem)
        return;
    ImgBlock *k = &img_blocks[b];
    int n = 0;
    for (int i = 0; i < k->nloads; i++)   /* drop an older copy of the same load */
        if (strcmp(k->loads[i].name, name) || k->loads[i].pitch != pitch)
            k->loads[n++] = k->loads[i];
    if (n == IMG_HISTORY) {
        memmove(k->loads, k->loads + 1, sizeof k->loads[0] * (IMG_HISTORY - 1));
        n--;
    }
    SDL_strlcpy(k->loads[n].name, name, sizeof k->loads[n].name);
    k->loads[n].pitch = pitch;
    k->nloads = n + 1;
}

void load_pcx(const char *name, unsigned char *dst, short pitch)
{
    note_load(name, dst, pitch);
    FILE *f = dos_fopen(name, "rb");
    unsigned char hdr[128], c;
    if (!f) {
        setmode(3);
        con_printf("Couldn't open %s ", name);
        sys_quit(1);
    }
    if (fread(hdr, 128, 1, f) != 1 || hdr[1] != 5) {
        fclose(f);
        setmode(3);
        con_printf("Error in %s", name);
        sys_quit(1);
    }
    short xmin = (short)(hdr[4] | hdr[5] << 8), ymin = (short)(hdr[6] | hdr[7] << 8);
    short xmax = (short)(hdr[8] | hdr[9] << 8), ymax = (short)(hdr[10] | hdr[11] << 8);

    fseek(f, -0x301, SEEK_END);
    if (fread(&c, 1, 1, f) != 1 || fread(Palette, 0x300, 1, f) != 1) { /* keep going like DOS */ }
    fseek(f, 0x80, SEEK_SET);

    xmax++;
    ymax++;
    short px = xmin, py = ymin;
    while (py < ymax) {
        int ch = fgetc(f);
        if (ch == EOF)
            break;
        c = (unsigned char)ch;
        unsigned char n = 1;
        if ((c & 0xc0) == 0xc0) {
            n = c & 0x3f;
            ch = fgetc(f);
            c = (unsigned char)(ch == EOF ? 0 : ch);
        }
        for (short k = 1; k <= (short)n; k++) {
            long off = (long)px + (long)py * pitch;
            if (off >= 0 && off < IMG_BUF_SIZE)   /* port: bounds check */
                dst[off] = c;
            px++;
            if (px >= xmax) {
                py++;
                px = xmin;
            }
        }
    }
    fclose(f);
}

/* set_pal__FPA3_Uci @ 0x149a0: program the DAC with a brightness offset,
 * then force colours 0 and 255 to black. */
void set_pal(unsigned char pal[][3], int add)
{
    for (int i = 0; i < 256; i++) {
        for (int j = 0; j < 3; j++) {
            int v = pal[i][j] + add;
            vga_dac[i][j] = (unsigned char)(v > 63 ? 63 : v);
        }
    }
    memset(vga_dac[0], 0, 3);
    memset(vga_dac[255], 0, 3);
}

/* build_tables__Fv @ 0x14a8c */
void build_tables(void)
{
    const double step = 0.00327249234791667;   /* 2*pi / 1920 */
    const double eps = 0.0003272;

    for (int i = 0; i < ANGLE_360; i++) {
        double a = eps + step * (double)i;
        tan_table[i] = tan(a);
        inv_tan_table[i] = 1.0 / tan_table[i];
        if ((unsigned)i < 0x3c0)
            y_step[i] = fabs(tan_table[i] * 128.0);
        else
            y_step[i] = -fabs(tan_table[i] * 128.0);
        if ((unsigned)(i - 0x1e0) < 0x3c0)
            x_step[i] = -fabs(inv_tan_table[i] * 128.0);
        else
            x_step[i] = fabs(inv_tan_table[i] * 128.0);
        inv_cos_table[i] = 1.0 / cos(a);
        inv_sin_table[i] = 1.0 / sin(a);
        cost[i] = (int)(cos(a) * 128.0 * 1024.0);
        sint[i] = (int)(1024.0 * sin(a) * 128.0);
        for (int j = 1; j < 100; j++)
            magict[i * 100 + j] = (int)((131072.0 / cos(a)) / (double)j);
    }
    /* cos_table/sin_table are indexed around the view centre: -160..159 in
     * the original, -COS_CENTER..COS_CENTER-1 for the port's wider view */
    for (int i = -COS_CENTER; i < COS_CENTER; i++) {
        double a = eps + step * (double)i;
        cos_table[COS_CENTER + i] = (1.0 / cos(a)) * 12000.0;
        sin_table[COS_CENTER + i] = (1.0 / sin(a)) * 12000.0;
    }
}

/* keyboard_handler__Fv @ 0x14d38: the INT 9 handler. keyb holds the last
 * raw scancode; keystate tracks the arrows and Ctrl. The port keeps the
 * keyboard's bits in kb_keystate and ORs in virt_keystate (WASD, mouse,
 * gamepad; set by the game loop), so both control schemes work together. */
int kb_keystate, virt_keystate;

void keyboard_handler(uint8_t scancode)
{
    keyb = scancode;
    switch (scancode) {
    case 0x50: kb_keystate |= KS_DOWN; break;
    case 0x48: kb_keystate |= KS_UP; break;
    case 0x4b: kb_keystate |= KS_LEFT; break;
    case 0x4d: kb_keystate |= KS_RIGHT; break;
    case 0x1d: kb_keystate |= KS_CTRL; break;
    case 0xd0: kb_keystate &= ~KS_DOWN; break;
    case 0xc8: kb_keystate &= ~KS_UP; break;
    case 0xcb: kb_keystate &= ~KS_LEFT; break;
    case 0xcd: kb_keystate &= ~KS_RIGHT; break;
    case 0x9d: kb_keystate &= ~KS_CTRL; break;
    default: break;
    }
    keystate = kb_keystate | virt_keystate;
}

/* fscanf("%i") replacement that tolerates a missing file tail like DOS did */
static int read_int(FILE *f, int *v)
{
    return fscanf(f, "%i", v) == 1;
}

/* loadmap2__FPc @ 0x105ec: floor layer. -1 becomes 8, other negatives 0. */
void loadmap2(const char *name)
{
    FILE *f = dos_fopen(name, "rt");
    int w = 0, h = 0;
    if (!f) {
        con_printf("\nERROR: Cannot open %s\n", name);
        sys_quit(1);
    }
    read_int(f, &w);
    read_int(f, &h);
    read_int(f, &num_monsters);
    read_int(f, &num_objects);
    for (int i = 1; i <= w; i++) {
        for (int j = 1; j <= h; j++) {
            int *cell = &world1[j][i];
            read_int(f, cell);
            if (*cell == -1)
                *cell = 8;
            else if (*cell < 0)
                *cell = 0;
        }
    }
    fclose(f);
}

static void put_object(int idx, int col, int row, unsigned char *img, int size, int solid)
{
    object[idx].x = col << 7 | 0x40;
    object[idx].y = row * 128 + 0x40;
    object[idx].image = img;
    object[idx].size = size;
    object[idx].solid = solid;
}

/* loadmap__FPc @ 0xfc5c: wall/object layer, header "w h monsters objects".
 * Negative cells spawn the player, monsters and sprites. */
void loadmap(const char *name)
{
    FILE *f;
    int w = 0, h = 0;

    glin = 0;
    glin1 = 6;
    f = dos_fopen(name, "rt");
    if (!f) {
        con_printf("\nERROR: Cannot open %s\n", name);
        sys_quit(1);
    }
    read_int(f, &w);
    read_int(f, &h);
    read_int(f, &num_monsters);
    read_int(f, &num_objects);
    /* port: the counts in the header bound the arrays; allocate with headroom */
    monster = calloc((size_t)num_monsters + 64, sizeof *monster);
    object = calloc((size_t)num_objects + 64, sizeof *object);

    int nmon = 0, nobj = 0;
    for (int row = 1; row <= w; row++) {
        for (int col = 1; col <= h; col++) {
            int *cell = &world[col][row];
            read_int(f, cell);
            int v = *cell;

            if (v == -1) {
                start_x = col;
                start_y = row;
                *cell = 0;
            } else if (v == -5) {
                *cell = 0;
                monster[nmon].x = col << 7 | 0x40;
                monster[nmon].y = row * 128 + 0x40;
                monster[nmon].step = 1;
                monster[nmon].angle = 0;
                monster[nmon].state = 1;
                nmon++;
                {
                    /* monster skin per index: 0 = "m" set, 1 = "n" set */
                    static const int skins[11] = { 0, 0, 1, 0, 1, 0, 0, 1, 1, 0, 1 };
                    for (int k = 1; k <= 10; k++)
                        ludzi[k] = skins[k];
                }
                ludzi1[0] = 0;
            } else if ((unsigned)(v + 0x17) < 4) {      /* -23..-20: mines */
                put_object(nobj, col, row, p_bom, 0x78, 1);
                if (v == -0x14) min1 = nobj;
                if (v == -0x15) min2 = nobj;
                if (v == -0x16) min3 = nobj;
                if (v == -0x17) min4 = nobj;
                nobj++;
            } else if (v == -6) {
                put_object(nobj++, col, row, p_vase, 0x32, 1);
            } else if (v == -0x1d) {
                put_object(nobj++, col, row, p_park, 0x55, 0);
            } else if (v == -0xd) {
                *cell = 0;
                put_object(nobj, col, row, nic, 0x44, 0);
                fore = nobj;
                cops = 0;
                copx = (double)col;
                copy = (double)row;
                nobj++;
            } else if (v == -0x10) {
                glin++;
                *cell = 0;
                pozycja1[glin] = col;
                pozycja2[glin] = row;
                copx1 = (double)col;
                copy1 = (double)row;
            } else if (v == -0xf) {
                *cell = 0;
                put_object(nobj, col, row, nic, 0x45, 0);
                fore1 = nobj;
                cops1 = 0;
                nobj++;
            } else if (v == -0x13) {
                *cell = 0;
                put_object(nobj, col, row, nic, 0x7d, 0);
                limu = nobj;
                pozx = (double)col;
                pozy = (double)row;
                nobj++;
            } else if (v == -0xe) {
                *cell = 0;
                put_object(nobj, col, row, p_copdet, 0x4a, 1);
                forf = nobj;
                nobj++;
            } else if (v == -0x12) {
                *cell = 0;
                put_object(nobj, col, row, p_copdet, 0x4a, 1);
                forf1 = nobj;
                nobj++;
            } else if (v == -0xc && (etap == 0 || etap == 2 || etap == 4 || etap == 6)) {
                if (etap == 2) {
                    put_object(nobj, col, row, p_men, 0x4d, 0);
                    pro = nobj;
                } else if (etap == 4) {
                    put_object(nobj, col, row, nic, 0x7b, 0);
                    boba = nobj;
                } else if (etap == 6) {
                    put_object(nobj, col, row, p_ter, 0x7b, 0);
                    pro = nobj;
                } else {
                    put_object(nobj, col, row, nic, 0x4d, 1);
                    pro = nobj;
                }
                nobj++;
            } else if (v == -7) {
                put_object(nobj++, col, row, p_pole, 0x7e, 0);
            } else if (v == -8) {
                put_object(nobj++, col, row, p_kosz, 0x5b, 0);
            } else if (v == -0x25) {
                put_object(nobj++, col, row, p_polis, 0x81, 0);
            } else if (v == -10) {
                put_object(nobj, col, row, p_car, 0x80, 0);
                last = col;
                last1 = row;
                fan = nobj;
                if (etap == 5) {
                    *cell = 0;
                    object[nobj].image = nic;
                    object[nobj].solid = 1;
                }
                nobj++;
            } else if (v == -0xb) {
                put_object(nobj, col, row, p_car1, 0x7f, 0);
                wlast = col;
                wlast1 = row;
                wfan = nobj;
                nobj++;
            } else if (v == -9) {
                put_object(nobj++, col, row, p_tree, 0x7f, 0);
            } else if (v < 0) {
                *cell = 0;
            }
        }
    }
    fclose(f);
}

/* allocate_mem__Fv @ 0x12cfc: one-time allocation (guarded by `sa`). Every
 * image buffer gets IMG_BUF_SIZE bytes instead of its exact size so that a
 * PCX larger than its slot cannot overrun (the game loads e.g. desto.pcx
 * into the 140x140 wiper slot). */
static unsigned char *img(void)
{
    unsigned char *p = calloc(1, IMG_BUF_SIZE);
    if (num_img_blocks < MAX_IMG_BLOCKS)
        img_blocks[num_img_blocks++].mem = p;
    return p;
}

void allocate_mem(void)
{
    if (sa == 0) {
        tan_table = calloc(ANGLE_360, sizeof(double));
        inv_tan_table = calloc(ANGLE_360, sizeof(double));
        y_step = calloc(ANGLE_360, sizeof(double));
        x_step = calloc(ANGLE_360, sizeof(double));
        cos_table = calloc(ANGLE_360, sizeof(double));
        sin_table = calloc(ANGLE_360, sizeof(double));
        inv_cos_table = calloc(ANGLE_360, sizeof(double));
        inv_sin_table = calloc(ANGLE_360, sizeof(double));
        cost = calloc(ANGLE_360, sizeof(int));
        sint = calloc(ANGLE_360, sizeof(int));
        magict = calloc(ANGLE_360 * 100, sizeof(int));
        shade = calloc(1, 0x10000);
        off_scr = calloc(MAX_SCR_W, 200);
        for (int i = 1; i < 17; i++)
            wall_textures[i] = img();
        p_floor = img();
        p_miasto = img();
        p_reka = img(); p_reka1 = img(); p_reka2 = img();
        p_cel = img();
        p_miasto1 = img();
        p_lim = img(); p_lim1 = img(); p_lim2 = img();
        licz = img();
        p_vase = img();
        p_ter = img(); p_ter1 = img(); p_ter2 = img(); p_ter4 = img(); p_ter5 = img();
        nic = img();
        p_polis = img(); p_polis1 = img(); p_polis2 = img(); p_polis3 = img();
        flaki = img(); flaki1 = img(); flaki2 = img(); flaki3 = img();
        p_firek = img(); p_firek1 = img();
        p_park = img(); p_park1 = img(); p_park2 = img();
        p_bom = img();
        p_vase1 = img();
        p_dym = img();
        p_copdet = img(); p_cop = img(); p_cop1 = img(); p_cop2 = img();
        p_wycie = img();
        p_maska = img();
        p_blod = img();
        p_maska1 = img(); p_maska2 = img();
        p_dach = img();
        p_krew1 = img(); p_krew2 = img(); p_krew3 = img();
        p_goni = img();
        p_pole = img(); p_polec = img(); p_pole1 = img(); p_pole2 = img(); p_pole3 = img();
        p_pole4 = img(); p_pole5 = img();
        p_kosz = img(); p_kosz1 = img();
        p_tree = img(); p_tree2 = img(); p_tree3 = img();
        p_car = img();
        p_live = img(); p_live1 = img();
        p_car2 = img(); p_car1 = img();
        p_fire_ball = img();
        for (int i = 0; i < 3; i++)
            p_exp[i] = img();
        for (int i = 0; i < 3; i++)
            p_krew[i] = img();
        p_men = img();
        m_back1 = img(); m_back2 = img(); m_front1 = img(); m_front2 = img();
        m_side1 = img(); m_side2 = img();
        n_back1 = img(); n_back2 = img(); n_front1 = img(); n_front2 = img();
        n_side1 = img(); n_side2 = img();
        n_dead = img();
        m_dead = img(); m_dead1 = img();
    }
    sa = 1;
}

/* load_gfx_data__Fv @ 0x1399c: per-stage texture set, palette and shade table */
void load_gfx_data(void)
{
    FILE *f;

    load_pcx("dane/ndead.pcx", n_dead, 0x80);
    load_pcx("dane/brick1.pcx", wall_textures[1], 0x80);
    load_pcx("dane/ca.pcx", wall_textures[2], 0x80);
    load_pcx("dane/met.pcx", wall_textures[3], 0x80);
    load_pcx("dane/gabor.pcx", wall_textures[5], 0x80);
    load_pcx("dane/gabor2.pcx", wall_textures[6], 0x80);
    load_pcx("dane/brick3.pcx", wall_textures[7], 0x80);
    load_pcx("dane/gnr.pcx", wall_textures[8], 0x80);
    if (etap < 6) {
        load_pcx("dane/brick4.pcx", wall_textures[9], 0x80);
        load_pcx("dane/brick5.pcx", wall_textures[10], 0x80);
        load_pcx("dane/bow.pcx", wall_textures[13], 0x80);
        load_pcx("dane/jewel.pcx", wall_textures[14], 0x80);
    }
    load_pcx("dane/brick6.pcx", wall_textures[11], 0x80);
    load_pcx("dane/green.pcx", wall_textures[12], 0x80);
    load_pcx("dane/death.pcx", wall_textures[15], 0x80);
    if (etap > 5) {
        load_pcx("dane/blok2.pcx", wall_textures[9], 0x80);
        load_pcx("dane/blok3.pcx", wall_textures[13], 0x80);
        load_pcx("dane/blok4.pcx", wall_textures[14], 0x80);
        load_pcx("dane/blok5.pcx", wall_textures[10], 0x80);
        load_pcx("dane/kblok.pcx", wall_textures[16], 0x80);
    }
    load_pcx("dane/cel.pcx", p_cel, 0x14);
    load_pcx("dane/ter.pcx", p_ter, 0x80);
    load_pcx("dane/ter1.pcx", p_ter1, 0x80);
    load_pcx("dane/ter2.pcx", p_ter2, 0x80);
    load_pcx("dane/ter4.pcx", p_ter4, 0x80);
    load_pcx("dane/ter5.pcx", p_ter5, 0x80);
    load_pcx("dane/nback1.pcx", n_back1, 0x80);
    load_pcx("dane/nback2.pcx", n_back2, 0x80);
    load_pcx("dane/nfront1.pcx", n_front1, 0x80);
    load_pcx("dane/nfront2.pcx", n_front2, 0x80);
    load_pcx("dane/nside1.pcx", n_side1, 0x80);
    load_pcx("dane/nside2.pcx", n_side2, 0x80);
    load_pcx("dane/lim1.pcx", p_lim, 0x80);
    load_pcx("dane/lim2.pcx", p_lim1, 0x80);
    load_pcx("dane/lim3.pcx", p_lim2, 0x80);
    load_pcx("dane/park.pcx", p_park, 0x80);
    load_pcx("dane/park1.pcx", p_park1, 0x80);
    load_pcx("dane/park2.pcx", p_park2, 0x80);
    load_pcx("dane/vase.pcx", p_vase, 0x80);
    load_pcx("dane/fireball.pcx", nic, 0x80);
    load_pcx("dane/polis.pcx", p_polis, 0x80);
    load_pcx("dane/crash.pcx", p_polis1, 0x80);
    load_pcx("dane/flaki.pcx", flaki, 0x80);
    load_pcx("dane/fmen1.pcx", flaki1, 0x80);
    load_pcx("dane/fmen2.pcx", flaki2, 0x80);
    load_pcx("dane/fmen3.pcx", flaki3, 0x80);
    load_pcx("dane/crash1.pcx", p_polis2, 0x80);
    load_pcx("dane/polis1.pcx", p_polis3, 0x80);
    load_pcx("dane/firekosz.pcx", p_firek, 0x80);
    load_pcx("dane/firekos1.pcx", p_firek1, 0x80);
    load_pcx("dane/bom1.pcx", p_bom, 0x80);
    load_pcx("dane/vase1.pcx", p_vase1, 0x80);
    load_pcx("dane/copd.pcx", p_copdet, 0x80);
    load_pcx("dane/COP.pcx", p_cop, 0x80);
    load_pcx("dane/COPs.pcx", p_cop1, 0x80);
    load_pcx("dane/COPs1.pcx", p_cop2, 0x80);
    load_pcx("dane/wyc1.pcx", p_wycie, 0x8c);
    load_pcx("dane/maska1.pcx", p_maska, 0x140);
    load_pcx("dane/maska2.pcx", p_maska1, 0x140);
    load_pcx("dane/maska3.pcx", p_maska2, 0x140);
    load_pcx("dane/dach.pcx", p_dach, 0x140);
    load_pcx("dane/blood1.pcx", p_krew1, 0x50);
    load_pcx("dane/blood2.pcx", p_krew2, 0x50);
    load_pcx("dane/blood3.pcx", p_krew3, 0x50);
    load_pcx("dane/wyc.pcx", p_wycie, 0x8c);
    load_pcx("dane/goni.pcx", p_goni, 0x50);
    load_pcx("dane/men.pcx", p_men, 0x80);
    load_pcx("dane/pole.pcx", p_pole, 0x80);
    load_pcx("dane/ole1.pcx", p_polec, 0x80);
    load_pcx("dane/pole1.pcx", p_pole1, 0x80);
    load_pcx("dane/pole2.pcx", p_pole2, 0x80);
    load_pcx("dane/pole3.pcx", p_pole3, 0x80);
    load_pcx("dane/pole4.pcx", p_pole4, 0x80);
    load_pcx("dane/pole5.pcx", p_pole5, 0x80);
    load_pcx("dane/kosz.pcx", p_kosz, 0x80);
    load_pcx("dane/kosz1.pcx", p_kosz1, 0x80);
    load_pcx("dane/tree.pcx", p_tree, 0x80);
    load_pcx("dane/tree2.pcx", p_tree2, 0x80);
    load_pcx("dane/borntree.pcx", p_tree3, 0x80);
    load_pcx("dane/dym.pcx", p_dym, 0x32);
    load_pcx("dane/live.pcx", p_live, 0x50);
    load_pcx("dane/live1.pcx", p_live1, 0x50);
    if (etap < 6) {
        load_pcx("dane/fireball.pcx", p_fire_ball, 0x80);
        load_pcx("dane/fireball.pcx", p_exp[0], 0x80);
        load_pcx("dane/fireball.pcx", p_exp[1], 0x80);
        load_pcx("dane/fireball.pcx", p_exp[2], 0x80);
    }
    load_pcx("dane/krew1.pcx", p_krew[0], 0x80);
    load_pcx("dane/krew2.pcx", p_krew[1], 0x80);
    load_pcx("dane/krew3.pcx", p_krew[2], 0x80);
    if (etap == 0) {
        load_pcx("dane/car.pcx", p_car, 0x80);
        load_pcx("dane/car2.pcx", p_car2, 0x80);
    }
    if ((unsigned)(etap - 1) < 3) {
        load_pcx("dane/caar.pcx", p_car, 0x80);
        load_pcx("dane/caar2.pcx", p_car2, 0x80);
    }
    if (etap < 3)
        load_pcx("dane/car1.pcx", p_car1, 0x80);
    if ((unsigned)(etap - 3) < 2)
        load_pcx("dane/carr1.pcx", p_car1, 0x80);
    if (etap > 3) {
        load_pcx("dane/cari.pcx", p_car, 0x80);
        load_pcx("dane/cari1.pcx", p_car2, 0x80);
    }
    if (etap == 5) {
        load_pcx("dane/caro.pcx", p_car, 0x80);
        load_pcx("dane/caro1.pcx", p_car2, 0x80);
    }
    if (etap == 7)
        load_pcx("dane/carc.pcx", p_car1, 0x80);
    if (etap == 6)
        load_pcx("dane/dzwig.pcx", p_car1, 0x80);
    if (etap < 4) {
        load_pcx("dane/mback1.pcx", m_back1, 0x80);
        load_pcx("dane/mback2.pcx", m_back2, 0x80);
        load_pcx("dane/mfront1.pcx", m_front1, 0x80);
        load_pcx("dane/mfront2.pcx", m_front2, 0x80);
        load_pcx("dane/mside1.pcx", m_side1, 0x80);
        load_pcx("dane/mside2.pcx", m_side2, 0x80);
    } else {
        load_pcx("dane/sside1.pcx", m_side1, 0x80);
        load_pcx("dane/sside2.pcx", m_side2, 0x80);
        load_pcx("dane/sback1.pcx", m_back1, 0x80);
        load_pcx("dane/sback2.pcx", m_back2, 0x80);
        load_pcx("dane/sfront1.pcx", m_front1, 0x80);
        load_pcx("dane/sfront2.pcx", m_front2, 0x80);
    }
    if (etap == 0 || etap == 3 || etap == 7) {
        load_pcx("dane/logo.pcx", p_miasto, 0xa0);
        load_pcx("dane/logo1.pcx", p_miasto1, 0xa0);
    }
    if (etap == 2 || (unsigned)(etap - 4) < 2 || etap == 6) {
        load_pcx("dane/logo3.pcx", p_miasto, 0xa0);
        load_pcx("dane/logo4.pcx", p_miasto1, 0xa0);
    }
    if (etap < 4)
        load_pcx("dane/mdead.pcx", m_dead, 0x80);
    else
        load_pcx("dane/odead.pcx", m_dead, 0x80);
    if (etap == 0)
        load_pcx("dane/reka.pcx", p_reka, 100);
    load_pcx("dane/floor.pcx", p_floor, 0x80);
    if ((unsigned)(etap - 3) < 2 || etap == 6)
        load_pcx("dane/floor1.pcx", p_floor, 0x80);
    if (etap == 7)
        load_pcx("dane/floor2.pcx", p_floor, 0x80);
    if (etap != 4)
        load_pcx("dane/brick2.pcx", wall_textures[4], 0x80);
    else
        load_pcx("dane/super.pcx", wall_textures[4], 0x80);

    f = dos_fopen("dane/pal.dat", "rb");
    if (f) {
        if (fread(Palette, 0x300, 1, f) != 1) { /* ignore */ }
        fclose(f);
    }
    f = NULL;
    if (etap == 0 || etap == 3 || etap == 7)
        f = dos_fopen("dane/shade.dat", "rb");
    if (etap == 2 || (unsigned)(etap - 4) < 2 || etap == 6)
        f = dos_fopen("dane/fog.dat", "rb");
    if (f) {
        if (fread(shade, 0x10000, 1, f) != 1) { /* ignore */ }
        fclose(f);
    }
}
