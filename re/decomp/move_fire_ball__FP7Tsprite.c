// _move_fire_ball__FP7Tsprite @ 000109bc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _move_fire_ball__FP7Tsprite(void *spr)

{
  uchar *puVar1;
  undefined4 uVar2;
  void *pvVar3;
  int iVar4;
  void *spl;
  void *spl_00;
  int iVar5;
  int iVar6;
  void *spl_01;
  void *spl_02;
  void *spl_03;
  undefined4 extraout_EAX;
  void *spl_04;
  void *spl_05;
  void *spl_06;
  void *spl_07;
  void *spl_08;
  void *spl_09;
  void *spl_10;
  void *spl_11;
  void *spl_12;
  void *spl_13;
  void *spl_14;
  void *spl_15;
  void *spl_16;
  void *spl_17;
  void *spl_18;
  void *spl_19;
  int iVar7;
  undefined1 *puVar8;
  int iVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  undefined1 auStackY_f4 [128];
  undefined1 auStack_36 [50];
  
  dVar11 = _DAT_0001099c;
  dVar10 = _cos((_DAT_0001099c * (double)*(int *)((int)spr + 0x18)) / _DAT_000109a4);
  dVar10 = dVar10 * _DAT_000109ac;
  dVar11 = _sin((dVar11 * (double)*(int *)((int)spr + 0x18)) / _DAT_000109a4);
  dVar11 = dVar11 * _DAT_000109ac;
  *(int *)spr = *(int *)spr + (int)ROUND(dVar10);
  *(int *)((int)spr + 4) = *(int *)((int)spr + 4) + (int)ROUND(dVar11);
  puVar8 = auStack_36 + -0xe;
  for (iVar9 = 0; iVar4 = _num_objects, iVar9 < iVar4; iVar9 = iVar9 + 1) {
    iVar4 = _object;
    iVar7 = *(int *)(iVar4 + 4 + iVar9 * 0x1c) - *(int *)((int)spr + 4);
    iVar4 = *(int *)(iVar4 + iVar9 * 0x1c) - *(int *)spr;
    dVar12 = _sqrt((double)(iVar7 * iVar7 + iVar4 * iVar4));
    iVar4 = _ohno;
    if ((int)ROUND(dVar12) < iVar4 + 100) {
      iVar4 = _rad;
      if ((7 < iVar4) && (iVar4 = _infor, iVar4 == 1)) {
        _infor = 2;
      }
      iVar4 = _object;
      if (((*(int *)(iVar4 + 8 + iVar9 * 0x1c) == 0x7d) &&
          (*(int *)(iVar4 + 0x14 + iVar9 * 0x1c) == 0)) && (iVar4 = _infor, iVar4 == 1)) {
        iVar4 = _rad;
        _rad = iVar4 + 1;
        iVar7 = _bron;
        if (iVar7 == 2) {
          _rad = iVar4 + 3;
        }
        _load_sample("dane/wav/zbitka2.wav");
        _the_sample = spl;
        iVar7 = _pitch;
        iVar4 = _pan;
        _play_sample(spl,0xff,iVar4,iVar7,0);
      }
    }
    iVar4 = _ohno;
    if ((int)ROUND(dVar12) < iVar4 + 0x32) {
      iVar4 = *(int *)spr;
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0x7f;
      }
      iVar7 = *(int *)((int)spr + 4);
      if (iVar7 < 0) {
        iVar7 = iVar7 + 0x7f;
      }
      if (*(int *)(&_world + (iVar7 >> 7) * 4 + (iVar4 >> 7) * 0x7c) < 0) {
        _endra = 1;
      }
      iVar4 = _sam;
      if ((1 < iVar4) || (iVar4 = _bron, iVar4 == 6)) {
        iVar4 = *(int *)spr;
        if (iVar4 < 0) {
          iVar4 = iVar4 + 0x7f;
        }
        iVar7 = *(int *)((int)spr + 4);
        if (iVar7 < 0) {
          iVar7 = iVar7 + 0x7f;
        }
        iVar4 = (iVar4 >> 7) * 0x7c + (iVar7 >> 7) * 4;
        if (*(int *)(&_world + iVar4) == -6) {
          *(undefined4 *)(&_world + iVar4) = 0xffffffea;
          iVar4 = _object;
          if (*(int *)(iVar4 + 8 + iVar9 * 0x1c) == 0x32) {
            uVar2 = __vase1;
            *(undefined4 *)(iVar4 + 0x10 + iVar9 * 0x1c) = uVar2;
            _load_sample("dane/wav/zbitka1.wav");
            _the_sample = spl_00;
            iVar7 = _pitch;
            iVar4 = _pan;
            _play_sample(spl_00,0xff,iVar4,iVar7,0);
          }
        }
      }
      iVar4 = _object;
      iVar7 = iVar9 * 0x1c;
      if (*(int *)(iVar4 + 0x14 + iVar7) == 0) {
        *(undefined4 *)((int)spr + 0x18) = 0xfffffffe;
        _explosion_state = 0;
        iVar5 = *(int *)spr;
        if (iVar5 < 0) {
          iVar5 = iVar5 + 0x7f;
        }
        iVar6 = *(int *)((int)spr + 4);
        if (iVar6 < 0) {
          iVar6 = iVar6 + 0x7f;
        }
        iVar5 = (iVar5 >> 7) * 0x7c + (iVar6 >> 7) * 4;
        if (((*(int *)(&_world + iVar5) == -0x25) && (iVar6 = _etap, iVar6 == 7)) &&
           (iVar6 = _sam, 1 < iVar6)) {
          *(undefined4 *)(&_world + iVar5) = 0xffffffea;
          if (*(int *)(iVar4 + 8 + iVar7) == 0x81) {
            _load_sample("dane/wav/zbitka1.wav");
            _the_sample = spl_01;
            iVar4 = _pan;
            _play_sample(spl_01,0xff,iVar4,1000,0);
            iVar4 = _object;
            uVar2 = __polis3;
            *(undefined4 *)(iVar4 + 0x10 + iVar7) = uVar2;
            _ost2 = iVar9;
            _kury = 1;
            *(undefined4 *)(iVar4 + 0x14 + iVar7) = 1;
            iVar4 = _demol;
            _demol = iVar4 + 1;
            if (0xb < iVar4 + 1) {
              pvVar3 = (void *)_the_sample;
              _stop_sample(pvVar3);
              pvVar3 = (void *)_gun_fire;
              _stop_sample(pvVar3);
              pvVar3 = (void *)_moto;
              _stop_sample(pvVar3);
              pvVar3 = (void *)_screen;
              _play_fli("dane/koniec.fli",pvVar3,0,(void *)0x0);
              _load_sample("dane/wav/end.wav");
              _the_sample = spl_02;
              iVar9 = _pan;
              _play_sample(spl_02,0xff,iVar9,1000,0);
              iVar9 = _retrace_count;
              do {
                iVar4 = _retrace_count;
              } while (iVar4 - iVar9 < 0x96);
              _fade_out();
              _setmode__Fs(3);
              _textbackground(0);
              _textcolor(0xf);
              _set_pallete(&_the_pallete);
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
              iVar9 = _retrace_count;
              do {
                iVar4 = _retrace_count;
              } while (iVar4 - iVar9 < 200);
              _get_pallete();
              _fade_out();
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
              _textcolor(0);
              _cprintf(&DAT_0001073f);
              _textcolor(0xf);
              _cprintf("Karol Wojtyla wydostal sie z\n");
              _textcolor(0);
              _cprintf(&DAT_0000158c);
              _printf("\n");
              _printf("\n");
              _cprintf("\n");
              _cprintf(&DAT_000015f5);
              _textcolor(0xf);
              _cprintf("zasadzki i odlecial na Marsa porywajac \n");
              _textcolor(0);
              iVar9 = _retrace_count;
              do {
                iVar4 = _retrace_count;
              } while (iVar4 - iVar9 < 400);
              _get_pallete();
              _fade_out();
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
              _textcolor(0);
              _cprintf(&DAT_000107a2);
              _textcolor(0xf);
              _cprintf("osmioletnia Anie. Jeszcze cie \n");
              _textcolor(0);
              _cprintf(&DAT_0000158c);
              _printf("\n");
              _printf("\n");
              _cprintf("\n");
              _cprintf(&DAT_000015f5);
              _textcolor(0xf);
              _cprintf("dopadne, Wojtyla!   \n");
              _textcolor(0);
              iVar9 = _retrace_count;
              do {
                iVar4 = _retrace_count;
              } while (iVar4 - iVar9 < 500);
              _get_pallete();
              _fade_out();
              _allegro_exit();
                    /* WARNING: Subroutine does not return */
              _exit(1);
            }
          }
        }
        iVar4 = _object;
        if ((*(int *)(iVar4 + 8 + iVar9 * 0x1c) == 0x80) && (iVar7 = _sam, iVar7 == 0)) {
          iVar7 = _etap;
          if ((iVar7 != 5) || (iVar7 = _bron, iVar7 == 6)) {
            uVar2 = __car2;
            *(undefined4 *)(iVar4 + 0x10 + iVar9 * 0x1c) = uVar2;
          }
          iVar4 = _texty;
          if (iVar4 == 0) {
            iVar4 = _etap;
            if (iVar4 != 5) {
              uVar2 = _pol;
              uVar2 = _pol;
              iVar4 = _pol;
              _pol = iVar4 + 2;
              uVar2 = _pol;
              uVar2 = _pol;
              uVar2 = _pol;
              goto LAB_000111ca;
            }
LAB_000111d3:
            iVar4 = _bron;
            if (iVar4 == 6) {
              _texty = 9;
              _stora = 0;
            }
          }
          else {
LAB_000111ca:
            iVar4 = _etap;
            if (iVar4 == 5) goto LAB_000111d3;
          }
          iVar4 = _bron;
          if ((((5 < iVar4) && (iVar4 = _etap, iVar4 == 5)) && (iVar4 = _last, iVar4 < 0x19)) &&
             (iVar4 = _last1, iVar4 < 0x19)) {
            pvVar3 = (void *)_muzyka;
            _stop_sample(pvVar3);
            pvVar3 = (void *)_the_sample;
            _stop_sample(pvVar3);
            pvVar3 = (void *)_gun_fire;
            _stop_sample(pvVar3);
            _setmode__Fs(3);
            _textcolor(0xe);
            _cprintf("Misja 5\n");
            _printf("\n");
            _printf("Nie przy ludziach pedale!\n");
            _printf("Fiasko misji.        \n");
            _textcolor(0xf);
            _cprintf("\n<SPACJA>     ");
            pvVar3 = (void *)_moto;
            _stop_sample(pvVar3);
            pvVar3 = (void *)_gun_fire;
            _stop_sample(pvVar3);
            pvVar3 = (void *)_the_sample;
            _stop_sample(pvVar3);
            _load_sample("dane/wav/gadka18.wav");
            _the_sample = spl_03;
            iVar4 = _pitch;
            iVar9 = _pan;
            _play_sample(spl_03,0xff,iVar9,iVar4,0);
            _keyb = 1;
            do {
              iVar9 = _keyb;
            } while (iVar9 != 0x39);
                    /* WARNING: Subroutine does not return */
            _exit(1);
          }
        }
        iVar4 = _object;
        if ((*(int *)(iVar4 + 8 + iVar9 * 0x1c) == 0x7b) && (iVar4 = _etap, iVar4 == 6)) {
          iVar4 = _bron;
          if (iVar4 == 6) {
            uVar2 = _odpr;
            iVar4 = _odpr;
            _odpr = iVar4 + 1;
            uVar2 = _odpr;
            uVar2 = _odpr;
            uVar2 = _odpr;
          }
          iVar4 = _odpr;
          if (iVar4 == 10) {
            puVar1 = (uchar *)__ter;
            _load_pcx__FPcPUcs("dane/teer.pcx",puVar1,0x80);
            puVar1 = (uchar *)__ter1;
            _load_pcx__FPcPUcs("dane/teer1.pcx",puVar1,0x80);
            puVar1 = (uchar *)__ter2;
            _load_pcx__FPcPUcs("dane/teer2.pcx",puVar1,0x80);
            puVar1 = (uchar *)__ter4;
            _load_pcx__FPcPUcs("dane/teer4.pcx",puVar1,0x80);
            puVar1 = (uchar *)__ter5;
            _load_pcx__FPcPUcs("dane/teer5.pcx",puVar1,0x80);
          }
          iVar4 = _odpr;
          if (iVar4 == 0x14) {
            _ruchy = 0;
            puVar1 = (uchar *)__ter;
            _load_pcx__FPcPUcs("dane/trer1.pcx",puVar1,0x80);
            puVar1 = (uchar *)__ter1;
            _load_pcx__FPcPUcs("dane/trer2.pcx",puVar1,0x80);
            puVar1 = (uchar *)__ter2;
            _load_pcx__FPcPUcs("dane/trer4.pcx",puVar1,0x80);
          }
          iVar4 = _bron;
          if (iVar4 == 6) {
            _load_sample("dane/wav/bum.wav");
            _the_sample = extraout_EAX;
          }
          iVar4 = _bron;
          if (iVar4 < 6) {
            _load_sample("dane/wav/ha.wav");
            _the_sample = spl_04;
            iVar7 = _pitch;
            iVar4 = _pan;
            _play_sample(spl_04,0xff,iVar4,iVar7,0);
            iVar7 = _pitch;
            iVar4 = _pan;
            pvVar3 = (void *)_the_sample;
            _play_sample(pvVar3,0xff,iVar4,iVar7,0);
          }
          iVar7 = _pitch;
          iVar4 = _pan;
          pvVar3 = (void *)_the_sample;
          _play_sample(pvVar3,0xff,iVar4,iVar7,0);
        }
        iVar4 = *(int *)spr;
        if (iVar4 < 0) {
          iVar4 = iVar4 + 0x7f;
        }
        iVar7 = *(int *)((int)spr + 4);
        if (iVar7 < 0) {
          iVar7 = iVar7 + 0x7f;
        }
        iVar4 = (iVar4 >> 7) * 0x7c + (iVar7 >> 7) * 4;
        if ((*(int *)(&_world + iVar4) == -0xc) &&
           ((iVar7 = _etap, iVar7 != 4 || (iVar7 = _bobo, iVar7 == 1)))) {
          *(undefined4 *)(&_world + iVar4) = 0xffffffea;
          iVar4 = _object;
          iVar7 = iVar9 * 0x1c;
          if ((*(int *)(iVar4 + 8 + iVar7) == 0x4d) && (*(int *)(iVar4 + 0x14 + iVar7) == 0)) {
            _wale = 1;
            _pad = 3;
            _pol = 0x3c;
            puVar1 = (uchar *)__men;
            _load_pcx__FPcPUcs("dane/men1.pcx",puVar1,0x80);
            iVar4 = _object;
            *(undefined4 *)(iVar4 + 0x14 + iVar7) = 1;
            _texty = 9;
          }
          iVar4 = _object;
          iVar7 = iVar9 * 0x1c;
          if (*(int *)(iVar4 + 8 + iVar7) == 0x7b) {
            if (((*(int *)(iVar4 + 0x14 + iVar7) == 0) && (iVar5 = _etap, iVar5 == 4)) &&
               (iVar5 = _sam, iVar5 == 3)) {
              *(undefined4 *)(iVar4 + 0x14 + iVar7) = 0;
              iVar4 = _psych;
              _psych = iVar4 + 1;
              if (iVar4 + 1 == 1) {
                puVar1 = (uchar *)__maska2;
                _load_pcx__FPcPUcs("dane/wal3k1.pcx",puVar1,0x140);
              }
              iVar4 = _psych;
              if (iVar4 == 2) {
                puVar1 = (uchar *)__maska2;
                _load_pcx__FPcPUcs("dane/wal3k2.pcx",puVar1,0x140);
              }
              iVar4 = _psych;
              if (iVar4 == 3) {
                puVar1 = (uchar *)__maska2;
                _load_pcx__FPcPUcs("dane/wal3k3.pcx",puVar1,0x140);
              }
              _texty = 9;
              puVar1 = (uchar *)__men;
              _load_pcx__FPcPUcs("dane/plama.pcx",puVar1,0x80);
              iVar4 = _object;
              uVar2 = __men;
              *(undefined4 *)(iVar4 + 0x10 + iVar7) = uVar2;
              _load_sample("dane/wav/aaa.wav");
              _the_sample = spl_05;
              iVar7 = _pitch;
              iVar4 = _pan;
              _play_sample(spl_05,0xff,iVar4,iVar7,0);
            }
            iVar4 = _object;
            if (((*(int *)(iVar4 + 8 + iVar9 * 0x1c) == 0x7b) &&
                (*(int *)(iVar4 + 0x14 + iVar9 * 0x1c) == 0)) &&
               ((iVar4 = _etap, iVar4 == 4 &&
                ((iVar4 = _sam, iVar4 != 3 && (iVar4 = _bobo, iVar4 == 1)))))) {
              pvVar3 = (void *)_muzyka;
              _stop_sample(pvVar3);
              _setmode__Fs(3);
              _textcolor(0xe);
              _cprintf("Misja 4\n");
              _printf("\n");
              _printf("Ale walcem, kurwa! Walcem!\n");
              _printf("Fiasko misji.        \n");
              _textcolor(0xf);
              _cprintf("\n<SPACJA>     ");
              pvVar3 = (void *)_moto;
              _stop_sample(pvVar3);
              pvVar3 = (void *)_gun_fire;
              _stop_sample(pvVar3);
              pvVar3 = (void *)_the_sample;
              _stop_sample(pvVar3);
              _load_sample("dane/wav/gadka13.wav");
              _the_sample = spl_06;
              iVar4 = _pitch;
              iVar9 = _pan;
              _play_sample(spl_06,0xff,iVar9,iVar4,0);
              _keyb = 1;
              do {
                iVar9 = _keyb;
              } while (iVar9 != 0x39);
                    /* WARNING: Subroutine does not return */
              _exit(1);
            }
          }
        }
        iVar4 = _object;
        if ((*(int *)(iVar4 + 8 + iVar9 * 0x1c) == 0x5b) &&
           ((*(int *)(iVar4 + 0x14 + iVar9 * 0x1c) == 0 && (iVar4 = _bron, iVar4 == 5)))) {
          _piro = iVar9;
        }
        iVar4 = *(int *)spr;
        if (iVar4 < 0) {
          iVar4 = iVar4 + 0x7f;
        }
        iVar7 = *(int *)((int)spr + 4);
        if (iVar7 < 0) {
          iVar7 = iVar7 + 0x7f;
        }
        iVar4 = (iVar4 >> 7) * 0x7c + (iVar7 >> 7) * 4;
        if ((*(int *)(&_world + iVar4) == -8) && (iVar7 = _bron, iVar7 != 5)) {
          *(undefined4 *)(&_world + iVar4) = 0xffffffe9;
          iVar4 = _object;
          iVar7 = iVar9 * 0x1c;
          if ((*(int *)(iVar4 + 8 + iVar7) == 0x5b) && (*(int *)(iVar4 + 0x14 + iVar7) == 0)) {
            _piro = 0xfffffffc;
            _wale = 1;
            _pad = 1;
            puVar1 = (uchar *)__kosz1;
            _load_pcx__FPcPUcs("dane/kosz2.pcx",puVar1,0x80);
            iVar4 = _object;
            *(undefined4 *)(iVar4 + 0x14 + iVar7) = 1;
            uVar2 = __kosz1;
            *(undefined4 *)(iVar4 + 0x10 + iVar7) = uVar2;
            _load_sample("dane/wav/woda.wav");
            _the_sample = spl_07;
            iVar7 = _pitch;
            iVar4 = _pan;
            _play_sample(spl_07,0xff,iVar4,iVar7,0);
          }
        }
        iVar4 = _object;
        iVar7 = iVar9 * 0x1c;
        if (((*(int *)(iVar4 + 8 + iVar7) == 0x55) && (*(int *)(iVar4 + 0x14 + iVar7) == 0)) &&
           (iVar5 = _sam, iVar5 == 0)) {
          iVar5 = _texty;
          if (iVar5 == 0) {
            uVar2 = _pol;
            iVar5 = _pol;
            _pol = iVar5 + 1;
            uVar2 = _pol;
            uVar2 = _pol;
            uVar2 = _pol;
          }
          uVar2 = __park1;
          *(undefined4 *)(iVar4 + 0x10 + iVar7) = uVar2;
          _load_sample("dane/wav/din.wav");
          _the_sample = spl_08;
          iVar7 = _pitch;
          iVar4 = _pan;
          _play_sample(spl_08,0xff,iVar4,iVar7,0);
        }
        iVar4 = *(int *)spr;
        if (iVar4 < 0) {
          iVar4 = iVar4 + 0x7f;
        }
        iVar7 = *(int *)((int)spr + 4);
        if (iVar7 < 0) {
          iVar7 = iVar7 + 0x7f;
        }
        iVar4 = (iVar4 >> 7) * 0x7c + (iVar7 >> 7) * 4;
        if ((*(int *)(&_world + iVar4) == -0x1d) && (iVar7 = _sam, 0 < iVar7)) {
          *(undefined4 *)(&_world + iVar4) = 0xffffffea;
          iVar4 = _object;
          iVar7 = iVar9 * 0x1c;
          if ((*(int *)(iVar4 + 8 + iVar7) == 0x55) && (*(int *)(iVar4 + 0x14 + iVar7) == 0)) {
            iVar5 = _texty;
            if (iVar5 == 0) {
              uVar2 = _pol;
              iVar5 = _pol;
              _pol = iVar5 + 1;
              uVar2 = _pol;
              uVar2 = _pol;
              uVar2 = _pol;
            }
            *(undefined4 *)(iVar4 + 0x14 + iVar7) = 1;
            uVar2 = __park2;
            *(undefined4 *)(iVar4 + 0x10 + iVar7) = uVar2;
            _load_sample("dane/wav/woda.wav");
            _the_sample = spl_09;
            iVar7 = _pitch;
            iVar4 = _pan;
            _play_sample(spl_09,0xff,iVar4,iVar7,0);
          }
        }
        iVar4 = *(int *)spr;
        if (iVar4 < 0) {
          iVar4 = iVar4 + 0x7f;
        }
        iVar7 = *(int *)((int)spr + 4);
        if (iVar7 < 0) {
          iVar7 = iVar7 + 0x7f;
        }
        iVar4 = (iVar4 >> 7) * 0x7c + (iVar7 >> 7) * 4;
        if (*(int *)(&_world + iVar4) == -9) {
          iVar7 = _bron;
          if (iVar7 != 5) {
            *(undefined4 *)(&_world + iVar4) = 0xffffffea;
          }
          iVar4 = _object;
          if ((*(int *)(iVar4 + 8 + iVar9 * 0x1c) == 0x7f) &&
             (*(int *)(iVar4 + 0x14 + iVar9 * 0x1c) == 0)) {
            iVar4 = _texty;
            if (iVar4 == 0) {
              uVar2 = _pol;
              uVar2 = _pol;
              iVar4 = _pol;
              _pol = iVar4 + 4;
              uVar2 = _pol;
              uVar2 = _pol;
              uVar2 = _pol;
            }
            _pad = 2;
            _wale = 1;
            iVar4 = _bron;
            if (iVar4 == 5) {
LAB_00011aa7:
              puVar1 = (uchar *)__tree2;
              _load_pcx__FPcPUcs("dane/firetree.pcx",puVar1,0x80);
            }
            else {
              puVar1 = (uchar *)__tree2;
              _load_pcx__FPcPUcs("dane/tree1.pcx",puVar1,0x80);
              iVar4 = _bron;
              if (iVar4 == 5) goto LAB_00011aa7;
            }
            _detree = iVar9;
            iVar4 = _object;
            *(undefined4 *)(iVar4 + 0x14 + iVar9 * 0x1c) = 1;
            uVar2 = __tree2;
            *(undefined4 *)(iVar4 + 0x10 + iVar9 * 0x1c) = uVar2;
            iVar4 = _bron;
            if (iVar4 < 5) {
              _load_sample("dane/wav/tree.wav");
              _the_sample = spl_10;
              iVar7 = _pitch;
              iVar4 = _pan;
              _play_sample(spl_10,0xff,iVar4,iVar7,0);
            }
            iVar4 = _bron;
            if (iVar4 == 5) {
              _load_sample("dane/wav/fire.wav");
              _the_sample = spl_11;
              iVar7 = _pitch;
              iVar4 = _pan;
              _play_sample(spl_11,0xff,iVar4,iVar7,0);
            }
            iVar4 = _bron;
            if ((iVar4 == 6) ||
               (((iVar4 = _sam, iVar4 == 3 && (iVar4 = _sose, iVar4 == 1)) &&
                (iVar4 = _etap, iVar4 == 7)))) {
              _load_sample("dane/wav/bum.wav");
              _the_sample = spl_12;
              iVar7 = _pitch;
              iVar4 = _pan;
              _play_sample(spl_12,0xff,iVar4,iVar7,0);
            }
          }
        }
        iVar4 = _object;
        iVar7 = iVar9 * 0x1c;
        if (((*(int *)(iVar4 + 8 + iVar7) == 0x7e) && (*(int *)(iVar4 + 0x14 + iVar7) == 0)) &&
           (iVar5 = _bron, iVar5 != 5)) {
          *(undefined4 *)(iVar4 + 0x14 + iVar7) = 1;
          uVar2 = __polec;
          *(undefined4 *)(iVar4 + 0x10 + iVar7) = uVar2;
          _ciecz = 1;
          _prah = iVar9;
          iVar4 = _texty;
          if (iVar4 == 0) {
            uVar2 = _pol;
            uVar2 = _pol;
            iVar4 = _pol;
            _pol = iVar4 + 4;
            uVar2 = _pol;
            uVar2 = _pol;
            uVar2 = _pol;
          }
        }
        iVar4 = _object;
        if (((*(int *)(iVar4 + 8 + iVar9 * 0x1c) == 0x44) &&
            (*(int *)(iVar4 + 0x14 + iVar9 * 0x1c) == 0)) && (iVar4 = _pol, 0x1e < iVar4)) {
          iVar4 = _fazer1;
          if (iVar4 == 0) {
            _fazer1 = 1;
            _load_sample("dane/wav/aaa3.wav");
            _the_sample = spl_13;
            iVar7 = _pitch;
            iVar4 = _pan;
            _play_sample(spl_13,0xff,iVar4,iVar7,0);
          }
          iVar4 = _polz;
          _polz = iVar4 + 1;
          iVar7 = _bron;
          if (2 < iVar7) {
            _polz = iVar4 + 6;
          }
          _blood = 1;
          _pad = 4;
          _wale = 1;
          if (iVar7 == 5) {
LAB_00011cd2:
            puVar1 = (uchar *)__cop;
            _load_pcx__FPcPUcs("dane/firemen.pcx",puVar1,0x80);
          }
          else {
            puVar1 = (uchar *)__cop;
            _load_pcx__FPcPUcs("dane/copo.pcx",puVar1,0x80);
            iVar4 = _bron;
            if (iVar4 == 5) goto LAB_00011cd2;
          }
          iVar4 = _object;
          uVar2 = __cop;
          *(undefined4 *)(iVar4 + 0x10 + iVar9 * 0x1c) = uVar2;
        }
        iVar4 = _object;
        if (((*(int *)(iVar4 + 8 + iVar9 * 0x1c) == 0x45) &&
            (*(int *)(iVar4 + 0x14 + iVar9 * 0x1c) == 0)) && (iVar4 = _pol, 0x1e < iVar4)) {
          iVar4 = _fazer;
          if (iVar4 == 0) {
            _fazer = 1;
            _load_sample("dane/wav/aaa3.wav");
            _the_sample = spl_14;
            iVar7 = _pitch;
            iVar4 = _pan;
            _play_sample(spl_14,0xff,iVar4,iVar7,0);
          }
          iVar4 = _polz1;
          _polz1 = iVar4 + 1;
          iVar7 = _bron;
          if (2 < iVar7) {
            _polz1 = iVar4 + 6;
          }
          _blood = 1;
          _pad = 5;
          _wale = 1;
          if (iVar7 == 5) {
LAB_00011dd8:
            puVar1 = (uchar *)__cop;
            _load_pcx__FPcPUcs("dane/firemen.pcx",puVar1,0x80);
          }
          else {
            puVar1 = (uchar *)__cop;
            _load_pcx__FPcPUcs("dane/copo.pcx",puVar1,0x80);
            iVar4 = _bron;
            if (iVar4 == 5) goto LAB_00011dd8;
          }
          iVar4 = _object;
          uVar2 = __cop;
          *(undefined4 *)(iVar4 + 0x10 + iVar9 * 0x1c) = uVar2;
        }
        iVar4 = *(int *)spr;
        if (iVar4 < 0) {
          iVar4 = iVar4 + 0x7f;
        }
        iVar7 = *(int *)((int)spr + 4);
        if (iVar7 < 0) {
          iVar7 = iVar7 + 0x7f;
        }
        if ((0 < *(int *)(&_world + (iVar7 >> 7) * 4 + (iVar4 >> 7) * 0x7c)) &&
           (iVar4 = _bron, iVar4 == 6)) {
          *(undefined4 *)((int)spr + 0x18) = 0xfffffffe;
          *(int *)spr = *(int *)spr - (int)ROUND(dVar10);
          *(int *)((int)spr + 4) = *(int *)((int)spr + 4) - (int)ROUND(dVar11);
          _explosion_state = 0;
        }
        iVar4 = *(int *)spr;
        if (iVar4 < 0) {
          iVar4 = iVar4 + 0x7f;
        }
        iVar7 = *(int *)((int)spr + 4);
        if (iVar7 < 0) {
          iVar7 = iVar7 + 0x7f;
        }
        if ((*(int *)(&_world + (iVar7 >> 7) * 4 + (iVar4 >> 7) * 0x7c) != 0) &&
           (iVar4 = _bron, iVar4 != 6)) {
          *(undefined4 *)((int)spr + 0x18) = 0xfffffffe;
          *(int *)spr = *(int *)spr - (int)ROUND(dVar10);
          *(int *)((int)spr + 4) = *(int *)((int)spr + 4) - (int)ROUND(dVar11);
          _explosion_state = 0;
        }
      }
    }
  }
  iVar9 = *(int *)spr;
  if (iVar9 < 0) {
    iVar9 = iVar9 + 0x7f;
  }
  iVar4 = *(int *)((int)spr + 4);
  if (iVar4 < 0) {
    iVar4 = iVar4 + 0x7f;
  }
  if (0 < *(int *)(&_world + (iVar4 >> 7) * 4 + (iVar9 >> 7) * 0x7c)) {
    if ((*(int *)(&_world + (iVar4 >> 7) * 4 + (iVar9 >> 7) * 0x7c) == 6) &&
       (((iVar9 = _sam, iVar9 == 0 && (iVar4 = _bron, iVar4 != 5)) ||
        ((iVar4 = _etap, iVar4 == 7 && ((iVar9 == 3 && (iVar9 = _sose, iVar9 == 1)))))))) {
      _load_sample("dane/wav/aaa.wav");
      _the_sample = spl_15;
      iVar4 = _pitch;
      iVar9 = _pan;
      _play_sample(spl_15,0xff,iVar9,iVar4,0);
      iVar9 = _texty;
      if (iVar9 == 0) {
        uVar2 = _pol;
        uVar2 = _pol;
        iVar9 = _pol;
        _pol = iVar9 + 8;
        uVar2 = _pol;
        uVar2 = _pol;
        uVar2 = _pol;
      }
      iVar9 = *(int *)spr;
      if (iVar9 < 0) {
        iVar9 = iVar9 + 0x7f;
      }
      iVar4 = *(int *)((int)spr + 4);
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0x7f;
      }
      *(undefined4 *)(&_world + (iVar4 >> 7) * 4 + (iVar9 >> 7) * 0x7c) = 7;
      iVar9 = _bron;
      if (iVar9 == 0) {
        uVar2 = _kraw;
        iVar9 = _kraw;
        _kraw = iVar9 + 1;
        uVar2 = _kraw;
        uVar2 = _kraw;
        uVar2 = _kraw;
      }
      _blood = 1;
    }
    iVar9 = *(int *)spr;
    if (iVar9 < 0) {
      iVar9 = iVar9 + 0x7f;
    }
    iVar4 = *(int *)((int)spr + 4);
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0x7f;
    }
    if ((*(int *)(&_world + (iVar4 >> 7) * 4 + (iVar9 >> 7) * 0x7c) == 1) &&
       (((iVar9 = _sam, iVar9 == 0 && (iVar4 = _bron, iVar4 != 5)) ||
        ((iVar4 = _etap, iVar4 == 7 && ((iVar9 == 3 && (iVar9 = _sose, iVar9 == 1)))))))) {
      _load_sample("dane/wav/szyba.wav");
      _the_sample = spl_16;
      iVar4 = _pitch;
      iVar9 = _pan;
      _play_sample(spl_16,0xff,iVar9,iVar4,0);
      iVar9 = *(int *)spr;
      if (iVar9 < 0) {
        iVar9 = iVar9 + 0x7f;
      }
      iVar4 = *(int *)((int)spr + 4);
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0x7f;
      }
      *(undefined4 *)(&_world + (iVar4 >> 7) * 4 + (iVar9 >> 7) * 0x7c) = 0xb;
      iVar9 = _texty;
      if (iVar9 == 0) {
        uVar2 = _pol;
        iVar9 = _pol;
        _pol = iVar9 + 1;
        uVar2 = _pol;
        uVar2 = _pol;
        uVar2 = _pol;
      }
    }
    iVar9 = *(int *)spr;
    if (iVar9 < 0) {
      iVar9 = iVar9 + 0x7f;
    }
    iVar4 = *(int *)((int)spr + 4);
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0x7f;
    }
    if ((*(int *)(&_world + (iVar4 >> 7) * 4 + (iVar9 >> 7) * 0x7c) != 0) &&
       (iVar9 = _bron, iVar9 == 6)) {
      _load_sample("dane/wav/bum.wav");
      _the_sample = spl_17;
      iVar4 = _pitch;
      iVar9 = _pan;
      _play_sample(spl_17,0xff,iVar9,iVar4,0);
    }
    iVar9 = *(int *)spr;
    if (iVar9 < 0) {
      iVar9 = iVar9 + 0x7f;
    }
    iVar4 = *(int *)((int)spr + 4);
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0x7f;
    }
    if ((((*(int *)(&_world + (iVar4 >> 7) * 4 + (iVar9 >> 7) * 0x7c) != 0) &&
         (iVar9 = _sam, iVar9 == 3)) && (iVar9 = _etap, iVar9 == 7)) && (iVar9 = _sose, iVar9 == 1))
    {
      _load_sample("dane/wav/bum.wav");
      _the_sample = spl_18;
      iVar4 = _pitch;
      iVar9 = _pan;
      _play_sample(spl_18,0xff,iVar9,iVar4,0);
    }
    iVar9 = *(int *)spr;
    if (iVar9 < 0) {
      iVar9 = iVar9 + 0x7f;
    }
    iVar4 = *(int *)((int)spr + 4);
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0x7f;
    }
    puVar8 = auStack_36 + -0xe;
    if ((*(int *)(&_world + (iVar4 >> 7) * 4 + (iVar9 >> 7) * 0x7c) == 9) &&
       (((iVar9 = _sam, iVar9 == 0 && (iVar4 = _bron, iVar4 != 5)) ||
        ((iVar4 = _etap, puVar8 = auStack_36 + -0xe, iVar4 == 7 &&
         ((puVar8 = auStack_36 + -0xe, iVar9 == 3 &&
          (iVar9 = _sose, puVar8 = auStack_36 + -0xe, iVar9 == 1)))))))) {
      _load_sample("dane/wav/szyba.wav");
      _the_sample = spl_19;
      iVar4 = _pitch;
      iVar9 = _pan;
      _play_sample(spl_19,0xff,iVar9,iVar4,0);
      iVar9 = *(int *)spr;
      if (iVar9 < 0) {
        iVar9 = iVar9 + 0x7f;
      }
      iVar4 = *(int *)((int)spr + 4);
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0x7f;
      }
      *(undefined4 *)(&_world + (iVar4 >> 7) * 4 + (iVar9 >> 7) * 0x7c) = 0xd;
      iVar9 = _texty;
      puVar8 = auStackY_f4 + 0x98;
      if (iVar9 == 0) {
        uVar2 = _pol;
        iVar9 = _pol;
        _pol = iVar9 + 1;
        uVar2 = _pol;
        uVar2 = _pol;
        uVar2 = _pol;
        puVar8 = auStackY_f4 + 0x98;
      }
    }
    iVar9 = _bron;
    if (iVar9 == 6) {
      iVar9 = *(int *)spr;
      if (iVar9 < 0) {
        iVar9 = iVar9 + 0x7f;
      }
      iVar4 = *(int *)((int)spr + 4);
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0x7f;
      }
      if (0 < *(int *)(&_world + (iVar4 >> 7) * 4 + (iVar9 >> 7) * 0x7c)) {
        *(undefined4 *)((int)spr + 0x18) = 0xfffffffe;
        *(int *)(puVar8 + -4) = (int)ROUND(dVar10);
        *(int *)spr = *(int *)spr - *(int *)(puVar8 + -4);
        *(int *)(puVar8 + -4) = (int)ROUND(dVar11);
        *(int *)((int)spr + 4) = *(int *)((int)spr + 4) - *(int *)(puVar8 + -4);
        _explosion_state = 0;
      }
      iVar9 = _bron;
      if (iVar9 == 6) goto LAB_000123ef;
    }
    *(undefined4 *)((int)spr + 0x18) = 0xfffffffe;
    *(int *)(puVar8 + -4) = (int)ROUND(dVar10);
    *(int *)spr = *(int *)spr - *(int *)(puVar8 + -4);
    *(int *)(puVar8 + -4) = (int)ROUND(dVar11);
    *(int *)((int)spr + 4) = *(int *)((int)spr + 4) - *(int *)(puVar8 + -4);
    _explosion_state = 0;
  }
