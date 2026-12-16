// _main @ 0000260c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int _main(void)

{
  undefined4 uVar1;
  double dVar2;
  void *pvVar3;
  uchar *puVar4;
  double dVar5;
  int iVar6;
  int *piVar7;
  int *piVar8;
  void *dst;
  bool bVar9;
  double dVar10;
  bool bVar11;
  int iVar12;
  undefined4 extraout_EAX;
  int extraout_EAX_00;
  int extraout_EAX_01;
  int extraout_EAX_02;
  int extraout_EAX_03;
  int extraout_EAX_04;
  int extraout_EAX_05;
  undefined4 extraout_EAX_06;
  int iVar13;
  int iVar14;
  void *spl;
  void *spl_00;
  void *spl_01;
  void *spl_02;
  void *spl_03;
  void *spl_04;
  void *f;
  undefined4 extraout_EAX_07;
  void *spl_05;
  void *f_00;
  void *spl_06;
  undefined4 extraout_EAX_08;
  void *spl_07;
  void *f_01;
  void *spl_08;
  undefined4 extraout_EAX_09;
  void *spl_09;
  void *f_02;
  void *spl_10;
  undefined4 extraout_EAX_10;
  void *spl_11;
  void *f_03;
  void *spl_12;
  undefined4 extraout_EAX_11;
  void *spl_13;
  void *f_04;
  undefined4 extraout_EAX_12;
  void *spl_14;
  void *f_05;
  void *f_06;
  void *spl_15;
  void *f_07;
  void *spl_16;
  void *f_08;
  void *spl_17;
  void *f_09;
  void *spl_18;
  void *f_10;
  void *spl_19;
  void *f_11;
  void *spl_20;
  void *f_12;
  void *spl_21;
  void *f_13;
  undefined4 extraout_EAX_13;
  void *spl_22;
  void *f_14;
  undefined4 extraout_EAX_14;
  undefined4 extraout_EAX_15;
  undefined4 extraout_EAX_16;
  undefined4 extraout_EAX_17;
  undefined4 extraout_EAX_18;
  undefined4 extraout_EAX_19;
  undefined4 extraout_EAX_20;
  undefined4 extraout_EAX_21;
  undefined4 extraout_EAX_22;
  undefined4 extraout_EAX_23;
  undefined4 extraout_EAX_24;
  undefined4 extraout_EAX_25;
  void *spl_23;
  void *f_15;
  void *spl_24;
  void *f_16;
  undefined4 extraout_EAX_26;
  undefined4 extraout_EAX_27;
  undefined4 extraout_EAX_28;
  void *f_17;
  uint uVar15;
  void *spl_25;
  void *spl_26;
  void *spl_27;
  void *spl_28;
  void *spl_29;
  void *spl_30;
  void *spl_31;
  void *spl_32;
  void *spl_33;
  void *spl_34;
  uint uVar16;
  uint uVar17;
  int unaff_ESI;
  int unaff_EDI;
  double dVar18;
  double dVar19;
  int local_84;
  double local_58;
  double local_50;
  double local_48;
  double local_40;
  uint local_38;
  
  ___main();
  bVar11 = false;
  iVar12 = _fifo;
  if (iVar12 == 0) {
    _fifo = 1;
    __go32_dpmi_get_protected_mode_interrupt_vector(9);
    __go32_dpmi_allocate_iret_wrapper();
    __go32_dpmi_set_protected_mode_interrupt_vector();
    _allegro_init();
    _install_timer();
    iVar12 = _install_sound(-1,0,"dane/wav/tree.wav");
    if (iVar12 != 0) {
      _printf("Bledy karty sound blaster\n");
                    /* WARNING: Subroutine does not return */
      _exit(1);
    }
  }
  iVar12 = _razk;
  if (iVar12 == 0) {
    _razk = 1;
    iVar12 = _set_gfx_mode(0,0x140,200,0,0);
    if (iVar12 != 0) {
      _allegro_exit();
      _printf("\nError setting graphics mode\n%s\n");
      return 1;
    }
    _setmode__Fs(0x13);
    _setmode__Fs(3);
    _textbackground(0);
    _textcolor(0xf);
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _textcolor(0);
    _cprintf(&DAT_0000158c);
    _textcolor(0xf);
    _cprintf("Wykop GameDev  \n");
    _textcolor(0);
    _cprintf(&DAT_0000158c);
    _printf("\n");
    _printf("\n");
    _cprintf("\n");
    _cprintf(&DAT_000015be);
    _textcolor(0xf);
    _cprintf("    KWEJK Arts Studio     \n");
    _textcolor(0);
    iVar12 = _retrace_count;
    do {
      iVar13 = _retrace_count;
    } while (iVar13 - iVar12 < 100);
    _get_pallete();
    _fade_out(1);
    _set_pallete(&_the_pallete);
    _clrscr();
    _textbackground(0);
    _textcolor(0xf);
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _printf("\n");
    _cprintf("\n");
    _cprintf(&DAT_000015f5);
    _textcolor(0xf);
    _cprintf("prezentuja gre pod tytulem \n");
    _textcolor(0);
    iVar12 = _retrace_count;
    do {
      iVar13 = _retrace_count;
    } while (iVar13 - iVar12 < 100);
    _fade_out();
    pvVar3 = (void *)_muzyka;
    _stop_sample(pvVar3);
  }
  _load_sample("dane/wav/szum.wav");
  _gun_fire = extraout_EAX;
  iVar12 = _etap;
  if (iVar12 == 2) {
    _fopen("dane/misja2.sav","w");
  }
  iVar12 = _etap;
  if (iVar12 == 3) {
    _fopen("dane/kuku3.sav","w");
  }
  iVar12 = _etap;
  if (iVar12 == 4) {
    _fopen("dane/hahana4.sav","w");
  }
  iVar12 = _etap;
  if (iVar12 == 5) {
    _fopen("dane/oo_na5.sav","w");
  }
  iVar12 = _etap;
  if (iVar12 == 6) {
    _fopen("dane/hoho.sav","w");
  }
  iVar12 = _etap;
  if (iVar12 == 7) {
    _fopen("dane/ostatni7.sav","w");
  }
  _fopen("dane/misja2.sav","r");
  if (extraout_EAX_00 != 0) {
    _pok = 1;
    _texty = 1;
    _endof = 0x8c;
  }
  iVar12 = _onnie;
  if (iVar12 == 0) {
    _fopen("dane/kuku3.sav","r");
    if (extraout_EAX_01 != 0) {
      _pok = 2;
    }
    _fopen("dane/hahana4.sav","r");
    if (extraout_EAX_02 != 0) {
      _pok = 3;
    }
    _fopen("dane/oo_na5.sav","r");
    if (extraout_EAX_03 != 0) {
      _pok = 4;
    }
    _fopen("dane/hoho.sav","r");
    if (extraout_EAX_04 != 0) {
      _pok = 5;
    }
    _fopen("dane/ostatni7.sav","r");
    if (extraout_EAX_05 != 0) {
      _pok = 6;
    }
  }
  iVar12 = _etap;
  if ((0 < iVar12) || (iVar12 = _onnie, iVar12 == 1)) {
    _texty = 0;
    _endof = 0;
  }
  iVar12 = _etap;
  if ((iVar12 == 0) && (iVar12 = _texty, iVar12 == 1)) {
    _set_gfx_mode(1,0x140,200,0,0);
    _load_bitmap("dane/menu.pcx",&_the_pallete);
    _the_image = extraout_EAX_06;
    _set_pallete(&_the_pallete);
    piVar7 = (int *)_the_image;
    iVar12 = piVar7[1];
    iVar13 = _gfx_driver;
    if (iVar13 == 0) {
      iVar13 = -iVar12;
    }
    else {
      iVar13 = *(int *)(iVar13 + 0x20) - iVar12;
    }
    piVar8 = (int *)_the_image;
    iVar14 = _gfx_driver;
    if (iVar14 == 0) {
      iVar14 = -*piVar8;
    }
    else {
      iVar14 = *(int *)(iVar14 + 0x1c) - *piVar8;
    }
    dst = (void *)_screen;
    pvVar3 = (void *)_the_image;
    _blit(pvVar3,dst,0,0,iVar14 / 2,iVar13 / 2,*piVar7,iVar12);
    pvVar3 = (void *)_the_image;
    _destroy_bitmap(pvVar3);
    do {
      bVar9 = false;
      iVar12 = _keyb;
      if ((iVar12 < 2) || (iVar12 = _keyb, 3 < iVar12)) {
        bVar9 = true;
      }
    } while (bVar9);
    iVar12 = _keyb;
    if (iVar12 == 2) {
      _onnie = 1;
      _pok = 0;
      _texty = 0;
      _endof = 0;
    }
  }
  _allocate_mem__Fv();
  _clrscr();
  _textbackground(1);
  _textcolor(0xe);
  _textbackground(0);
  _textcolor(0xe);
  _printf("\n");
  _load_gfx_data__Fv();
  _build_tables__Fv();
  iVar12 = _sa;
  if (iVar12 == 0) {
    _setmode__Fs(0x13);
    _setmode__Fs(3);
    _textbackground(1);
    _textcolor(0xe);
    _cprintf("Niszczyciel (C) Tomasz Raniszewski 1999 r.\n");
    _textbackground(0);
    _textcolor(0xe);
    _printf("\n");
    _cprintf("\nSterowanie\n");
    _printf("\n");
    _printf("Strzalki................ruch\n");
    _printf("Ctrl..................strzal\n");
    _printf("Spacja......wejdz do pojazdu\n");
    _printf("W................Wycieraczki\n");
    _printf("F11..................swiatlo\n");
    _cprintf("\n<SPACJA> ");
    do {
      iVar12 = _keyb;
    } while (iVar12 != 0x1f);
  }
  _lava = 0;
  iVar12 = _etap;
  if (iVar12 == 0) {
    _loadmap2__FPc("dane/level2-p.map");
  }
  iVar12 = _etap;
  if (iVar12 == 2) {
    _loadmap2__FPc("dane/level1-p.map");
  }
  iVar12 = _etap;
  if (iVar12 == 0) {
    _loadmap__FPc("dane/level1.map");
  }
  iVar12 = _etap;
  if (iVar12 == 2) {
    _loadmap__FPc("dane/level2.map");
    _guns = 3;
  }
  iVar12 = _etap;
  if (iVar12 == 3) {
    _loadmap2__FPc("dane/level3-p.map");
    _loadmap__FPc("dane/level3.map");
    _guns = 3;
  }
  iVar12 = _etap;
  if (iVar12 == 4) {
    _loadmap2__FPc("dane/level4-p.map");
    _loadmap__FPc("dane/level4.map");
    _guns = 3;
  }
  iVar12 = _etap;
  if (iVar12 == 5) {
    _loadmap2__FPc("dane/level5-p.map");
    _loadmap__FPc("dane/level5.map");
    _guns = 3;
  }
  iVar12 = _etap;
  if (iVar12 == 6) {
    _loadmap2__FPc("dane/levelx-p.map");
    _loadmap__FPc("dane/levelx.map");
    _gunes = 2;
    _guns = 3;
  }
  iVar12 = _etap;
  if (iVar12 == 7) {
    _loadmap2__FPc("dane/level6-p.map");
    _loadmap__FPc("dane/level6.map");
    _gunes = 2;
    _guns = 3;
  }
  iVar12 = _etap;
  if (iVar12 == 0) {
    iVar12 = _texty;
    if (iVar12 == 0) {
      _setmode__Fs(0x13);
      _setmode__Fs(3);
      _textcolor(0xe);
      _cprintf("Misja 1\n");
      _printf("\n");
      _printf("W miescie grasuje grozna szajka pedofili\n");
      _printf("Musisz uratowac biedne dzieci... \n");
      _textcolor(10);
      _cprintf("\nPoszukaj UZI w 3. smietniku\n");
      _printf("\n");
      _textcolor(0xf);
      _cprintf("\n<SPACJA>     ");
      _load_sample("dane/wav/gadka1.wav");
      _the_sample = spl;
      iVar12 = _pan;
      _play_sample(spl,0xff,iVar12,1000,0);
      _keyb = 1;
      do {
        iVar12 = _keyb;
      } while (iVar12 != 0x39);
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
    }
    _load_sample("dane/muzyka.wav");
    _muzyka = spl_00;
    _play_sample(spl_00,0xff,0x80,1000,-1);
  }
  _setmode__Fs(0x13);
  local_38 = 5;
  _set_pal__FPA3_Uci(&_Palette,5);
  iVar12 = _start_x;
  _x = iVar12 << 7 | 0x40;
  iVar12 = _start_y;
  _y = iVar12 << 7 | 0x40;
  _view_angle = 0x1e0;
  DAT_0005fc78 = 0xffffffff;
  iVar12 = _clock();
  Ram0005d0ec = iVar12;
LAB_00008823:
  do {
    iVar12 = _keyb;
    if (iVar12 == 1) {
      iVar13 = _clock();
      Ram0005d0f0 = iVar13;
      uVar1 = Ram0005d0ec;
      uVar1 = Ram0005d0ec;
      iVar12 = Ram0005d0ec;
      Ram0005d0a0 = (double)((iVar13 - iVar12) / 0x5b);
      _allegro_exit();
      __go32_dpmi_free_iret_wrapper();
      __go32_dpmi_set_protected_mode_interrupt_vector();
      return 0;
    }
    local_40 = 0.0;
    local_48 = 0.0;
    _ray_cast__Fv();
    iVar12 = _map_mode;
    if (iVar12 == 1) {
      _map__Fv();
    }
    local_84 = 0;
    iVar12 = _num_monsters;
    if (0 < iVar12) {
      do {
        iVar12 = _monster;
        if (*(char *)(iVar12 + 0x1c + local_84 * 0x20) == '\x01') {
          _monster_move__FP8Tmonster((void *)(local_84 * 0x20 + iVar12));
        }
        local_84 = local_84 + 1;
        iVar12 = _num_monsters;
      } while (local_84 < iVar12);
    }
    iVar12 = _vga;
    pvVar3 = (void *)_off_scr;
    _dosmemput(pvVar3,64000,iVar12);
    uVar1 = _frames;
    iVar12 = _frames;
    _frames = iVar12 + 1;
    uVar1 = _frames;
    uVar1 = _frames;
    uVar1 = _frames;
    iVar12 = _sam;
    if (((0 < iVar12) &&
        ((byte)(_DAT_00002540 < local_50 |
                (byte)((ushort)((ushort)(NAN(_DAT_00002540) || NAN(local_50)) << 10) >> 8) |
               (byte)((ushort)((ushort)(_DAT_00002540 == local_50) << 0xe) >> 8)) == 1)) &&
       (iVar12 = _sose, iVar12 == 0)) {
      iVar12 = _ani;
      if (iVar12 == 0) {
        _blood = 0;
      }
      uVar1 = _x;
      _fire_ball = uVar1;
      uVar1 = _y;
      DAT_0005fc64 = uVar1;
      uVar1 = __fire_ball;
      Ram0005fc70 = uVar1;
      Ram0005fc68 = 0x14;
      uVar1 = _view_angle;
      DAT_0005fc78 = uVar1;
      _move_fire_ball__FP7Tsprite(&_fire_ball);
    }
    iVar12 = _taim;
    if (0 < iVar12) {
      _taim = iVar12 + -1;
    }
    iVar12 = _zada;
    if ((iVar12 == 1) && (iVar12 = _mina, iVar12 == 0)) {
      puVar4 = (uchar *)__reka;
      _load_pcx__FPcPUcs("dane/1.pcx",puVar4,100);
      _zada = 2;
      _taim = 0x96;
    }
    iVar12 = _pol;
    if ((0 < iVar12) && (iVar12 = _texty, 0 < iVar12)) {
      _zada = 0;
    }
    iVar12 = _zada;
    if (iVar12 == 2) {
      iVar12 = _taim;
      if (iVar12 < 0x15) {
        if (iVar12 == 0x14) {
          puVar4 = (uchar *)__bom;
          _load_pcx__FPcPUcs("dane/1b.pcx",puVar4,0x80);
        }
        iVar12 = _taim;
        if (iVar12 == 0xf) {
          puVar4 = (uchar *)__bom;
          _load_pcx__FPcPUcs("dane/2b.pcx",puVar4,0x80);
          _load_sample("dane/wav/bum.wav");
          _gun_fire = spl_01;
          iVar13 = _pitch;
          iVar12 = _pan;
          _play_sample(spl_01,0xff,iVar12,iVar13,0);
          iVar13 = _pitch;
          iVar12 = _pan;
          pvVar3 = (void *)_gun_fire;
          _play_sample(pvVar3,0xff,iVar12,iVar13,0);
          iVar13 = _pitch;
          iVar12 = _pan;
          pvVar3 = (void *)_gun_fire;
          _play_sample(pvVar3,0xff,iVar12,iVar13,0);
          Ram0005d3b0 = 0xd;
          Ram0005d4a8 = 0xd;
          Ram0005d4a4 = 0xd;
          Ram0005d4a0 = 0xd;
          Ram0005e2b4 = 0xd;
          Ram0005e330 = 0xd;
          Ram0005e3ac = 0xd;
          Ram0005e3a8 = 0xd;
          Ram0005e3a4 = 0xd;
        }
        iVar12 = _taim;
        if (iVar12 == 10) {
          puVar4 = (uchar *)__bom;
          _load_pcx__FPcPUcs("dane/3b.pcx",puVar4,0x80);
        }
        iVar12 = _taim;
        if (iVar12 == 5) {
          puVar4 = (uchar *)__bom;
          _load_pcx__FPcPUcs("dane/4b.pcx",puVar4,0x80);
        }
        iVar12 = _taim;
        if (iVar12 == 0) {
          puVar4 = (uchar *)__bom;
          _load_pcx__FPcPUcs("dane/5b.pcx",puVar4,0x80);
          iVar12 = _taim;
          if (iVar12 == 0) {
            _zada = 0;
            _texty = 9;
          }
        }
        iVar12 = _min1;
        iVar13 = _object;
        uVar1 = __bom;
        *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        iVar12 = _min2;
        *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        iVar12 = _min3;
        *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        iVar12 = _min4;
        *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
      }
    }
    uVar17 = _keystate;
    if ((((uVar17 & 0x10) != 0) && (iVar12 = _zada, iVar12 == 1)) && (iVar12 = _taim, iVar12 == 0))
    {
      if ((5 < unaff_EDI) || (5 < unaff_ESI)) {
        pvVar3 = (void *)_muzyka;
        _stop_sample(pvVar3);
        _setmode__Fs(3);
        _textcolor(0xe);
        _cprintf("Misja 3\n");
        _printf("\n");
        _printf("Patrz gdzie stawiasz kloce.    \n");
        _printf("Fiasko misji.        \n");
        _textcolor(0xf);
        _cprintf("\n<SPACJA>     ");
        pvVar3 = (void *)_moto;
        _stop_sample(pvVar3);
        pvVar3 = (void *)_gun_fire;
        _stop_sample(pvVar3);
        pvVar3 = (void *)_the_sample;
        _stop_sample(pvVar3);
        _load_sample("dane/wav/gadka12.wav");
        _the_sample = spl_02;
        iVar13 = _pitch;
        iVar12 = _pan;
        _play_sample(spl_02,0xff,iVar12,iVar13,0);
        _keyb = 1;
        do {
          iVar12 = _keyb;
        } while (iVar12 != 0x39);
                    /* WARNING: Subroutine does not return */
        _exit(1);
      }
      _taim = 10;
      iVar12 = _mina;
      if (iVar12 == 4) {
        iVar12 = _min1;
        iVar13 = _object;
        *(uint *)(iVar13 + iVar12 * 0x1c) = unaff_EDI << 7 | 0x40;
        *(uint *)(iVar13 + 4 + iVar12 * 0x1c) = unaff_ESI << 7 | 0x40;
      }
      iVar12 = _mina;
      if (iVar12 == 3) {
        iVar12 = _min2;
        iVar13 = _object;
        *(uint *)(iVar13 + iVar12 * 0x1c) = unaff_EDI << 7 | 0x40;
        *(uint *)(iVar13 + 4 + iVar12 * 0x1c) = unaff_ESI << 7 | 0x40;
      }
      iVar12 = _mina;
      if (iVar12 == 2) {
        iVar12 = _min3;
        iVar13 = _object;
        *(uint *)(iVar13 + iVar12 * 0x1c) = unaff_EDI << 7 | 0x40;
        *(uint *)(iVar13 + 4 + iVar12 * 0x1c) = unaff_ESI << 7 | 0x40;
      }
      iVar12 = _mina;
      if (iVar12 == 1) {
        iVar12 = _min4;
        iVar13 = _object;
        *(uint *)(iVar13 + iVar12 * 0x1c) = unaff_EDI << 7 | 0x40;
        *(uint *)(iVar13 + 4 + iVar12 * 0x1c) = unaff_ESI << 7 | 0x40;
      }
      _load_sample("dane/wav/mymmag.wav");
      _gun_fire = spl_03;
      iVar13 = _pitch;
      iVar12 = _pan;
      _play_sample(spl_03,0xff,iVar12,iVar13,0);
      iVar12 = _mina;
      _mina = iVar12 + -1;
      if (iVar12 + -1 == 1) {
        puVar4 = (uchar *)_licz;
        _load_pcx__FPcPUcs("dane/1l.pcx",puVar4,0x46);
      }
      iVar12 = _mina;
      if (iVar12 == 2) {
        puVar4 = (uchar *)_licz;
        _load_pcx__FPcPUcs("dane/2l.pcx",puVar4,0x46);
      }
      iVar12 = _mina;
      if (iVar12 == 3) {
        puVar4 = (uchar *)_licz;
        _load_pcx__FPcPUcs("dane/3l.pcx",puVar4,0x46);
      }
    }
    uVar17 = _keystate;
    if (((uVar17 & 0x10) == 0) || (iVar12 = _zada, iVar12 != 0)) {
      uVar1 = _keyb;
    }
    else {
      _jest = 1;
      _wala = 1;
      iVar12 = _ani;
      if (iVar12 == 0) {
        _ok = 1;
      }
      iVar13 = _bron;
      if ((iVar13 == 4) || ((iVar13 == 5 && (iVar12 == 2)))) {
        _ok = 1;
      }
      iVar12 = _bron;
      if ((iVar12 == 3) && (iVar12 = _ani, iVar12 == 1)) {
        _ok = 1;
      }
      iVar12 = _ok;
      if (iVar12 == 1) {
        _leci = 0;
        iVar12 = _ani;
        if (iVar12 == 0) {
          _blood = 0;
        }
        uVar1 = _x;
        _fire_ball = uVar1;
        uVar1 = _y;
        DAT_0005fc64 = uVar1;
        uVar1 = __fire_ball;
        Ram0005fc70 = uVar1;
        Ram0005fc68 = 0x14;
        uVar1 = _view_angle;
        DAT_0005fc78 = uVar1;
        _move_fire_ball__FP7Tsprite(&_fire_ball);
      }
      _ok = 0;
    }
    iVar12 = _keyb;
    if (((iVar12 == 0x39) && (iVar12 = _sam, iVar12 == 1)) && (iVar12 = _odsam, 0x32 < iVar12)) {
      pvVar3 = (void *)_moto;
      _stop_sample(pvVar3);
      _sam = 0;
      _odsam = 0;
      iVar12 = _fan;
      iVar6 = _object;
      iVar12 = iVar12 * 0x1c;
      iVar14 = _ludy;
      *(uint *)(iVar6 + 4 + iVar12) = iVar14 << 7 | 0x40;
      iVar13 = _ludx;
      *(uint *)(iVar6 + iVar12) = iVar13 << 7 | 0x40;
      uVar1 = __car;
      *(undefined4 *)(iVar6 + 0x10 + iVar12) = uVar1;
      *(undefined4 *)(&_world + iVar13 * 0x7c + iVar14 * 4) = 0xfffffff6;
      _last = iVar13;
      _last1 = iVar14;
    }
    iVar12 = _keyb;
    if (((iVar12 == 0x39) && (iVar12 = _sam, 1 < iVar12)) && (iVar12 = _odsam, 0x32 < iVar12)) {
      pvVar3 = (void *)_moto;
      _stop_sample(pvVar3);
      _sam = 0;
      _odsam = 0;
      iVar12 = _wfan;
      iVar6 = _object;
      iVar12 = iVar12 * 0x1c;
      iVar14 = _ludy;
      *(uint *)(iVar6 + 4 + iVar12) = iVar14 << 7 | 0x40;
      iVar13 = _ludx;
      *(uint *)(iVar6 + iVar12) = iVar13 << 7 | 0x40;
      uVar1 = __car1;
      *(undefined4 *)(iVar6 + 0x10 + iVar12) = uVar1;
      *(undefined4 *)(&_world + iVar13 * 0x7c + iVar14 * 4) = 0xfffffff5;
      _wlast = iVar13;
      _wlast1 = iVar14;
    }
    iVar12 = _mina;
    if (((3 < iVar12) && (iVar12 = _zada, iVar12 == 0)) && (iVar12 = _comam, iVar12 == 0)) {
      pvVar3 = (void *)_muzyka;
      _stop_sample(pvVar3);
      _comam = 1;
      _setmode__Fs(3);
      _textcolor(0xe);
      _cprintf("Misja 3\n");
      _printf("\n");
      _printf("Znajdz duzy walec po \n");
      _printf("duzo ladnych rzeczy. \n");
      _textcolor(0xf);
      _cprintf("\n<SPACJA>     ");
      pvVar3 = (void *)_moto;
      _stop_sample(pvVar3);
      pvVar3 = (void *)_gun_fire;
      _stop_sample(pvVar3);
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
      _load_sample("dane/wav/gadka11.wav");
      _the_sample = spl_04;
      iVar13 = _pitch;
      iVar12 = _pan;
      _play_sample(spl_04,0xff,iVar12,iVar13,0);
      _keyb = 1;
      do {
        iVar12 = _keyb;
      } while (iVar12 != 0x39);
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
      _fopen("dane/pal.dat","rb");
      _fread(&_Palette,0x300,1,f);
      _setmode__Fs(0x13);
      _set_pal__FPA3_Uci(&_Palette,local_38);
      pvVar3 = (void *)_muzyka;
      _play_sample(pvVar3,0xff,0x80,1000,-1);
    }
    iVar12 = _texty;
    if ((iVar12 == 1) && (iVar12 = _pol, iVar12 < 0x1e)) {
      uVar1 = _endof;
      iVar12 = _endof;
      _endof = iVar12 + 1;
      uVar1 = _endof;
      uVar1 = _endof;
      uVar1 = _endof;
    }
    iVar12 = _endof;
    if (0x8c < iVar12) {
      iVar12 = _etap;
      if ((iVar12 == 6) || (iVar12 = _pok, iVar12 == 6)) {
        _endof = 0;
        pvVar3 = (void *)_muzyka;
        _stop_sample(pvVar3);
        pvVar3 = (void *)_the_sample;
        _stop_sample(pvVar3);
        pvVar3 = (void *)_gun_fire;
        _stop_sample(pvVar3);
        pvVar3 = (void *)_moto;
        _stop_sample(pvVar3);
        pvVar3 = (void *)_termi;
        _stop_sample(pvVar3);
        _setmode__Fs(3);
        _textcolor(0xe);
        _cprintf("Misja 7\n");
        _printf("\n");
        _printf("Przy naszym pojezdzie dostaniesz dalsze info i\n");
        _printf("ostatnie zlecenie - zabic Karola Wojtyle. \n");
        _textcolor(0xf);
        _cprintf("\n<SPACJA>     ");
        _load_sample("dane/wav/firebazo.wav");
        _gun_fire = extraout_EAX_07;
        puVar4 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/bazook.pcx",puVar4,100);
        puVar4 = (uchar *)__fire_ball;
        _load_pcx__FPcPUcs("dane/rakieta.pcx",puVar4,0x80);
        puVar4 = (uchar *)__exp;
        _load_pcx__FPcPUcs("dane/exp1b.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d258;
        _load_pcx__FPcPUcs("dane/exp2b.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d25c;
        _load_pcx__FPcPUcs("dane/exp3b.pcx",puVar4,0x80);
        _bron = 6;
        _pol = 0x46;
        Ram0005f8e0 = 0;
        _rach = 0;
        _ani = 0;
        _sam = 0;
        _odsam = 0;
        _load_sample("dane/wav/gadka14.wav");
        _the_sample = spl_05;
        iVar13 = _pitch;
        iVar12 = _pan;
        _play_sample(spl_05,0xff,iVar12,iVar13,0);
        _keyb = 1;
        do {
          iVar12 = _keyb;
        } while (iVar12 != 0x39);
        pvVar3 = (void *)_the_sample;
        _stop_sample(pvVar3);
        _fopen("dane/pal.dat","rb");
        _fread(&_Palette,0x300,1,f_00);
        _setmode__Fs(0x13);
        _set_pal__FPA3_Uci(&_Palette,local_38);
        _gunes = 2;
        _zycie = 0;
        _sa = 1;
        _ijg = 0;
        Ram0005f838 = 0;
        _sa = 1;
        _guns = 3;
        _etap = 7;
        _load_sample("dane/muzyka1.wav");
        _muzyka = spl_06;
        _play_sample(spl_06,0xff,0x80,1000,-1);
        _main();
      }
      iVar12 = _endof;
      if (0x8c < iVar12) {
        iVar12 = _etap;
        if ((iVar12 == 5) || (iVar12 = _pok, iVar12 == 5)) {
          _endof = 0;
          pvVar3 = (void *)_muzyka;
          _stop_sample(pvVar3);
          pvVar3 = (void *)_the_sample;
          _stop_sample(pvVar3);
          pvVar3 = (void *)_gun_fire;
          _stop_sample(pvVar3);
          pvVar3 = (void *)_moto;
          _stop_sample(pvVar3);
          _setmode__Fs(3);
          _textcolor(0xe);
          _cprintf("Misja 6\n");
          _printf("\n");
          _printf("WOJTYLA: Ale mnie wkurwiles, ide spuscic wpierdol dla ciebie!\n");
          _printf("Nigdy nie uda ci sie uwolnic dzieci, ktore zamknalem w katakumbach!         \n");
          _textcolor(0xf);
          _cprintf("\n<SPACJA>     ");
          _load_sample("dane/wav/firebazo.wav");
          _gun_fire = extraout_EAX_08;
          puVar4 = (uchar *)__reka;
          _load_pcx__FPcPUcs("dane/bazook.pcx",puVar4,100);
          puVar4 = (uchar *)__fire_ball;
          _load_pcx__FPcPUcs("dane/rakieta.pcx",puVar4,0x80);
          puVar4 = (uchar *)__exp;
          _load_pcx__FPcPUcs("dane/exp1b.pcx",puVar4,0x80);
          puVar4 = (uchar *)DAT_0005d258;
          _load_pcx__FPcPUcs("dane/exp2b.pcx",puVar4,0x80);
          puVar4 = (uchar *)DAT_0005d25c;
          _load_pcx__FPcPUcs("dane/exp3b.pcx",puVar4,0x80);
          _bron = 6;
          Ram0005f8e0 = 0;
          _rach = 0;
          _ani = 0;
          _sam = 0;
          _odsam = 0;
          _load_sample("dane/wav/gadka22.wav");
          _the_sample = spl_07;
          iVar13 = _pitch;
          iVar12 = _pan;
          _play_sample(spl_07,0xff,iVar12,iVar13,0);
          _keyb = 1;
          do {
            iVar12 = _keyb;
          } while (iVar12 != 0x39);
          pvVar3 = (void *)_the_sample;
          _stop_sample(pvVar3);
          _fopen("dane/pal.dat","rb");
          _fread(&_Palette,0x300,1,f_01);
          _setmode__Fs(0x13);
          _set_pal__FPA3_Uci(&_Palette,local_38);
          _gunes = 2;
          _zycie = 0;
          _sa = 1;
          _ijg = 0;
          Ram0005f838 = 0;
          _sa = 1;
          _guns = 3;
          _etap = 6;
          _load_sample("dane/muzyka1.wav");
          _muzyka = spl_08;
          _play_sample(spl_08,0xff,0x80,1000,-1);
          _main();
        }
        iVar12 = _endof;
        if (0x8c < iVar12) {
          iVar12 = _etap;
          if ((iVar12 == 4) || (iVar12 = _pok, iVar12 == 4)) {
            _endof = 0;
            pvVar3 = (void *)_muzyka;
            _stop_sample(pvVar3);
            pvVar3 = (void *)_the_sample;
            _stop_sample(pvVar3);
            pvVar3 = (void *)_gun_fire;
            _stop_sample(pvVar3);
            pvVar3 = (void *)_moto;
            _stop_sample(pvVar3);
            _setmode__Fs(3);
            _textcolor(0xe);
            _cprintf("Misja 5\n");
            _printf("\n");
            _printf("Przy naszym pojezdzie dostaniesz dalsze info i\n");
            _printf("opatrzysz rany. Po drodze przeszukaj kosze na smieci.  \n");
            _textcolor(0xf);
            _cprintf("\n<SPACJA>     ");
            puVar4 = (uchar *)__fire_ball;
            _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
            puVar4 = (uchar *)__exp;
            _load_pcx__FPcPUcs("dane/exp1.pcx",puVar4,0x80);
            puVar4 = (uchar *)DAT_0005d258;
            _load_pcx__FPcPUcs("dane/exp2.pcx",puVar4,0x80);
            puVar4 = (uchar *)DAT_0005d25c;
            _load_pcx__FPcPUcs("dane/exp3.pcx",puVar4,0x80);
            _load_sample("dane/wav/dubeltow.wav");
            _gun_fire = extraout_EAX_09;
            puVar4 = (uchar *)__reka;
            _load_pcx__FPcPUcs("dane/1.pcx",puVar4,100);
            _bron = 2;
            Ram0005f8e0 = 0;
            _rach = 0;
            _ani = 0;
            _sam = 0;
            _odsam = 0;
            _load_sample("dane/wav/gadka16.wav");
            _the_sample = spl_09;
            iVar13 = _pitch;
            iVar12 = _pan;
            _play_sample(spl_09,0xff,iVar12,iVar13,0);
            _keyb = 1;
            do {
              iVar12 = _keyb;
            } while (iVar12 != 0x39);
            pvVar3 = (void *)_the_sample;
            _stop_sample(pvVar3);
            _fopen("dane/pal.dat","rb");
            _fread(&_Palette,0x300,1,f_02);
            _setmode__Fs(0x13);
            _set_pal__FPA3_Uci(&_Palette,local_38);
            _zycie = 0;
            _sa = 1;
            _ijg = 0;
            Ram0005f838 = 0;
            _sa = 1;
            _guns = 3;
            _etap = 5;
            _load_sample("dane/muzyka1.wav");
            _muzyka = spl_10;
            _play_sample(spl_10,0xff,0x80,1000,-1);
            _main();
          }
          iVar12 = _endof;
          if (0x8c < iVar12) {
            iVar12 = _etap;
            if ((iVar12 == 3) || (iVar12 = _pok, iVar12 == 3)) {
              _endof = 0;
              pvVar3 = (void *)_muzyka;
              _stop_sample(pvVar3);
              pvVar3 = (void *)_the_sample;
              _stop_sample(pvVar3);
              pvVar3 = (void *)_gun_fire;
              _stop_sample(pvVar3);
              pvVar3 = (void *)_moto;
              _stop_sample(pvVar3);
              _setmode__Fs(3);
              _textcolor(0xe);
              _cprintf("Misja 4\n");
              _printf("\n");
              _printf("Przy naszym pojezdzie dostaniesz dalsze info i\n");
              _printf("duzo ladnych rzeczy. \n");
              _textcolor(0xf);
              _cprintf("\n<SPACJA>     ");
              puVar4 = (uchar *)__fire_ball;
              _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
              puVar4 = (uchar *)__exp;
              _load_pcx__FPcPUcs("dane/exp1.pcx",puVar4,0x80);
              puVar4 = (uchar *)DAT_0005d258;
              _load_pcx__FPcPUcs("dane/exp2.pcx",puVar4,0x80);
              puVar4 = (uchar *)DAT_0005d25c;
              _load_pcx__FPcPUcs("dane/exp3.pcx",puVar4,0x80);
              _load_sample("dane/wav/dubeltow.wav");
              _gun_fire = extraout_EAX_10;
              puVar4 = (uchar *)__reka;
              _load_pcx__FPcPUcs("dane/1.pcx",puVar4,100);
              _bron = 2;
              Ram0005f8e0 = 0;
              _rach = 0;
              _ani = 0;
              _sam = 0;
              _odsam = 0;
              _load_sample("dane/wav/gadka14.wav");
              _the_sample = spl_11;
              iVar13 = _pitch;
              iVar12 = _pan;
              _play_sample(spl_11,0xff,iVar12,iVar13,0);
              _keyb = 1;
              do {
                iVar12 = _keyb;
              } while (iVar12 != 0x39);
              pvVar3 = (void *)_the_sample;
              _stop_sample(pvVar3);
              _fopen("dane/pal.dat","rb");
              _fread(&_Palette,0x300,1,f_03);
              _setmode__Fs(0x13);
              _set_pal__FPA3_Uci(&_Palette,local_38);
              _zycie = 0;
              _sa = 1;
              _ijg = 0;
              Ram0005f838 = 0;
              _sa = 1;
              _guns = 3;
              _etap = 4;
              _load_sample("dane/muzyka1.wav");
              _muzyka = spl_12;
              _play_sample(spl_12,0xff,0x80,1000,-1);
              _main();
            }
            iVar12 = _endof;
            if (0x8c < iVar12) {
              iVar12 = _etap;
              if ((iVar12 == 2) || (iVar12 = _pok, iVar12 == 2)) {
                _endof = 0;
                pvVar3 = (void *)_muzyka;
                _stop_sample(pvVar3);
                pvVar3 = (void *)_the_sample;
                _stop_sample(pvVar3);
                pvVar3 = (void *)_gun_fire;
                _stop_sample(pvVar3);
                pvVar3 = (void *)_moto;
                _stop_sample(pvVar3);
                _setmode__Fs(3);
                _textcolor(0xe);
                _cprintf("Misja 3\n");
                _printf("\n");
                _printf("Czas nasrac Wojtyle na wycieraczke xD Zestaw \n");
                _printf("czterech soczystych stolcow  \n");
                _printf("znajdziesz w koszach na smieci. \n");
                _textcolor(0xf);
                _cprintf("\n<SPACJA>     ");
                puVar4 = (uchar *)__fire_ball;
                _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
                puVar4 = (uchar *)__exp;
                _load_pcx__FPcPUcs("dane/exp1.pcx",puVar4,0x80);
                puVar4 = (uchar *)DAT_0005d258;
                _load_pcx__FPcPUcs("dane/exp2.pcx",puVar4,0x80);
                puVar4 = (uchar *)DAT_0005d25c;
                _load_pcx__FPcPUcs("dane/exp3.pcx",puVar4,0x80);
                _load_sample("dane/wav/dubeltow.wav");
                _gun_fire = extraout_EAX_11;
                puVar4 = (uchar *)__reka;
                _load_pcx__FPcPUcs("dane/1.pcx",puVar4,100);
                _bron = 2;
                Ram0005f8e0 = 0;
                _rach = 0;
                _ani = 0;
                _sam = 0;
                _odsam = 0;
                _load_sample("dane/wav/gadka9.wav");
                _the_sample = spl_13;
                iVar13 = _pitch;
                iVar12 = _pan;
                _play_sample(spl_13,0xff,iVar12,iVar13,0);
                _keyb = 1;
                do {
                  iVar12 = _keyb;
                } while (iVar12 != 0x39);
                pvVar3 = (void *)_the_sample;
                _stop_sample(pvVar3);
                _fopen("dane/pal.dat","rb");
                _fread(&_Palette,0x300,1,f_04);
                _setmode__Fs(0x13);
                _set_pal__FPA3_Uci(&_Palette,local_38);
                _zycie = 0;
                _sa = 1;
                _ijg = 0;
                Ram0005f838 = 0;
                _sa = 1;
                _etap = 3;
                pvVar3 = (void *)_muzyka;
                _play_sample(pvVar3,0xff,0x80,1000,-1);
                _main();
              }
              iVar12 = _endof;
              if ((0x8c < iVar12) && ((iVar12 = _etap, iVar12 == 0 || (iVar12 = _pok, iVar12 == 1)))
                 ) {
                _endof = 0;
                pvVar3 = (void *)_muzyka;
                _stop_sample(pvVar3);
                pvVar3 = (void *)_the_sample;
                _stop_sample(pvVar3);
                pvVar3 = (void *)_gun_fire;
                _stop_sample(pvVar3);
                pvVar3 = (void *)_moto;
                _stop_sample(pvVar3);
                _setmode__Fs(3);
                _textcolor(0xe);
                _cprintf("Misja 2\n");
                _printf("\n");
                _printf("WIADOMOSC: Nowa partia dzieci przybedzie   \n");
                _printf("dzis do miasta. Znajdz nasz grozny spychacz - \n");
                _printf("dostaniesz nowe zlecenie.\n");
                _textcolor(0xf);
                _cprintf("\n<SPACJA>     ");
                puVar4 = (uchar *)__fire_ball;
                _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
                puVar4 = (uchar *)__exp;
                _load_pcx__FPcPUcs("dane/exp1.pcx",puVar4,0x80);
                puVar4 = (uchar *)DAT_0005d258;
                _load_pcx__FPcPUcs("dane/exp2.pcx",puVar4,0x80);
                puVar4 = (uchar *)DAT_0005d25c;
                _load_pcx__FPcPUcs("dane/exp3.pcx",puVar4,0x80);
                _load_sample("dane/wav/dubeltow.wav");
                _gun_fire = extraout_EAX_12;
                puVar4 = (uchar *)__reka;
                _load_pcx__FPcPUcs("dane/1.pcx",puVar4,100);
                _bron = 2;
                Ram0005f8e0 = 0;
                _rach = 0;
                _ani = 0;
                _sam = 0;
                _odsam = 0;
                _load_sample("dane/wav/gadka14.wav");
                _the_sample = spl_14;
                iVar13 = _pitch;
                iVar12 = _pan;
                _play_sample(spl_14,0xff,iVar12,iVar13,0);
                _keyb = 1;
                do {
                  iVar12 = _keyb;
                } while (iVar12 != 0x39);
                pvVar3 = (void *)_the_sample;
                _stop_sample(pvVar3);
                _fopen("dane/pal.dat","rb");
                _fread(&_Palette,0x300,1,f_05);
                _setmode__Fs(0x13);
                _set_pal__FPA3_Uci(&_Palette,local_38);
                _zycie = 0;
                _sa = 1;
                _ijg = 0;
                Ram0005f838 = 0;
                _sa = 1;
                _etap = 2;
                pvVar3 = (void *)_muzyka;
                _play_sample(pvVar3,0xff,0x80,1000,-1);
                _main();
              }
            }
          }
        }
      }
    }
    iVar12 = _smier;
    if (((iVar12 == 0x19) && (iVar12 = _texty, iVar12 == 0)) && (iVar12 = _etap, iVar12 == 6)) {
      _smier = 0x1a;
      pvVar3 = (void *)_muzyka;
      _stop_sample(pvVar3);
      _setmode__Fs(3);
      _textcolor(0xe);
      _cprintf("Misja 6\n");
      _printf("\n");
      _printf("To byl Papanator! Zniszcz katakumby.   \n");
      _textcolor(0xf);
      _cprintf("\n<SPACJA>     ");
      pvVar3 = (void *)_moto;
      _stop_sample(pvVar3);
      pvVar3 = (void *)_gun_fire;
      _stop_sample(pvVar3);
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
      _keyb = 1;
      do {
        iVar12 = _keyb;
      } while (iVar12 != 0x39);
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
      _fopen("dane/pal.dat","rb");
      _fread(&_Palette,0x300,1,f_06);
      _setmode__Fs(0x13);
      _set_pal__FPA3_Uci(&_Palette,local_38);
      pvVar3 = (void *)_muzyka;
      _play_sample(pvVar3,0xff,0x80,1000,-1);
    }
    iVar12 = _texty;
    if (iVar12 == 9) {
      iVar12 = _obuz;
      _obuz = iVar12 + 1;
      if (0x14 < iVar12 + 1) {
        _obuz = 0;
        _texty = 1;
        pvVar3 = (void *)_muzyka;
        _stop_sample(pvVar3);
        _pol = 0x46;
        _setmode__Fs(3);
        _textcolor(0xe);
        _cprintf("Misja 1\n");
        _printf("\n");
        _printf("Dobra robota.\n");
        iVar12 = _etap;
        if (iVar12 == 0) {
          _printf("Taki niezywy xDDD \n");
        }
        iVar12 = _etap;
        if (iVar12 == 2) {
          _printf("Ale uwazaj!     ");
        }
        iVar12 = _etap;
        if (iVar12 == 3) {
          _printf("Jeblo smrodem xD\n");
        }
        iVar12 = _etap;
        if (iVar12 == 4) {
          _printf("Dobrze, ze zdech.   ");
        }
        _printf("Pilnuj dupski\n");
        _printf("swoje bo sciga cie bojowka Cenzopapistow! \n");
        _textcolor(0xf);
        _cprintf("\n<SPACJA>     ");
        pvVar3 = (void *)_moto;
        _stop_sample(pvVar3);
        iVar12 = _etap;
        if ((iVar12 == 2) || (iVar12 == 4)) {
          _sam = 0;
          _odsam = 0;
          iVar12 = _wfan;
          iVar6 = _object;
          iVar12 = iVar12 * 0x1c;
          iVar14 = _ludy;
          *(uint *)(iVar6 + 4 + iVar12) = iVar14 << 7 | 0x40;
          iVar13 = _ludx;
          *(uint *)(iVar6 + iVar12) = iVar13 << 7 | 0x40;
          uVar1 = __car1;
          *(undefined4 *)(iVar6 + 0x10 + iVar12) = uVar1;
          *(undefined4 *)(&_world + iVar13 * 0x7c + iVar14 * 4) = 0xfffffff5;
          _wlast = iVar13;
          _wlast1 = iVar14;
        }
        pvVar3 = (void *)_gun_fire;
        _stop_sample(pvVar3);
        pvVar3 = (void *)_the_sample;
        _stop_sample(pvVar3);
        _load_sample("dane/wav/gadka5.wav");
        _the_sample = spl_15;
        iVar13 = _pitch;
        iVar12 = _pan;
        _play_sample(spl_15,0xff,iVar12,iVar13,0);
        _keyb = 1;
        do {
          iVar12 = _keyb;
        } while (iVar12 != 0x39);
        pvVar3 = (void *)_the_sample;
        _stop_sample(pvVar3);
        _fopen("dane/pal.dat","rb");
        _fread(&_Palette,0x300,1,f_07);
        _setmode__Fs(0x13);
        _set_pal__FPA3_Uci(&_Palette,local_38);
        pvVar3 = (void *)_muzyka;
        _play_sample(pvVar3,0xff,0x80,1000,-1);
      }
    }
    iVar12 = _keyb;
    if (((iVar12 == 0x39) && (iVar12 = _etap, iVar12 == 3)) &&
       ((iVar12 = _tak, iVar12 == 2 && (iVar12 = _mina, 3 < iVar12)))) {
      pvVar3 = (void *)_muzyka;
      _stop_sample(pvVar3);
      _setmode__Fs(3);
      _textcolor(0xe);
      _cprintf("Misja 3\n");
      _printf("\n");
      _zada = 1;
      puVar4 = (uchar *)__reka;
      _load_pcx__FPcPUcs("dane/mina.pcx",puVar4,100);
      _printf("Fekal jest z ciebie dumny\n");
      _printf("Zanies kupsztale pod dom Wojtyly i rozstaw je wokol budynku    \n");
      _printf("ADRES: Zgoda 18/2 95-200 Pabianice\n");
      _textcolor(0xf);
      _cprintf("\n<SPACJA>     ");
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
      pvVar3 = (void *)_gun_fire;
      _stop_sample(pvVar3);
      _load_sample("dane/wav/gadka10.wav");
      _the_sample = spl_16;
      iVar13 = _pitch;
      iVar12 = _pan;
      _play_sample(spl_16,0xff,iVar12,iVar13,0);
      _keyb = 1;
      do {
        iVar12 = _keyb;
      } while (iVar12 != 0x39);
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
      _fopen("dane/pal.dat","rb");
      _fread(&_Palette,0x300,1,f_08);
      _setmode__Fs(0x13);
      _set_pal__FPA3_Uci(&_Palette,local_38);
      pvVar3 = (void *)_muzyka;
      _play_sample(pvVar3,0xff,0x80,1000,-1);
    }
    bVar9 = false;
    iVar12 = _keyb;
    if (((((iVar12 == 0x39) && (iVar12 = _tak, iVar12 == 2)) && (iVar12 = _guns, iVar12 < 3)) &&
        (iVar12 = _etap, iVar12 != 4)) ||
       (((iVar12 = _keyb, iVar12 == 0x39 && (iVar12 = _tak, iVar12 == 2)) &&
        ((iVar12 = _mina, iVar12 < 4 && (iVar12 = _etap, iVar12 == 3)))))) {
      bVar9 = true;
    }
    if (bVar9) {
      pvVar3 = (void *)_muzyka;
      _stop_sample(pvVar3);
      _setmode__Fs(3);
      _textcolor(0xe);
      _cprintf("Misja 1\n");
      _printf("\n");
      _printf("Spychacz twardo co xD \n");
      _printf("Wroc tu jak ogarniesz bron ziomeczku.\n");
      _textcolor(0xf);
      _cprintf("\n<SPACJA>     ");
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
      pvVar3 = (void *)_gun_fire;
      _stop_sample(pvVar3);
      _load_sample("dane/wav/gadka4.wav");
      _the_sample = spl_17;
      iVar13 = _pitch;
      iVar12 = _pan;
      _play_sample(spl_17,0xff,iVar12,iVar13,0);
      _keyb = 1;
      do {
        iVar12 = _keyb;
      } while (iVar12 != 0x39);
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
      _fopen("dane/pal.dat","rb");
      _fread(&_Palette,0x300,1,f_09);
      _setmode__Fs(0x13);
      _set_pal__FPA3_Uci(&_Palette,local_38);
      pvVar3 = (void *)_muzyka;
      _play_sample(pvVar3,0xff,0x80,1000,-1);
    }
    iVar12 = _keyb;
    if (((iVar12 == 0x39) && (iVar12 = _tak, iVar12 == 2)) &&
       ((iVar12 = _guns, iVar12 == 3 && (iVar12 = _etap, iVar12 == 0)))) {
      pvVar3 = (void *)_muzyka;
      _stop_sample(pvVar3);
      _setmode__Fs(3);
      _textcolor(0xe);
      _cprintf("Misja 1\n");
      _printf("\n");
      _printf("Spychacz twardo co xD \n");
      _printf("Zabij prof. Bialkova\n");
      _printf("\n");
      _printf("Znajdziesz go pod siedziba jego pedofilskiego portalu\n");
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
      _textcolor(0xf);
      _cprintf("\n<SPACJA>     ");
      pvVar3 = (void *)_gun_fire;
      _stop_sample(pvVar3);
      _load_sample("dane/wav/gadka3.wav");
      _the_sample = spl_18;
      iVar13 = _pitch;
      iVar12 = _pan;
      _play_sample(spl_18,0xff,iVar12,iVar13,0);
      _keyb = 1;
      do {
        iVar12 = _keyb;
      } while (iVar12 != 0x39);
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
      _fopen("dane/pal.dat","rb");
      _fread(&_Palette,0x300,1,f_10);
      _setmode__Fs(0x13);
      _set_pal__FPA3_Uci(&_Palette,local_38);
      iVar12 = _pro;
      iVar13 = _object;
      uVar1 = __men;
      *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
      *(undefined4 *)(iVar13 + 0x14 + iVar12 * 0x1c) = 0;
      _prof = 1;
      pvVar3 = (void *)_muzyka;
      _play_sample(pvVar3,0xff,0x80,1000,-1);
    }
    iVar12 = _keyb;
    if (((iVar12 == 0x11) && (iVar12 = _sam, iVar12 == 1)) && (iVar12 = _wyc, iVar12 == 0)) {
      _wyc = 1;
    }
    iVar12 = _keyb;
    if ((iVar12 == 0x39) && (iVar12 = _tak, iVar12 == 2)) {
      iVar12 = _etap;
      if (iVar12 == 2) {
        iVar12 = _infor;
        if (iVar12 < 2) {
          _infor = 1;
          iVar12 = _limu;
          iVar13 = _object;
          uVar1 = __lim;
          *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
          _setmode__Fs(3);
          _textcolor(0xe);
          _cprintf("Misja 2\n");
          _printf("\n");
          _printf("Karol J. Wojtyla\n");
          _printf("po dokonaniu gwaltu probuje uciec  \n");
          _printf("ale cos mu sie pojebalo. \n");
          _printf("Zgubil droge i zapierdala wokol miasta jak szalony \n");
          _printf("w swoim Papamobile - bialym Passacie TDI w gazie rocznik 1999. \n");
          _printf("Musisz go rozjebac zanim ucieknie, elo\n");
          _textcolor(0xf);
          _cprintf("\n<SPACJA>     ");
          pvVar3 = (void *)_the_sample;
          _stop_sample(pvVar3);
          pvVar3 = (void *)_gun_fire;
          _stop_sample(pvVar3);
          _load_sample("dane/wav/gadka7.wav");
          _the_sample = spl_19;
          iVar13 = _pitch;
          iVar12 = _pan;
          _play_sample(spl_19,0xff,iVar12,iVar13,0);
          pvVar3 = (void *)_muzyka;
          _stop_sample(pvVar3);
          _keyb = 1;
          do {
            iVar12 = _keyb;
          } while (iVar12 != 0x39);
          pvVar3 = (void *)_the_sample;
          _stop_sample(pvVar3);
          _fopen("dane/pal.dat","rb");
          _fread(&_Palette,0x300,1,f_11);
          _setmode__Fs(0x13);
          _set_pal__FPA3_Uci(&_Palette,local_38);
          iVar13 = _pitch;
          iVar12 = _pan;
          pvVar3 = (void *)_muzyka;
          _play_sample(pvVar3,0xff,iVar12,iVar13,-1);
        }
        goto LAB_00005108;
      }
    }
    else {
LAB_00005108:
      iVar12 = _etap;
      if ((iVar12 == 2) && (iVar12 = _infor, iVar12 == 2)) {
        _infor = 3;
        puVar4 = (uchar *)__lim;
        _load_pcx__FPcPUcs("dane/pal1.pcx",puVar4,0x80);
        puVar4 = (uchar *)__lim1;
        _load_pcx__FPcPUcs("dane/pal2.pcx",puVar4,0x80);
        puVar4 = (uchar *)__lim2;
        _load_pcx__FPcPUcs("dane/pal3.pcx",puVar4,0x80);
        _setmode__Fs(3);
        _textcolor(0xe);
        _cprintf("Misja 2\n");
        _printf("\n");
        _printf("Wojtyla spierdolil ale Papamobile tak\n");
        _printf("bardzo rozjebane. Idz po spychacz i\n");
        _printf("rozpierdol je do konca. \n");
        _textcolor(0xf);
        _cprintf("\n<SPACJA>     ");
        pvVar3 = (void *)_the_sample;
        _stop_sample(pvVar3);
        pvVar3 = (void *)_gun_fire;
        _stop_sample(pvVar3);
        _load_sample("dane/wav/gadka8.wav");
        _the_sample = spl_20;
        iVar13 = _pitch;
        iVar12 = _pan;
        _play_sample(spl_20,0xff,iVar12,iVar13,0);
        pvVar3 = (void *)_muzyka;
        _stop_sample(pvVar3);
        _keyb = 1;
        do {
          iVar12 = _keyb;
        } while (iVar12 != 0x39);
        pvVar3 = (void *)_the_sample;
        _stop_sample(pvVar3);
        _fopen("dane/pal.dat","rb");
        _fread(&_Palette,0x300,1,f_12);
        _setmode__Fs(0x13);
        _set_pal__FPA3_Uci(&_Palette,local_38);
        iVar13 = _pitch;
        iVar12 = _pan;
        pvVar3 = (void *)_muzyka;
        _play_sample(pvVar3,0xff,iVar12,iVar13,-1);
      }
    }
    iVar12 = _keyb;
    if ((((iVar12 == 0x39) && (iVar12 = _tak, iVar12 == 2)) && (iVar12 = _etap, iVar12 == 4)) &&
       (iVar12 = _texty, iVar12 == 0)) {
      iVar12 = _bobo;
      if (iVar12 == 0) {
        iVar12 = _boba;
        iVar13 = _object;
        uVar1 = __men;
        *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        pvVar3 = (void *)_muzyka;
        _stop_sample(pvVar3);
        pvVar3 = (void *)_the_sample;
        _stop_sample(pvVar3);
        pvVar3 = (void *)_gun_fire;
        _stop_sample(pvVar3);
        pvVar3 = (void *)_moto;
        _stop_sample(pvVar3);
        _setmode__Fs(3);
        _textcolor(0xe);
        _cprintf("Misja 4\n");
        _printf("\n");
        _printf("Bialkov przezyl poprzedni   \n");
        _printf("zamach! Przejedz skurwysyna walcem.\n");
        _textcolor(0xf);
        _cprintf("\n<SPACJA>     ");
        _load_sample("dane/wav/gadka15.wav");
        _the_sample = spl_21;
        iVar13 = _pitch;
        iVar12 = _pan;
        _play_sample(spl_21,0xff,iVar12,iVar13,0);
        _keyb = 1;
        do {
          iVar12 = _keyb;
        } while (iVar12 != 0x39);
        pvVar3 = (void *)_the_sample;
        _stop_sample(pvVar3);
        _fopen("dane/pal.dat","rb");
        _fread(&_Palette,0x300,1,f_13);
        _setmode__Fs(0x13);
        _set_pal__FPA3_Uci(&_Palette,local_38);
        _bobo = 1;
        pvVar3 = (void *)_muzyka;
        _play_sample(pvVar3,0xff,0x80,1000,-1);
      }
      _tak = 0;
      _psych = 0;
      _sam = 3;
      _load_sample("dane/wav/k2.wav");
      _moto = extraout_EAX_13;
      puVar4 = (uchar *)__fire_ball;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)__exp;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)DAT_0005d258;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)DAT_0005d25c;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)__wycie;
      _load_pcx__FPcPUcs("dane/komin.pcx",puVar4,0x8c);
      puVar4 = (uchar *)__maska;
      _load_pcx__FPcPUcs("dane/wal1.pcx",puVar4,0x140);
      puVar4 = (uchar *)__maska1;
      _load_pcx__FPcPUcs("dane/wal2.pcx",puVar4,0x140);
      puVar4 = (uchar *)__maska2;
      _load_pcx__FPcPUcs("dane/wal3.pcx",puVar4,0x140);
    }
    iVar12 = _keyb;
    if (((iVar12 == 0x39) && (iVar12 = _tak, iVar12 == 2)) &&
       ((iVar12 = _etap, iVar12 == 7 && (iVar12 = _texty, iVar12 == 0)))) {
      pvVar3 = (void *)_muzyka;
      _stop_sample(pvVar3);
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
      pvVar3 = (void *)_gun_fire;
      _stop_sample(pvVar3);
      pvVar3 = (void *)_moto;
      _stop_sample(pvVar3);
      _setmode__Fs(3);
      _textcolor(0xe);
      _cprintf("Misja 7\n");
      _printf("\n");
      _printf("Wojtyla ukrywa sie w koszach\n");
      _printf("za budynkiem policji!  \n");
      _textcolor(0xf);
      _cprintf("\n<SPACJA>     ");
      _load_sample("dane/wav/gadka20.wav");
      _the_sample = spl_22;
      iVar13 = _pitch;
      iVar12 = _pan;
      _play_sample(spl_22,0xff,iVar12,iVar13,0);
      _keyb = 1;
      do {
        iVar12 = _keyb;
      } while (iVar12 != 0x39);
      pvVar3 = (void *)_the_sample;
      _stop_sample(pvVar3);
      _fopen("dane/pal.dat","rb");
      _fread(&_Palette,0x300,1,f_14);
      _setmode__Fs(0x13);
      _set_pal__FPA3_Uci(&_Palette,local_38);
      pvVar3 = (void *)_muzyka;
      _play_sample(pvVar3,0xff,0x80,1000,-1);
      _tak = 0;
      _sam = 3;
      _load_sample("dane/wav/k2.wav");
      _moto = extraout_EAX_14;
      puVar4 = (uchar *)__fire_ball;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)__exp;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)DAT_0005d258;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)DAT_0005d25c;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)__wycie;
      _load_pcx__FPcPUcs("dane/komin.pcx",puVar4,0x8c);
      puVar4 = (uchar *)__maska;
      _load_pcx__FPcPUcs("dane/tank.pcx",puVar4,0x140);
      puVar4 = (uchar *)__maska1;
      _load_pcx__FPcPUcs("dane/tank1.pcx",puVar4,0x140);
      puVar4 = (uchar *)__maska2;
      _load_pcx__FPcPUcs("dane/wal3.pcx",puVar4,0x140);
    }
    iVar12 = _keyb;
    if (((iVar12 == 0x39) && (iVar12 = _tak, iVar12 == 2)) &&
       ((iVar12 = _etap, iVar12 == 2 && (iVar12 = _infor, iVar12 == 3)))) {
      _tak = 0;
      _sam = 2;
      _load_sample("dane/wav/k2.wav");
      _moto = extraout_EAX_15;
      puVar4 = (uchar *)__fire_ball;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)__exp;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)DAT_0005d258;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)DAT_0005d25c;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)__wycie;
      _load_pcx__FPcPUcs("dane/komin.pcx",puVar4,0x8c);
      puVar4 = (uchar *)__maska;
      _load_pcx__FPcPUcs("dane/bul1.pcx",puVar4,0x140);
      puVar4 = (uchar *)__maska1;
      _load_pcx__FPcPUcs("dane/bul2.pcx",puVar4,0x32);
      puVar4 = (uchar *)__maska2;
      _load_pcx__FPcPUcs("dane/bul3.pcx",puVar4,0x32);
    }
    iVar12 = _keyb;
    if (((iVar12 == 0x39) && (iVar12 = _tak, iVar12 == 2)) && (iVar12 = _etap, iVar12 == 6)) {
      _tak = 0;
      _sam = 4;
      _view_angle = 0x578;
      _load_sample("dane/wav/k2.wav");
      _moto = extraout_EAX_16;
      puVar4 = (uchar *)__fire_ball;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)__exp;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)DAT_0005d258;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)DAT_0005d25c;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)__wycie;
      _load_pcx__FPcPUcs("dane/desto.pcx",puVar4,100);
      puVar4 = (uchar *)__maska;
      _load_pcx__FPcPUcs("dane/bul1.pcx",puVar4,0x140);
      puVar4 = (uchar *)__maska1;
      _load_pcx__FPcPUcs("dane/bul2.pcx",puVar4,0x32);
      puVar4 = (uchar *)__maska2;
      _load_pcx__FPcPUcs("dane/bul3.pcx",puVar4,0x32);
    }
    iVar12 = _keyb;
    if ((iVar12 == 0x39) && (iVar12 = _tak, iVar12 == 1)) {
      _tak = 0;
      _sam = 1;
      _load_sample("dane/wav/silnik.wav");
      _moto = extraout_EAX_17;
      puVar4 = (uchar *)__fire_ball;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)__exp;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)DAT_0005d258;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)DAT_0005d25c;
      _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      puVar4 = (uchar *)__wycie;
      _load_pcx__FPcPUcs("dane/wyc.pcx",puVar4,0x8c);
      puVar4 = (uchar *)__maska;
      _load_pcx__FPcPUcs("dane/maska1.pcx",puVar4,0x140);
      puVar4 = (uchar *)__maska1;
      _load_pcx__FPcPUcs("dane/maska2.pcx",puVar4,0x140);
      puVar4 = (uchar *)__maska2;
      _load_pcx__FPcPUcs("dane/maska3.pcx",puVar4,0x140);
    }
    _tak = 0;
    iVar12 = _sam;
    if ((0 < iVar12) && (iVar12 = _rara, iVar12 == 0)) {
      _rara = 1;
      Ram0005f8e0 = 0;
      _rach = 0;
      iVar12 = _etap;
      if (0 < iVar12) {
        _load_sample("dane/wav/dubeltow.wav");
        _the_sample = extraout_EAX_18;
        puVar4 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/1.pcx",puVar4,100);
        _bron = 2;
        puVar4 = (uchar *)__fire_ball;
        _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      }
    }
    iVar12 = _sam;
    if (iVar12 == 0) {
      _rara = 0;
      iVar12 = _keyb;
      if ((iVar12 == 2) && (iVar12 = _ani, iVar12 == 0)) {
        Ram0005f8e0 = 0;
        _rach = 0;
        puVar4 = (uchar *)__fire_ball;
        _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
        puVar4 = (uchar *)__exp;
        _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d258;
        _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d25c;
        _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
        iVar12 = _radz;
        if (5 < iVar12) {
          _radz = 0;
        }
        iVar12 = _radz;
        if (iVar12 == 1) {
          uVar1 = _rodz;
          iVar12 = _rodz;
          _rodz = iVar12 + 1;
          uVar1 = _rodz;
          uVar1 = _rodz;
          uVar1 = _rodz;
        }
        iVar12 = _rodz;
        if (iVar12 == 3) {
          _rodz = 1;
        }
        iVar12 = _rodz;
        if (iVar12 == 1) {
          _load_sample("dane/wav/pila.wav");
          _gun_fire = extraout_EAX_19;
          puVar4 = (uchar *)__reka;
          _load_pcx__FPcPUcs("dane/p1.pcx",puVar4,100);
          _bron = 4;
        }
        iVar12 = _rodz;
        if (iVar12 == 2) {
          _load_sample("dane/wav/szum.wav");
          _gun_fire = extraout_EAX_20;
          iVar12 = _kraw;
          if (iVar12 < 2) {
            puVar4 = (uchar *)__reka;
            _load_pcx__FPcPUcs("dane/reka.pcx",puVar4,100);
          }
          iVar12 = _kraw;
          if (1 < iVar12) {
            puVar4 = (uchar *)__reka;
            _load_pcx__FPcPUcs("dane/beka.pcx",puVar4,100);
          }
          _bron = 0;
        }
      }
      iVar12 = _keyb;
      if (((iVar12 == 5) && (iVar12 = _ani, iVar12 == 0)) && (iVar12 = _guns, 2 < iVar12)) {
        Ram0005f8e0 = 0;
        _rach = 0;
        _load_sample("dane/wav/machina.wav");
        _gun_fire = extraout_EAX_21;
        puVar4 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/ma.pcx",puVar4,100);
        _bron = 3;
        puVar4 = (uchar *)__fire_ball;
        _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
        puVar4 = (uchar *)__exp;
        _load_pcx__FPcPUcs("dane/exp1p.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d258;
        _load_pcx__FPcPUcs("dane/exp2p.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d25c;
        _load_pcx__FPcPUcs("dane/exp3p.pcx",puVar4,0x80);
      }
      iVar12 = _keyb;
      if (((iVar12 == 3) && (iVar12 = _ani, iVar12 == 0)) && (iVar12 = _guns, 0 < iVar12)) {
        Ram0005f8e0 = 0;
        _rach = 0;
        _load_sample("dane/wav/strzal.wav");
        _gun_fire = extraout_EAX_22;
        puVar4 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/pis.pcx",puVar4,100);
        _bron = 1;
        puVar4 = (uchar *)__fire_ball;
        _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
        puVar4 = (uchar *)__exp;
        _load_pcx__FPcPUcs("dane/exp1p.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d258;
        _load_pcx__FPcPUcs("dane/exp2p.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d25c;
        _load_pcx__FPcPUcs("dane/exp3p.pcx",puVar4,0x80);
      }
      iVar12 = _keyb;
      if (((iVar12 == 6) && (iVar12 = _ani, iVar12 == 0)) && (iVar12 = _gunes, 0 < iVar12)) {
        Ram0005f8e0 = 0;
        _rach = 0;
        _load_sample("dane/wav/fire.wav");
        _the_sample = extraout_EAX_23;
        _bron = 5;
        puVar4 = (uchar *)__reka1;
        _load_pcx__FPcPUcs("dane/fire2.pcx",puVar4,100);
        puVar4 = (uchar *)__reka2;
        _load_pcx__FPcPUcs("dane/fire1.pcx",puVar4,100);
        puVar4 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/fire1.pcx",puVar4,100);
        puVar4 = (uchar *)__fire_ball;
        _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
        puVar4 = (uchar *)__exp;
        _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d258;
        _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d25c;
        _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
      }
      iVar12 = _keyb;
      if (((iVar12 == 7) && (iVar12 = _ani, iVar12 == 0)) && (iVar12 = _gunes, 1 < iVar12)) {
        Ram0005f8e0 = 0;
        _rach = 0;
        _load_sample("dane/wav/firebazo.wav");
        _gun_fire = extraout_EAX_24;
        puVar4 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/bazook.pcx",puVar4,100);
        puVar4 = (uchar *)__fire_ball;
        _load_pcx__FPcPUcs("dane/rakieta.pcx",puVar4,0x80);
        puVar4 = (uchar *)__exp;
        _load_pcx__FPcPUcs("dane/exp1b.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d258;
        _load_pcx__FPcPUcs("dane/exp2b.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d25c;
        _load_pcx__FPcPUcs("dane/exp3b.pcx",puVar4,0x80);
        _bron = 6;
      }
      iVar12 = _keyb;
      if (((iVar12 == 4) && (iVar12 = _ani, iVar12 == 0)) && (iVar12 = _guns, 1 < iVar12)) {
        Ram0005f8e0 = 0;
        _rach = 0;
        _load_sample("dane/wav/dubeltow.wav");
        _the_sample = extraout_EAX_25;
        puVar4 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/1.pcx",puVar4,100);
        _bron = 2;
        puVar4 = (uchar *)__fire_ball;
        _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
        puVar4 = (uchar *)__exp;
        _load_pcx__FPcPUcs("dane/exp1.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d258;
        _load_pcx__FPcPUcs("dane/exp2.pcx",puVar4,0x80);
        puVar4 = (uchar *)DAT_0005d25c;
        _load_pcx__FPcPUcs("dane/exp3.pcx",puVar4,0x80);
      }
      _tak = 0;
      iVar12 = _lava;
      if (iVar12 == 1) {
        iVar12 = _ani;
        if ((iVar12 == 0) && (iVar12 = _etap, 4 < iVar12)) {
          _keyb = 0x39;
          _lava = 0;
          iVar12 = _gunes;
          _gunes = iVar12 + 1;
          if (iVar12 + 1 == 1) {
            puVar4 = (uchar *)__reka1;
            _load_pcx__FPcPUcs("dane/fire2.pcx",puVar4,100);
            puVar4 = (uchar *)__reka2;
            _load_pcx__FPcPUcs("dane/fire1.pcx",puVar4,100);
            puVar4 = (uchar *)__reka;
            _load_pcx__FPcPUcs("dane/fire1.pcx",puVar4,100);
            puVar4 = (uchar *)__exp;
            _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
            puVar4 = (uchar *)DAT_0005d258;
            _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
            puVar4 = (uchar *)DAT_0005d25c;
            _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
            _bron = 5;
          }
          iVar12 = _gunes;
          if (iVar12 == 2) {
            puVar4 = (uchar *)__reka;
            _load_pcx__FPcPUcs("dane/bazook.pcx",puVar4,100);
            puVar4 = (uchar *)__fire_ball;
            _load_pcx__FPcPUcs("dane/rakieta.pcx",puVar4,0x80);
            puVar4 = (uchar *)__exp;
            _load_pcx__FPcPUcs("dane/exp1b.pcx",puVar4,0x80);
            puVar4 = (uchar *)DAT_0005d258;
            _load_pcx__FPcPUcs("dane/exp2b.pcx",puVar4,0x80);
            puVar4 = (uchar *)DAT_0005d25c;
            _load_pcx__FPcPUcs("dane/exp3b.pcx",puVar4,0x80);
            _bron = 6;
            pvVar3 = (void *)_muzyka;
            _stop_sample(pvVar3);
            pvVar3 = (void *)_the_sample;
            _stop_sample(pvVar3);
            pvVar3 = (void *)_gun_fire;
            _stop_sample(pvVar3);
            pvVar3 = (void *)_moto;
            _stop_sample(pvVar3);
            _setmode__Fs(3);
            _textcolor(0xe);
            _cprintf("Misja 5\n");
            _printf("\n");
            _printf("Karol J. Wojtyla\n");
            _printf("kupil poloneza caro pick-up do porywania\n");
            _printf("dzieci. Ukradnij go i wysadz w powietrze.    \n");
            _textcolor(0xf);
            _cprintf("\n<SPACJA>     ");
            DAT_0005fc78 = 0xffffffff;
            iVar12 = _fan;
            iVar13 = _object;
            uVar1 = __car;
            *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
            *(undefined4 *)(iVar13 + 0x14 + iVar12 * 0x1c) = 0;
            iVar12 = _last;
            uVar1 = _last;
            uVar1 = _last;
            iVar13 = _last;
            iVar14 = _last1;
            *(undefined4 *)(&_world + (iVar12 * 0x20 - iVar13) * 4 + iVar14 * 4) = 0xfffffff6;
            _stora = 1;
            _load_sample("dane/wav/gadka17.wav");
            _the_sample = spl_23;
            iVar13 = _pitch;
            iVar12 = _pan;
            _play_sample(spl_23,0xff,iVar12,iVar13,0);
            _keyb = 1;
            iVar12 = _keyb;
            while (iVar12 != 0x39) {
              iVar12 = _keyb;
            }
            pvVar3 = (void *)_the_sample;
            _stop_sample(pvVar3);
            _fopen("dane/pal.dat","rb");
            _fread(&_Palette,0x300,1,f_15);
            _setmode__Fs(0x13);
            _set_pal__FPA3_Uci(&_Palette,local_38);
            pvVar3 = (void *)_muzyka;
            _play_sample(pvVar3,0xff,0x80,1000,-1);
          }
        }
        iVar12 = _lava;
        if (iVar12 == 1) {
          iVar12 = _ani;
          if ((iVar12 == 0) && (iVar12 = _etap, iVar12 == 3)) {
            _keyb = 0x39;
            _lava = 0;
            iVar12 = _mina;
            _mina = iVar12 + 1;
            if (iVar12 + 1 == 1) {
              puVar4 = (uchar *)_licz;
              _load_pcx__FPcPUcs("dane/1l.pcx",puVar4,0x46);
            }
            iVar12 = _mina;
            if (iVar12 == 2) {
              puVar4 = (uchar *)_licz;
              _load_pcx__FPcPUcs("dane/2l.pcx",puVar4,0x46);
            }
            iVar12 = _mina;
            if (iVar12 == 3) {
              puVar4 = (uchar *)_licz;
              _load_pcx__FPcPUcs("dane/3l.pcx",puVar4,0x46);
            }
            iVar12 = _mina;
            if (iVar12 == 4) {
              puVar4 = (uchar *)_licz;
              _load_pcx__FPcPUcs("dane/4l.pcx",puVar4,0x46);
            }
          }
          iVar12 = _lava;
          if (((iVar12 == 1) && (iVar12 = _ani, iVar12 == 0)) && (iVar12 = _etap, iVar12 == 0)) {
            _keyb = 0x39;
            iVar12 = _guns;
            _guns = iVar12 + 1;
            _lava = 0;
            if (iVar12 + 1 == 3) {
              pvVar3 = (void *)_muzyka;
              _stop_sample(pvVar3);
              _setmode__Fs(3);
              _textcolor(0xe);
              _cprintf("Misja 1\n");
              _printf("\n");
              _printf("Zlecenie dostaniesz przy takim duzym \n");
              _printf("spychaczu. Boje sie go. Szybko, bo dzieciom dupy pekna! \n");
              _textcolor(0xf);
              _cprintf("\n<SPACJA>     ");
              pvVar3 = (void *)_the_sample;
              _stop_sample(pvVar3);
              _load_sample("dane/wav/gadka2.wav");
              _the_sample = spl_24;
              iVar13 = _pitch;
              iVar12 = _pan;
              _play_sample(spl_24,0xff,iVar12,iVar13,0);
              _keyb = 1;
              do {
                iVar12 = _keyb;
              } while (iVar12 != 0x39);
              pvVar3 = (void *)_the_sample;
              _stop_sample(pvVar3);
              _fopen("dane/pal.dat","rb");
              _fread(&_Palette,0x300,1,f_16);
              _setmode__Fs(0x13);
              _set_pal__FPA3_Uci(&_Palette,local_38);
              pvVar3 = (void *)_muzyka;
              _play_sample(pvVar3,0xff,0x80,1000,-1);
              _load_sample("dane/wav/machina.wav");
              _gun_fire = extraout_EAX_26;
              puVar4 = (uchar *)__reka;
              _load_pcx__FPcPUcs("dane/ma.pcx",puVar4,100);
              _bron = 3;
              puVar4 = (uchar *)__fire_ball;
              _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
              puVar4 = (uchar *)__exp;
              _load_pcx__FPcPUcs("dane/exp1p.pcx",puVar4,0x80);
              puVar4 = (uchar *)DAT_0005d258;
              _load_pcx__FPcPUcs("dane/exp2p.pcx",puVar4,0x80);
              puVar4 = (uchar *)DAT_0005d25c;
              _load_pcx__FPcPUcs("dane/exp3p.pcx",puVar4,0x80);
            }
            iVar12 = _guns;
            if (iVar12 == 1) {
              _load_sample("dane/wav/strzal.wav");
              _gun_fire = extraout_EAX_27;
              puVar4 = (uchar *)__reka;
              _load_pcx__FPcPUcs("dane/pis.pcx",puVar4,100);
              _bron = 1;
              puVar4 = (uchar *)__fire_ball;
              _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
              puVar4 = (uchar *)__exp;
              _load_pcx__FPcPUcs("dane/exp1p.pcx",puVar4,0x80);
              puVar4 = (uchar *)DAT_0005d258;
              _load_pcx__FPcPUcs("dane/exp2p.pcx",puVar4,0x80);
              puVar4 = (uchar *)DAT_0005d25c;
              _load_pcx__FPcPUcs("dane/exp3p.pcx",puVar4,0x80);
            }
            iVar12 = _guns;
            if (iVar12 == 2) {
              _load_sample("dane/wav/dubeltow.wav");
              _gun_fire = extraout_EAX_28;
              puVar4 = (uchar *)__reka;
              _load_pcx__FPcPUcs("dane/1.pcx",puVar4,100);
              _bron = 2;
              puVar4 = (uchar *)__fire_ball;
              _load_pcx__FPcPUcs("dane/fireball.pcx",puVar4,0x80);
              puVar4 = (uchar *)__exp;
              _load_pcx__FPcPUcs("dane/exp1.pcx",puVar4,0x80);
              puVar4 = (uchar *)DAT_0005d258;
              _load_pcx__FPcPUcs("dane/exp2.pcx",puVar4,0x80);
              puVar4 = (uchar *)DAT_0005d25c;
              _load_pcx__FPcPUcs("dane/exp3.pcx",puVar4,0x80);
            }
          }
        }
      }
    }
    iVar12 = _keyb;
    if ((iVar12 != 0x57) || (bVar11)) {
      iVar12 = _keyb;
      if (iVar12 == 0xd7) {
        bVar11 = false;
      }
    }
    else {
      if (local_38 == 0) {
        local_38 = 5;
      }
      else if (local_38 == 5) {
        local_38 = 10;
      }
      else {
        local_38 = 0;
      }
      if (10 < local_38) {
        local_38 = 0;
      }
      _fopen("dane/pal.dat","rb");
      _fread(&_Palette,0x300,1,f_17);
      _set_pal__FPA3_Uci(&_Palette,local_38);
      bVar11 = true;
    }
    dVar2 = _DAT_000025b0;
    dVar19 = _DAT_000025a8;
    iVar12 = _sam;
    if (iVar12 == 0) {
      uVar17 = _keystate;
      if ((uVar17 & 4) == 0) {
        uVar17 = _keystate;
        if ((uVar17 & 8) == 0) {
          dVar18 = _DAT_00002568 * local_58;
        }
        else {
          dVar18 = _DAT_00002558;
          if ((byte)(_DAT_00002558 < local_58 |
                     (byte)((ushort)((ushort)(NAN(_DAT_00002558) || NAN(local_58)) << 10) >> 8) |
                    (byte)((ushort)((ushort)(_DAT_00002558 == local_58) << 0xe) >> 8)) != 1) {
            if ((byte)(_DAT_00002560 < local_58 |
                       (byte)((ushort)((ushort)(NAN(_DAT_00002560) || NAN(local_58)) << 10) >> 8) |
                      (byte)((ushort)((ushort)(_DAT_00002560 == local_58) << 0xe) >> 8)) == 1)
            goto LAB_000067dd;
            goto LAB_000067f8;
          }
        }
LAB_000067f5:
        local_58 = dVar18;
      }
      else {
        dVar18 = _DAT_00002548;
        if (local_58 < _DAT_00002548) goto LAB_000067f5;
        if (local_58 < _DAT_00002550) {
LAB_000067dd:
          dVar18 = local_58 + local_58;
          goto LAB_000067f5;
        }
      }
LAB_000067f8:
      uVar17 = _keystate;
      dVar18 = _DAT_00002570;
      if ((uVar17 & 1) == 0) {
        uVar17 = _keystate;
        if ((uVar17 & 2) == 0) {
          dVar18 = _DAT_00002578;
        }
        else {
          dVar5 = _DAT_00002548;
          if (local_50 < _DAT_00002548) goto LAB_00006885;
          if (_DAT_00002550 <= local_50) goto LAB_00006888;
        }
LAB_00006882:
        dVar5 = dVar18 * local_50;
      }
      else {
        dVar5 = _DAT_00002558;
        if ((byte)(_DAT_00002558 < local_50 |
                   (byte)((ushort)((ushort)(NAN(_DAT_00002558) || NAN(local_50)) << 10) >> 8) |
                  (byte)((ushort)((ushort)(_DAT_00002558 == local_50) << 0xe) >> 8)) != 1) {
          if ((byte)(_DAT_00002560 < local_50 |
                     (byte)((ushort)((ushort)(NAN(_DAT_00002560) || NAN(local_50)) << 10) >> 8) |
                    (byte)((ushort)((ushort)(_DAT_00002560 == local_50) << 0xe) >> 8)) == 1)
          goto LAB_00006882;
          goto LAB_00006888;
        }
      }
LAB_00006885:
      local_50 = dVar5;
    }
LAB_00006888:
    iVar12 = _sam;
    if (0 < iVar12) {
      uVar17 = _keystate;
      if ((uVar17 & 4) == 0) {
        uVar17 = _keystate;
        if ((uVar17 & 8) == 0) {
          dVar18 = _DAT_00002568 * local_58;
        }
        else {
          dVar18 = _DAT_00002558;
          if ((byte)(_DAT_00002558 < local_58 |
                     (byte)((ushort)((ushort)(NAN(_DAT_00002558) || NAN(local_58)) << 10) >> 8) |
                    (byte)((ushort)((ushort)(_DAT_00002558 == local_58) << 0xe) >> 8)) != 1) {
            if ((byte)(_DAT_00002560 < local_58 |
                       (byte)((ushort)((ushort)(NAN(_DAT_00002560) || NAN(local_58)) << 10) >> 8) |
                      (byte)((ushort)((ushort)(_DAT_00002560 == local_58) << 0xe) >> 8)) == 1)
            goto LAB_000068fd;
            goto LAB_00006918;
          }
        }
LAB_00006915:
        local_58 = dVar18;
      }
      else {
        dVar18 = _DAT_00002548;
        if (local_58 < _DAT_00002548) goto LAB_00006915;
        if (local_58 < _DAT_00002550) {
LAB_000068fd:
          dVar18 = local_58 + local_58;
          goto LAB_00006915;
        }
      }
LAB_00006918:
      uVar17 = _keystate;
      dVar18 = _DAT_00002570;
      if ((uVar17 & 1) == 0) {
        uVar17 = _keystate;
        if ((uVar17 & 2) == 0) {
          dVar18 = _DAT_00002578;
        }
        else {
          dVar5 = _DAT_00002548;
          if (local_50 < _DAT_00002548) goto LAB_000069a5;
          if (_DAT_00002550 <= local_50) goto LAB_000069a8;
        }
LAB_000069a2:
        dVar5 = dVar18 * local_50;
      }
      else {
        dVar5 = _DAT_00002558;
        if ((byte)(_DAT_00002558 < local_50 |
                   (byte)((ushort)((ushort)(NAN(_DAT_00002558) || NAN(local_50)) << 10) >> 8) |
                  (byte)((ushort)((ushort)(_DAT_00002558 == local_50) << 0xe) >> 8)) != 1) {
          if ((byte)(_DAT_00002560 < local_50 |
                     (byte)((ushort)((ushort)(NAN(_DAT_00002560) || NAN(local_50)) << 10) >> 8) |
                    (byte)((ushort)((ushort)(_DAT_00002560 == local_50) << 0xe) >> 8)) == 1)
          goto LAB_000069a2;
          goto LAB_000069a8;
        }
      }
LAB_000069a5:
      local_50 = dVar5;
    }
LAB_000069a8:
    Ram0005f5f8 = local_50 / _DAT_00002540;
    Ram0005f5f0 = local_50 / _DAT_00002540;
    iVar12 = _sam;
    if (0 < iVar12) {
      if ((byte)(_DAT_00002540 < local_50 |
                 (byte)((ushort)((ushort)(NAN(_DAT_00002540) || NAN(local_50)) << 10) >> 8) |
                (byte)((ushort)((ushort)(_DAT_00002540 == local_50) << 0xe) >> 8)) == 1) {
        uVar1 = _sep;
        uVar1 = _sep;
        iVar12 = _sep;
        _sep = iVar12 + 5;
        uVar1 = _sep;
        uVar1 = _sep;
        uVar1 = _sep;
      }
      if (local_50 < _DAT_00002540) {
        uVar1 = _sep;
        uVar1 = _sep;
        iVar12 = _sep;
        _sep = iVar12 + -0x28;
        uVar1 = _sep;
        uVar1 = _sep;
        uVar1 = _sep;
      }
      iVar12 = _sep;
      if (1000 < iVar12) {
        _sep = 1000;
      }
      iVar12 = _sep;
      if (iVar12 < 0) {
        _sep = 0;
      }
    }
    iVar12 = _sam;
    if (iVar12 == 1) {
      iVar12 = _etap;
      if (iVar12 == 6) {
        dVar18 = _DAT_00002580 - local_50;
        if ((byte)((byte)((ushort)((ushort)(NAN(_DAT_00002588) || NAN(dVar18)) << 10) >> 8) |
                  (byte)((ushort)((ushort)(_DAT_00002588 == dVar18) << 0xe) >> 8)) == 0x40) {
          dVar18 = _DAT_00002590;
        }
        if (_DAT_00002588 < local_50) {
          iVar12 = _view_angle;
          _view_angle = (int)ROUND((double)iVar12 -
                                   _DAT_00002598 * ((double)(int)ROUND(local_58) / dVar18));
        }
        if (local_50 < _DAT_000025a0) {
          local_50 = _DAT_000025a0;
        }
        if ((byte)(local_50 < _DAT_00002588 |
                   (byte)((ushort)((ushort)(NAN(local_50) || NAN(_DAT_00002588)) << 10) >> 8) |
                  (byte)((ushort)((ushort)(local_50 == _DAT_00002588) << 0xe) >> 8)) == 1) {
          uVar1 = _view_angle;
          uVar1 = _view_angle;
          iVar12 = _view_angle;
          _view_angle = iVar12 - (int)ROUND(local_58) / 2;
          uVar1 = _view_angle;
          uVar1 = _view_angle;
          uVar1 = _view_angle;
        }
        goto LAB_00006b1c;
      }
LAB_00006b29:
      iVar12 = _sam;
      if (0 < iVar12) {
        iVar12 = _etap;
        if (iVar12 != 7) {
          dVar18 = _DAT_00002580 - local_50;
          if ((byte)((byte)((ushort)((ushort)(NAN(_DAT_00002588) || NAN(dVar18)) << 10) >> 8) |
                    (byte)((ushort)((ushort)(_DAT_00002588 == dVar18) << 0xe) >> 8)) == 0x40) {
            dVar18 = _DAT_00002590;
          }
          if (_DAT_00002588 < local_50) {
            iVar12 = _view_angle;
            _view_angle = (int)ROUND((double)iVar12 -
                                     _DAT_00002598 * ((double)(int)ROUND(local_58) / dVar18));
          }
          if (local_50 < _DAT_000025a0) {
            local_50 = _DAT_000025a0;
          }
          if ((byte)(local_50 < _DAT_00002588 |
                     (byte)((ushort)((ushort)(NAN(local_50) || NAN(_DAT_00002588)) << 10) >> 8) |
                    (byte)((ushort)((ushort)(local_50 == _DAT_00002588) << 0xe) >> 8)) == 1) {
            uVar1 = _view_angle;
            uVar1 = _view_angle;
            iVar12 = _view_angle;
            _view_angle = iVar12 - (int)ROUND(local_58) / 2;
            uVar1 = _view_angle;
            uVar1 = _view_angle;
            uVar1 = _view_angle;
          }
        }
        iVar12 = _sam;
        if ((0 < iVar12) && (iVar12 = _etap, iVar12 == 7)) {
          dVar18 = _DAT_00002580 - local_50;
          if ((byte)((byte)((ushort)((ushort)(NAN(_DAT_00002588) || NAN(dVar18)) << 10) >> 8) |
                    (byte)((ushort)((ushort)(_DAT_00002588 == dVar18) << 0xe) >> 8)) == 0x40) {
            dVar18 = _DAT_00002590;
          }
          if (_DAT_00002588 < local_50) {
            iVar12 = _view_angle;
            _view_angle = (int)ROUND((double)iVar12 - (double)(int)ROUND(local_58) / dVar18);
          }
          if (local_50 < _DAT_000025a0) {
            local_50 = _DAT_000025a0;
          }
          if ((byte)(local_50 < _DAT_00002588 |
                     (byte)((ushort)((ushort)(NAN(local_50) || NAN(_DAT_00002588)) << 10) >> 8) |
                    (byte)((ushort)((ushort)(local_50 == _DAT_00002588) << 0xe) >> 8)) == 1) {
            iVar12 = (int)ROUND(local_58);
            if (iVar12 < 0) {
              iVar12 = iVar12 + 3;
            }
            uVar1 = _view_angle;
            uVar1 = _view_angle;
            iVar13 = _view_angle;
            _view_angle = iVar13 - (iVar12 >> 2);
            uVar1 = _view_angle;
            uVar1 = _view_angle;
            uVar1 = _view_angle;
          }
        }
      }
    }
    else {
LAB_00006b1c:
      iVar12 = _etap;
      if (iVar12 != 6) goto LAB_00006b29;
    }
    iVar12 = _sam;
    if (iVar12 == 0) {
      uVar1 = _view_angle;
      uVar1 = _view_angle;
      iVar13 = _view_angle;
      _view_angle = iVar13 - (int)ROUND(local_58) / 2;
      uVar1 = _view_angle;
      uVar1 = _view_angle;
      uVar1 = _view_angle;
    }
    if (iVar12 == 4) {
      uVar1 = _view_angle;
      uVar1 = _view_angle;
      iVar12 = _view_angle;
      _view_angle = iVar12 - (int)ROUND(local_58) / 2;
      uVar1 = _view_angle;
      uVar1 = _view_angle;
      uVar1 = _view_angle;
    }
    iVar12 = _view_angle;
    if (iVar12 < 0) {
      iVar12 = iVar12 + 0x780;
LAB_00006dba:
      _view_angle = iVar12;
    }
    else if (0x780 < iVar12) {
      iVar12 = iVar12 + -0x780;
      goto LAB_00006dba;
    }
    iVar12 = _sam;
    if (iVar12 == 0) {
      iVar12 = _view_angle;
      local_40 = _cos((_DAT_000025a8 * (double)iVar12) / _DAT_000025b0);
      local_40 = local_40 * local_50;
      iVar12 = _view_angle;
      local_48 = _sin((dVar19 * (double)iVar12) / dVar2);
      local_48 = local_48 * local_50;
    }
    dVar2 = _DAT_000025b0;
    dVar19 = _DAT_000025a8;
    iVar12 = _sam;
    if (iVar12 == 1) {
      iVar12 = _view_angle;
      dVar18 = _cos((_DAT_000025a8 * (double)iVar12) / _DAT_000025b0);
      local_48 = _DAT_000025b8;
      local_40 = dVar18 * local_50 * _DAT_000025b8;
      iVar12 = _view_angle;
      dVar19 = _sin((dVar19 * (double)iVar12) / dVar2);
      local_48 = local_48 * dVar19 * local_50;
    }
    dVar2 = _DAT_000025b0;
    dVar19 = _DAT_000025a8;
    iVar12 = _sam;
    if (iVar12 == 2) {
      iVar12 = _view_angle;
      local_40 = _cos((_DAT_000025a8 * (double)iVar12) / _DAT_000025b0);
      local_40 = local_40 * local_50;
      iVar12 = _view_angle;
      local_48 = _sin((dVar19 * (double)iVar12) / dVar2);
      local_48 = local_48 * local_50;
    }
    dVar2 = _DAT_000025b0;
    dVar19 = _DAT_000025a8;
    iVar12 = _sam;
    if (iVar12 == 3) {
      iVar12 = _view_angle;
      dVar18 = _cos((_DAT_000025a8 * (double)iVar12) / _DAT_000025b0);
      local_48 = _DAT_000025b8;
      local_40 = (dVar18 * local_50) / _DAT_000025b8;
      iVar12 = _view_angle;
      dVar19 = _sin((dVar19 * (double)iVar12) / dVar2);
      local_48 = (dVar19 * local_50) / local_48;
    }
    iVar12 = _view_angle;
    if (((0x640 < iVar12) && (iVar12 = _sam, iVar12 == 4)) &&
       (uVar17 = _keystate, (uVar17 & 8) != 0)) {
      _view_angle = 0x640;
    }
    iVar12 = _view_angle;
    if (iVar12 < 600) {
      iVar12 = _sam;
      if (iVar12 == 4) {
        uVar17 = _keystate;
        if ((uVar17 & 4) != 0) {
          _view_angle = 600;
        }
        goto LAB_00006fa4;
      }
    }
    else {
LAB_00006fa4:
      iVar12 = _sam;
      if (iVar12 == 4) {
        _x = 0xd40;
        _y = 0x240;
      }
    }
    iVar12 = _view_angle;
    Ram0005f908 = iVar12;
    if (((((0x140 < iVar12) && (Ram0005f908 = iVar12 + -0x140, 0x140 < iVar12 + -0x140)) &&
         ((Ram0005f908 = iVar12 + -0x280, 0x140 < iVar12 + -0x280 &&
          ((Ram0005f908 = iVar12 + -0x3c0, 0x140 < iVar12 + -0x3c0 &&
           (Ram0005f908 = iVar12 + -0x500, 0x140 < iVar12 + -0x500)))))) &&
        (Ram0005f908 = iVar12 + -0x640, 0x140 < iVar12 + -0x640)) &&
       (((((Ram0005f908 = iVar12 + -0x780, 0x140 < iVar12 + -0x780 &&
           (Ram0005f908 = iVar12 + -0x8c0, 0x140 < iVar12 + -0x8c0)) &&
          (Ram0005f908 = iVar12 + -0xa00, 0x140 < iVar12 + -0xa00)) &&
         ((Ram0005f908 = iVar12 + -0xb40, 0x140 < iVar12 + -0xb40 &&
          (Ram0005f908 = iVar12 + -0xc80, 0x140 < iVar12 + -0xc80)))) &&
        (Ram0005f908 = iVar12 + -0xdc0, 0x140 < iVar12 + -0xdc0)))) {
      Ram0005f908 = iVar12 + -0xf00;
    }
    iVar12 = _sam;
    if (iVar12 == 1) {
      iVar12 = _last;
      uVar1 = _last;
      uVar1 = _last;
      iVar13 = _last;
      iVar14 = _last1;
      *(undefined4 *)(&_world + (iVar12 * 0x20 - iVar13) * 4 + iVar14 * 4) = 0;
      iVar12 = _fan;
      iVar13 = _object;
      uVar1 = _nic;
      *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
      iVar12 = _odsam;
      _odsam = iVar12 + 1;
      if (2000 < iVar12 + 1) {
        _odsam = 2000;
      }
    }
    iVar12 = _sam;
    if (1 < iVar12) {
      iVar12 = _wlast;
      uVar1 = _wlast;
      uVar1 = _wlast;
      iVar13 = _wlast;
      iVar14 = _wlast1;
      *(undefined4 *)(&_world + (iVar12 * 0x20 - iVar13) * 4 + iVar14 * 4) = 0;
      iVar12 = _wfan;
      iVar13 = _object;
      uVar1 = _nic;
      *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
      iVar12 = _odsam;
      _odsam = iVar12 + 1;
      if (2000 < iVar12 + 1) {
        _odsam = 2000;
      }
    }
    uVar1 = _x;
    uVar1 = _x;
    iVar12 = _x;
    uVar15 = (int)ROUND(local_40) + iVar12;
    _x = uVar15;
    uVar1 = _y;
    uVar1 = _y;
    iVar12 = _y;
    uVar16 = (int)ROUND(local_48) + iVar12;
    _y = uVar16;
    uVar17 = uVar15;
    if ((int)uVar15 < 0) {
      uVar17 = uVar15 + 0x7f;
    }
    unaff_EDI = (int)uVar17 >> 7;
    uVar17 = uVar16;
    if ((int)uVar16 < 0) {
      uVar17 = uVar16 + 0x7f;
    }
    unaff_ESI = (int)uVar17 >> 7;
    uVar15 = uVar15 & 0x7f;
    uVar16 = uVar16 & 0x7f;
    iVar12 = _etap;
    if (iVar12 == 2) {
      iVar12 = _infor;
      if (iVar12 == 4) {
        iVar12 = _limu;
        iVar13 = _object;
        uVar1 = __lim;
        *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
      }
      iVar12 = _infor;
      if (iVar12 == 3) {
        iVar12 = _ruchy;
        _ruchy = iVar12 + 1;
        if (iVar12 + 1 == 1) {
          iVar12 = _limu;
          iVar13 = _object;
          uVar1 = __lim;
          *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        }
        iVar12 = _ruchy;
        if (iVar12 == 3) {
          iVar12 = _limu;
          iVar13 = _object;
          uVar1 = __lim1;
          *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        }
        iVar12 = _ruchy;
        if (iVar12 == 5) {
          iVar12 = _limu;
          iVar13 = _object;
          uVar1 = __lim2;
          *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
          _ruchy = 0xffffffff;
        }
      }
    }
    iVar12 = _infor;
    if (iVar12 == 1) {
      iVar12 = _kira;
      if (iVar12 == 0) {
        dVar2 = (double)unaff_ESI;
        dVar19 = (double)Ram0005f5c8;
        if (dVar19 < dVar2) {
          iVar12 = _limu;
          iVar13 = _object;
          uVar1 = __lim;
          *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        }
        dVar19 = (double)Ram0005f5c8;
        if ((byte)(dVar2 < dVar19 | (byte)((ushort)((ushort)(NAN(dVar2) || NAN(dVar19)) << 10) >> 8)
                  | (byte)((ushort)((ushort)(dVar2 == dVar19) << 0xe) >> 8)) == 1) {
          iVar12 = _limu;
          iVar13 = _object;
          uVar1 = __lim1;
          *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        }
        dVar19 = (double)Ram0005f5c8;
        dVar2 = (double)(unaff_ESI + 2);
        if (((byte)(dVar19 < dVar2 |
                    (byte)((ushort)((ushort)(NAN(dVar19) || NAN(dVar2)) << 10) >> 8) |
                   (byte)((ushort)((ushort)(dVar19 == dVar2) << 0xe) >> 8)) == 1) &&
           ((double)(unaff_ESI + -2) < dVar19)) {
          iVar12 = _limu;
          iVar13 = _object;
          uVar1 = __lim2;
          *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        }
      }
      iVar12 = _kira;
      if (iVar12 == 2) {
        dVar2 = (double)unaff_ESI;
        dVar19 = (double)Ram0005f5c8;
        if (dVar19 < dVar2) {
          iVar12 = _limu;
          iVar13 = _object;
          uVar1 = __lim1;
          *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        }
        dVar19 = (double)Ram0005f5c8;
        if ((byte)(dVar2 < dVar19 | (byte)((ushort)((ushort)(NAN(dVar2) || NAN(dVar19)) << 10) >> 8)
                  | (byte)((ushort)((ushort)(dVar2 == dVar19) << 0xe) >> 8)) == 1) {
          iVar12 = _limu;
          iVar13 = _object;
          uVar1 = __lim;
          *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        }
        dVar19 = (double)Ram0005f5c8;
        dVar2 = (double)(unaff_ESI + 2);
        if (((byte)(dVar19 < dVar2 |
                    (byte)((ushort)((ushort)(NAN(dVar19) || NAN(dVar2)) << 10) >> 8) |
                   (byte)((ushort)((ushort)(dVar19 == dVar2) << 0xe) >> 8)) == 1) &&
           ((double)(unaff_ESI + -2) < dVar19)) {
          iVar12 = _limu;
          iVar13 = _object;
          uVar1 = __lim2;
          *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        }
      }
      iVar12 = _kira;
      if ((iVar12 == 1) || (iVar12 == 3)) {
        iVar12 = _limu;
        iVar13 = _object;
        uVar1 = __lim2;
        *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        dVar19 = (double)Ram0005f5c8;
        dVar2 = (double)(unaff_ESI + 3);
        if (((byte)(dVar19 < dVar2 |
                    (byte)((ushort)((ushort)(NAN(dVar19) || NAN(dVar2)) << 10) >> 8) |
                   (byte)((ushort)((ushort)(dVar19 == dVar2) << 0xe) >> 8)) == 1) &&
           ((double)(unaff_ESI + -3) < dVar19)) {
          uVar1 = __lim;
          *(undefined4 *)(iVar13 + 0x10 + iVar12 * 0x1c) = uVar1;
        }
      }
    }
    iVar12 = _odpr;
    if ((iVar12 < 0x14) && (iVar12 = _fifi, iVar12 < 5)) {
      dVar19 = (double)Ram0005d0bc;
      if (((double)unaff_EDI < dVar19 - _DAT_000025c0) &&
         (dVar2 = (double)Ram0005d0b4,
         (int)(&__polis2)[(int)ROUND(dVar2) + (int)ROUND(dVar19) * 0x1f] < 1)) {
        Ram0005d0bc = dVar19 - _DAT_000025c8;
      }
      dVar19 = (double)Ram0005d0bc;
      dVar2 = dVar19 + _DAT_000025c0;
      dVar18 = (double)unaff_EDI;
      if (((byte)(dVar2 < dVar18 | (byte)((ushort)((ushort)(NAN(dVar2) || NAN(dVar18)) << 10) >> 8)
                 | (byte)((ushort)((ushort)(dVar2 == dVar18) << 0xe) >> 8)) == 1) &&
         (dVar2 = (double)Ram0005d0b4,
         (int)(&DAT_0005d324)[(int)ROUND(dVar2) + (int)ROUND(dVar19) * 0x1f] < 1)) {
        Ram0005d0bc = _DAT_000025c8 + dVar19;
      }
      dVar19 = (double)Ram0005d0b4;
      if (((double)unaff_ESI < dVar19 - _DAT_000025c0) &&
         (dVar2 = (double)Ram0005d0bc,
         (int)(&_n_dead)[(int)ROUND(dVar19) + (int)ROUND(dVar2) * 0x1f] < 1)) {
        Ram0005d0b4 = dVar19 - _DAT_000025c8;
      }
      dVar19 = (double)Ram0005d0b4;
      dVar2 = dVar19 + _DAT_000025c0;
      dVar18 = (double)unaff_ESI;
      if (((byte)(dVar2 < dVar18 | (byte)((ushort)((ushort)(NAN(dVar2) || NAN(dVar18)) << 10) >> 8)
                 | (byte)((ushort)((ushort)(dVar2 == dVar18) << 0xe) >> 8)) == 1) &&
         (dVar2 = (double)Ram0005d0bc,
         *(int *)(&DAT_0005d2ac + (int)ROUND(dVar2) * 0x7c + (int)ROUND(dVar19) * 4) < 1)) {
        Ram0005d0b4 = _DAT_000025c8 + dVar19;
      }
    }
    _ludy = unaff_ESI;
    _ludx = unaff_EDI;
    iVar12 = _ruchu;
    if (((iVar12 == 6) && (iVar12 = _fifi, iVar12 == 5)) && (iVar12 = _etap, iVar12 == 6)) {
      dVar19 = (double)Ram0005d0bc;
      if (((double)unaff_EDI < dVar19 + _DAT_000025d0) &&
         (dVar19 - _DAT_000025d0 < (double)unaff_EDI)) {
        dVar19 = (double)Ram0005d0b4;
        if (((double)unaff_ESI < dVar19 + _DAT_000025d0) &&
           (dVar19 - _DAT_000025d0 < (double)unaff_ESI)) {
          uVar1 = _zycie;
          uVar1 = _zycie;
          iVar12 = _zycie;
          _zycie = iVar12 + 10;
          uVar1 = _zycie;
          uVar1 = _zycie;
          uVar1 = _zycie;
          _load_sample("dane/wav/aaa4.wav");
          _the_sample = spl_25;
          iVar12 = _pan;
          _play_sample(spl_25,0xff,iVar12,1000,0);
          _ala = 1;
        }
      }
    }
    iVar12 = _ruchu;
    if (((iVar12 == 0x10) && (iVar12 = _fifi, iVar12 == 5)) && (iVar12 = _etap, iVar12 == 6)) {
      dVar2 = (double)unaff_EDI;
      dVar19 = (double)Ram0005d0bc;
      if ((dVar2 < dVar19 + _DAT_000025c0) &&
         (dVar19 = dVar19 - _DAT_000025c0,
         (byte)(dVar19 < dVar2 | (byte)((ushort)((ushort)(NAN(dVar19) || NAN(dVar2)) << 10) >> 8) |
               (byte)((ushort)((ushort)(dVar19 == dVar2) << 0xe) >> 8)) == 1)) {
        dVar2 = (double)unaff_ESI;
        dVar19 = (double)Ram0005d0b4;
        if ((dVar2 < dVar19 + _DAT_000025c0) &&
           (dVar19 = dVar19 - _DAT_000025c0,
           (byte)(dVar19 < dVar2 | (byte)((ushort)((ushort)(NAN(dVar19) || NAN(dVar2)) << 10) >> 8)
                 | (byte)((ushort)((ushort)(dVar19 == dVar2) << 0xe) >> 8)) == 1)) {
          _ala = 1;
          uVar1 = _zycie;
          uVar1 = _zycie;
          iVar12 = _zycie;
          _zycie = iVar12 + 100;
          uVar1 = _zycie;
          uVar1 = _zycie;
          uVar1 = _zycie;
        }
      }
    }
    _endra = 0;
    dVar2 = (double)unaff_EDI;
    dVar19 = (double)Ram0005d0bc;
    if ((dVar2 < dVar19 + _DAT_000025c0) &&
       (dVar19 = dVar19 - _DAT_000025c0,
       (byte)(dVar19 < dVar2 | (byte)((ushort)((ushort)(NAN(dVar19) || NAN(dVar2)) << 10) >> 8) |
             (byte)((ushort)((ushort)(dVar19 == dVar2) << 0xe) >> 8)) == 1)) {
      dVar2 = (double)unaff_ESI;
      dVar19 = (double)Ram0005d0b4;
      if ((dVar2 < dVar19 + _DAT_000025c0) &&
         ((dVar19 = dVar19 - _DAT_000025c0,
          (byte)(dVar19 < dVar2 | (byte)((ushort)((ushort)(NAN(dVar19) || NAN(dVar2)) << 10) >> 8) |
                (byte)((ushort)((ushort)(dVar19 == dVar2) << 0xe) >> 8)) == 1 &&
          (iVar12 = _etap, iVar12 == 6)))) {
        _endra = 1;
      }
    }
    dVar18 = (double)unaff_EDI;
    dVar19 = (double)Ram0005d0bc;
    dVar2 = dVar19 + _DAT_000025d8;
    if (((byte)(dVar2 < dVar18 | (byte)((ushort)((ushort)(NAN(dVar2) || NAN(dVar18)) << 10) >> 8) |
               (byte)((ushort)((ushort)(dVar2 == dVar18) << 0xe) >> 8)) == 1) ||
       (dVar19 = dVar19 - _DAT_000025d8,
       (byte)(dVar18 < dVar19 | (byte)((ushort)((ushort)(NAN(dVar18) || NAN(dVar19)) << 10) >> 8) |
             (byte)((ushort)((ushort)(dVar18 == dVar19) << 0xe) >> 8)) == 1)) {
LAB_00007972:
      iVar12 = _licze;
      if ((iVar12 == 1) && (iVar12 = _etap, iVar12 == 6)) {
        pvVar3 = (void *)_termi;
        _stop_sample(pvVar3);
        _licze = 0;
      }
    }
    else {
      dVar18 = (double)unaff_ESI;
      dVar19 = (double)Ram0005d0b4;
      dVar2 = dVar19 + _DAT_000025d8;
      if (((byte)(dVar2 < dVar18 | (byte)((ushort)((ushort)(NAN(dVar2) || NAN(dVar18)) << 10) >> 8)
                 | (byte)((ushort)((ushort)(dVar2 == dVar18) << 0xe) >> 8)) == 1) ||
         (dVar19 = dVar19 - _DAT_000025d8,
         (byte)(dVar18 < dVar19 | (byte)((ushort)((ushort)(NAN(dVar18) || NAN(dVar19)) << 10) >> 8)
               | (byte)((ushort)((ushort)(dVar18 == dVar19) << 0xe) >> 8)) == 1)) goto LAB_00007972;
    }
    dVar19 = (double)Ram0005d0bc;
    if (((double)unaff_EDI < dVar19 + _DAT_000025d8) && (dVar19 - _DAT_000025d8 < (double)unaff_EDI)
       ) {
      dVar19 = (double)Ram0005d0b4;
      if (((double)unaff_ESI < dVar19 + _DAT_000025d8) &&
         (((dVar19 - _DAT_000025d8 < (double)unaff_ESI && (iVar12 = _etap, iVar12 == 6)) &&
          (iVar12 = _licze, iVar12 == 0)))) {
        _load_sample("dane/wav/hod.wav");
        _termi = spl_26;
        iVar13 = _pitch;
        iVar12 = _pan;
        _play_sample(spl_26,0xff,iVar12,iVar13,-1);
        _licze = 1;
      }
    }
    dVar19 = (double)Ram0005f5d0;
    if ((double)unaff_EDI < dVar19 + _DAT_000025e0) {
      if (dVar19 - _DAT_000025e0 < (double)unaff_EDI) {
        dVar19 = (double)Ram0005f5c8;
        if (((((double)unaff_ESI < dVar19 + _DAT_000025e0) &&
             (dVar19 - _DAT_000025e0 < (double)unaff_ESI)) &&
            ((iVar12 = _etap, iVar12 == 2 &&
             ((iVar12 = _infor, iVar12 == 3 && (iVar12 = _sam, iVar12 == 2)))))) &&
           (iVar12 = _bum, iVar12 == 0)) {
          _bum = 1;
          _load_sample("dane/wav/zbitka1.wav");
          _the_sample = spl_27;
          iVar12 = _pan;
          _play_sample(spl_27,0xff,iVar12,1000,0);
          puVar4 = (uchar *)__lim;
          _load_pcx__FPcPUcs("dane/crash.pcx",puVar4,0x80);
          _infor = 4;
        }
      }
      dVar19 = (double)Ram0005f5d0;
      if (((double)unaff_EDI < dVar19 + _DAT_000025e0) &&
         (dVar19 - _DAT_000025e0 < (double)unaff_EDI)) {
        dVar19 = (double)Ram0005f5c8;
        if (((double)unaff_ESI < dVar19 + _DAT_000025e0) &&
           (((dVar19 - _DAT_000025e0 < (double)unaff_ESI && (iVar12 = _etap, iVar12 == 2)) &&
            (iVar12 = _infor, iVar12 == 1)))) {
          _zycie = 0x51;
          _load_sample("dane/wav/zbitka1.wav");
          _the_sample = spl_28;
          iVar12 = _pan;
          _play_sample(spl_28,0xff,iVar12,1000,0);
          _load_sample("dane/wav/aaa.wav");
          _the_sample = spl_29;
          iVar12 = _pan;
          _play_sample(spl_29,0xff,iVar12,1000,0);
        }
      }
    }
    dVar2 = _DAT_000025f0;
    dVar19 = _DAT_000025e8;
    iVar12 = _pol;
    if (0x1e < iVar12) {
      iVar12 = _fore1;
      iVar13 = _object;
      dVar5 = (double)Ram0005f5e8;
      *(int *)(iVar13 + 4 + iVar12 * 0x1c) = (int)ROUND(dVar5 * _DAT_000025e8 + _DAT_000025f0);
      dVar18 = (double)Ram0005f5e0;
      *(int *)(iVar13 + iVar12 * 0x1c) = (int)ROUND(dVar19 * dVar18 + dVar2);
      iVar12 = _copsh;
      if (iVar12 == 0x18) {
        if ((double)unaff_EDI < dVar18 + _DAT_000025f8) {
          if (((dVar18 - _DAT_000025f8 < (double)unaff_EDI) &&
              (dVar19 = (double)unaff_ESI, dVar19 < dVar5 + _DAT_000025f8)) &&
             (dVar5 = dVar5 - _DAT_000025f8,
             (byte)(dVar5 < dVar19 |
                    (byte)((ushort)((ushort)(NAN(dVar5) || NAN(dVar19)) << 10) >> 8) |
                   (byte)((ushort)((ushort)(dVar5 == dVar19) << 0xe) >> 8)) == 1)) {
            _load_sample("dane/wav/strzal.wav");
            _the_sample = spl_30;
            iVar12 = _pan;
            _play_sample(spl_30,0xff,iVar12,1000,0);
          }
          goto LAB_00007d32;
        }
      }
      else {
LAB_00007d32:
        dVar19 = (double)Ram0005f5e0;
        if (((double)unaff_EDI < dVar19 + _DAT_000025f8) &&
           (dVar19 - _DAT_000025f8 < (double)unaff_EDI)) {
          dVar19 = (double)Ram0005f5e8;
          if (((double)unaff_ESI < dVar19 + _DAT_000025f8) &&
             ((dVar19 - _DAT_000025f8 < (double)unaff_ESI && (iVar12 = _copsh, iVar12 == 0x18)))) {
            _copsh = 0x19;
            iVar12 = _sam;
            if (iVar12 == 0) {
              uVar1 = _zycie;
              uVar1 = _zycie;
              iVar12 = _zycie;
              _zycie = iVar12 + 5;
              uVar1 = _zycie;
              uVar1 = _zycie;
              uVar1 = _zycie;
              _load_sample("dane/wav/aaa4.wav");
              _the_sample = spl_31;
              iVar12 = _pan;
              _play_sample(spl_31,0xff,iVar12,1000,0);
            }
            _ala = 1;
          }
        }
      }
      dVar2 = _DAT_000025f0;
      dVar19 = _DAT_000025e8;
      iVar12 = _copsh;
      if ((iVar12 < 0x14) && (iVar12 = _wale, iVar12 == 0)) {
        dVar18 = (double)Ram0005f5e0;
        if (((double)unaff_EDI < dVar18 - _DAT_000025c0) &&
           (dVar5 = (double)Ram0005f5e8,
           (&__polis2)[(int)ROUND(dVar5) + (int)ROUND(dVar18) * 0x1f] == 0)) {
          Ram0005f5e0 = dVar18 - _DAT_000025c8;
        }
        dVar18 = (double)Ram0005f5e0;
        dVar5 = dVar18 + _DAT_000025c0;
        dVar10 = (double)unaff_EDI;
        if (((byte)(dVar5 < dVar10 |
                    (byte)((ushort)((ushort)(NAN(dVar5) || NAN(dVar10)) << 10) >> 8) |
                   (byte)((ushort)((ushort)(dVar5 == dVar10) << 0xe) >> 8)) == 1) &&
           (dVar5 = (double)Ram0005f5e8,
           (&DAT_0005d324)[(int)ROUND(dVar5) + (int)ROUND(dVar18) * 0x1f] == 0)) {
          Ram0005f5e0 = _DAT_000025c8 + dVar18;
        }
        dVar18 = (double)Ram0005f5e8;
        if (((double)unaff_ESI < dVar18 - _DAT_000025c0) &&
           (dVar5 = (double)Ram0005f5e0,
           (&_n_dead)[(int)ROUND(dVar18) + (int)ROUND(dVar5) * 0x1f] == 0)) {
          Ram0005f5e8 = dVar18 - _DAT_000025c8;
        }
        dVar18 = (double)Ram0005f5e8;
        dVar5 = dVar18 + _DAT_000025c0;
        dVar10 = (double)unaff_ESI;
        if (((byte)(dVar5 < dVar10 |
                    (byte)((ushort)((ushort)(NAN(dVar5) || NAN(dVar10)) << 10) >> 8) |
                   (byte)((ushort)((ushort)(dVar5 == dVar10) << 0xe) >> 8)) == 1) &&
           (dVar5 = (double)Ram0005f5e0,
           *(int *)(&DAT_0005d2ac + (int)ROUND(dVar5) * 0x7c + (int)ROUND(dVar18) * 4) == 0)) {
          Ram0005f5e8 = _DAT_000025c8 + dVar18;
        }
      }
      iVar12 = _pol;
      if (0x1e < iVar12) {
        iVar12 = _fore;
        iVar13 = _object;
        dVar5 = (double)Ram0005f5b8;
        *(int *)(iVar13 + 4 + iVar12 * 0x1c) = (int)ROUND(dVar5 * _DAT_000025e8 + _DAT_000025f0);
        dVar18 = (double)Ram0005f5b0;
        *(int *)(iVar13 + iVar12 * 0x1c) = (int)ROUND(dVar19 * dVar18 + dVar2);
        iVar12 = _cops;
        if (iVar12 == 0x18) {
          if ((double)unaff_EDI < dVar18 + _DAT_000025d0) {
            if (((dVar18 - _DAT_000025d0 < (double)unaff_EDI) &&
                (dVar19 = (double)unaff_ESI, dVar19 < dVar5 + _DAT_000025d0)) &&
               (dVar5 = dVar5 - _DAT_000025d0,
               (byte)(dVar5 < dVar19 |
                      (byte)((ushort)((ushort)(NAN(dVar5) || NAN(dVar19)) << 10) >> 8) |
                     (byte)((ushort)((ushort)(dVar5 == dVar19) << 0xe) >> 8)) == 1)) {
              _load_sample("dane/wav/strzal.wav");
              _the_sample = spl_32;
              iVar12 = _pan;
              _play_sample(spl_32,0xff,iVar12,1000,0);
            }
            goto LAB_00008112;
          }
        }
        else {
LAB_00008112:
          dVar19 = (double)Ram0005f5b0;
          if (((double)unaff_EDI < dVar19 + _DAT_000025d0) &&
             (dVar19 - _DAT_000025d0 < (double)unaff_EDI)) {
            dVar19 = (double)Ram0005f5b8;
            if ((((double)unaff_ESI < dVar19 + _DAT_000025d0) &&
                ((dVar19 - _DAT_000025d0 < (double)unaff_ESI && (iVar12 = _oneh, iVar12 == 0)))) &&
               (iVar12 = _polz, iVar12 < 10)) {
              _oneh = 1;
              _load_sample("dane/wav/policja.wav");
              _the_sample = spl_33;
              iVar12 = _pan;
              _play_sample(spl_33,0xff,iVar12,1000,0);
            }
          }
        }
        dVar19 = (double)Ram0005f5b0;
        if (((double)unaff_EDI < dVar19 + _DAT_000025f8) &&
           (dVar19 - _DAT_000025f8 < (double)unaff_EDI)) {
          dVar19 = (double)Ram0005f5b8;
          if (((double)unaff_ESI < dVar19 + _DAT_000025f8) &&
             ((dVar19 - _DAT_000025f8 < (double)unaff_ESI && (iVar12 = _cops, iVar12 == 0x18)))) {
            _cops = 0x19;
            iVar12 = _sam;
            if (iVar12 == 0) {
              uVar1 = _zycie;
              uVar1 = _zycie;
              iVar12 = _zycie;
              _zycie = iVar12 + 5;
              uVar1 = _zycie;
              uVar1 = _zycie;
              uVar1 = _zycie;
              _load_sample("dane/wav/aaa4.wav");
              _the_sample = spl_34;
              iVar12 = _pan;
              _play_sample(spl_34,0xff,iVar12,1000,0);
            }
            _ala = 1;
          }
        }
        iVar12 = _cops;
        if ((iVar12 < 0x14) && (iVar12 = _wale, iVar12 == 0)) {
          dVar19 = (double)Ram0005f5b0;
          if (((double)unaff_EDI < dVar19 - _DAT_000025c0) &&
             (dVar2 = (double)Ram0005f5b8,
             (&__polis2)[(int)ROUND(dVar2) + (int)ROUND(dVar19) * 0x1f] == 0)) {
            Ram0005f5b0 = dVar19 - _DAT_00002600;
          }
          dVar19 = (double)Ram0005f5b0;
          dVar2 = dVar19 + _DAT_000025c0;
          dVar18 = (double)unaff_EDI;
          if (((byte)(dVar2 < dVar18 |
                      (byte)((ushort)((ushort)(NAN(dVar2) || NAN(dVar18)) << 10) >> 8) |
                     (byte)((ushort)((ushort)(dVar2 == dVar18) << 0xe) >> 8)) == 1) &&
             (dVar2 = (double)Ram0005f5b8,
             (&DAT_0005d324)[(int)ROUND(dVar2) + (int)ROUND(dVar19) * 0x1f] == 0)) {
            Ram0005f5b0 = _DAT_00002600 + dVar19;
          }
          dVar19 = (double)Ram0005f5b8;
          if (((double)unaff_ESI < dVar19 - _DAT_000025c0) &&
             (dVar2 = (double)Ram0005f5b0,
             (&_n_dead)[(int)ROUND(dVar19) + (int)ROUND(dVar2) * 0x1f] == 0)) {
            Ram0005f5b8 = dVar19 - _DAT_00002600;
          }
          dVar19 = (double)Ram0005f5b8;
          dVar2 = dVar19 + _DAT_000025c0;
          dVar18 = (double)unaff_ESI;
          if (((byte)(dVar2 < dVar18 |
                      (byte)((ushort)((ushort)(NAN(dVar2) || NAN(dVar18)) << 10) >> 8) |
                     (byte)((ushort)((ushort)(dVar2 == dVar18) << 0xe) >> 8)) == 1) &&
             (dVar2 = (double)Ram0005f5b0,
             *(int *)(&DAT_0005d2ac + (int)ROUND(dVar2) * 0x7c + (int)ROUND(dVar19) * 4) == 0)) {
            Ram0005f5b8 = _DAT_00002600 + dVar19;
          }
        }
      }
    }
    _nie = 0;
    _nie1 = 0;
    _nie2 = 0;
    _nie3 = 0;
    iVar12 = _ani;
    if (iVar12 == 0) {
      iVar12 = unaff_ESI * 4 + unaff_EDI * 0x7c;
      if ((&DAT_0005d324)[unaff_EDI * 0x1f + unaff_ESI] == -0x17) {
        (&DAT_0005d324)[unaff_EDI * 0x1f + unaff_ESI] = 0xffffffea;
        _lava = 1;
      }
      if ((&__polis2)[unaff_EDI * 0x1f + unaff_ESI] == -0x17) {
        (&__polis2)[unaff_EDI * 0x1f + unaff_ESI] = 0xffffffea;
        _lava = 1;
      }
      if (*(int *)(&DAT_0005d2ac + iVar12) == -0x17) {
        *(undefined4 *)(&DAT_0005d2ac + iVar12) = 0xffffffea;
        _lava = 1;
      }
      if ((&_n_dead)[unaff_EDI * 0x1f + unaff_ESI] == -0x17) {
        (&_n_dead)[unaff_EDI * 0x1f + unaff_ESI] = 0xffffffea;
        _lava = 1;
      }
    }
    iVar12 = unaff_ESI * 4 + unaff_EDI * 0x7c;
    if ((&DAT_0005d324)[unaff_EDI * 0x1f + unaff_ESI] == -0x16) {
      _nie = 1;
    }
    if ((&__polis2)[unaff_EDI * 0x1f + unaff_ESI] == -0x16) {
      _nie1 = 1;
    }
    if (*(int *)(&DAT_0005d2ac + iVar12) == -0x16) {
      _nie2 = 1;
    }
    if ((&_n_dead)[unaff_EDI * 0x1f + unaff_ESI] == -0x16) {
      _nie3 = 1;
    }
    iVar13 = _etap;
    if ((iVar13 != 5) || (iVar13 = _stora, iVar13 == 1)) {
      if ((&DAT_0005d324)[unaff_EDI * 0x1f + unaff_ESI] == -10) {
        _tak = 1;
      }
      if ((&__polis2)[unaff_EDI * 0x1f + unaff_ESI] == -10) {
        _tak = 1;
      }
      if (*(int *)(&DAT_0005d2ac + iVar12) == -10) {
        _tak = 1;
      }
      if ((&_n_dead)[unaff_EDI * 0x1f + unaff_ESI] == -10) {
        _tak = 1;
      }
    }
    iVar12 = unaff_ESI * 4 + unaff_EDI * 0x7c;
    if ((&DAT_0005d324)[unaff_EDI * 0x1f + unaff_ESI] == -0xb) {
      _tak = 2;
    }
    if ((&__polis2)[unaff_EDI * 0x1f + unaff_ESI] == -0xb) {
      _tak = 2;
    }
    if (*(int *)(&DAT_0005d2ac + iVar12) == -0xb) {
      _tak = 2;
    }
    if ((&_n_dead)[unaff_EDI * 0x1f + unaff_ESI] == -0xb) {
      _tak = 2;
    }
    iVar13 = _prof;
    if (iVar13 == 0) {
      if ((&DAT_0005d324)[unaff_EDI * 0x1f + unaff_ESI] == -0xc) {
        _nie = 1;
      }
      if ((&__polis2)[unaff_EDI * 0x1f + unaff_ESI] == -0xc) {
        _nie1 = 1;
      }
      if (*(int *)(&DAT_0005d2ac + iVar12) == -0xc) {
        _nie2 = 1;
      }
      if ((&_n_dead)[unaff_EDI * 0x1f + unaff_ESI] == -0xc) {
        _nie3 = 1;
      }
    }
    iVar12 = _sam;
    if ((iVar12 == 3) && (iVar12 = _etap, iVar12 == 7)) {
      if ((int)(&DAT_0005d324)[unaff_EDI * 0x1f + unaff_ESI] < 0) {
        _nie = 1;
      }
      if ((int)(&__polis2)[unaff_EDI * 0x1f + unaff_ESI] < 0) {
        _nie1 = 1;
      }
      if (*(int *)(&DAT_0005d2ac + unaff_ESI * 4 + unaff_EDI * 0x7c) < 0) {
        _nie2 = 1;
      }
      if ((int)(&_n_dead)[unaff_EDI * 0x1f + unaff_ESI] < 0) {
        _nie3 = 1;
      }
    }
    if (local_40 <= _DAT_00002588) {
      iVar12 = _nie1;
      if (((iVar12 == 0) && ((&__polis2)[unaff_ESI + unaff_EDI * 0x1f] != 0)) && (uVar15 < 0x40))
      goto LAB_000087a3;
    }
    else {
      iVar12 = _nie;
      if (((iVar12 == 0) && ((&DAT_0005d324)[unaff_ESI + unaff_EDI * 0x1f] != 0)) && (0x40 < uVar15)
         ) {
LAB_000087a3:
        iVar12 = _x;
        _x = (iVar12 + 0x40) - uVar15;
      }
    }
    if (local_48 <= _DAT_00002588) goto LAB_000087ec;
    iVar12 = _nie2;
  } while (((iVar12 != 0) || (*(int *)(&DAT_0005d2ac + unaff_EDI * 0x7c + unaff_ESI * 4) == 0)) ||
          (uVar16 < 0x41));
  goto LAB_00008813;
LAB_000087ec:
  iVar12 = _nie3;
  if (((iVar12 == 0) && ((&_n_dead)[unaff_ESI + unaff_EDI * 0x1f] != 0)) && (uVar16 < 0x40)) {
LAB_00008813:
    iVar12 = _y;
    _y = (iVar12 + 0x40) - uVar16;
  }
  goto LAB_00008823;
}