LAB_000123ef:
  iVar9 = _leci;
  _leci = iVar9 + 1;
  if (1 < iVar9 + 1) {
    iVar9 = _sose;
    if (iVar9 == 0) {
      _leci = 0;
      iVar9 = _bron;
      if ((((iVar9 == 4) || (iVar9 == 0)) || (iVar4 = _sam, 0 < iVar4)) || (iVar9 == 5)) {
        *(undefined4 *)((int)spr + 0x18) = 0xfffffffe;
        *(int *)(puVar8 + -4) = (int)ROUND(dVar10);
        *(int *)spr = *(int *)spr - *(int *)(puVar8 + -4);
        *(int *)(puVar8 + -4) = (int)ROUND(dVar11);
        *(int *)((int)spr + 4) = *(int *)((int)spr + 4) - *(int *)(puVar8 + -4);
        _explosion_state = 0;
      }
    }
    iVar9 = _leci;
    if ((1 < iVar9) && (iVar9 = _sose, iVar9 == 0)) {
      _leci = 0;
      iVar9 = _bron;
      if (iVar9 == 5) {
        *(undefined4 *)((int)spr + 0x18) = 0xfffffffe;
        *(int *)(puVar8 + -4) = (int)ROUND(dVar10);
        *(int *)spr = *(int *)spr - *(int *)(puVar8 + -4);
        *(int *)(puVar8 + -4) = (int)ROUND(dVar11);
        *(int *)((int)spr + 4) = *(int *)((int)spr + 4) - *(int *)(puVar8 + -4);
        _explosion_state = 0;
      }
    }
  }
  return;
}

