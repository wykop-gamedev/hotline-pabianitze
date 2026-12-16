// _ray_cast__Fv @ 00008d1c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _ray_cast__Fv(void)

{
  char cVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  uchar *puVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  void *pvVar9;
  int *piVar10;
  void *dst;
  double dVar11;
  bool bVar12;
  void *spl;
  undefined1 *puVar13;
  int iVar14;
  void *spl_00;
  void *spl_01;
  void *spl_02;
  void *spl_03;
  undefined4 extraout_EAX;
  void *spl_04;
  void *spl_05;
  uint uVar15;
  void *spl_06;
  void *spl_07;
  void *spl_08;
  void *spl_09;
  void *spl_10;
  int *piVar16;
  int iVar17;
  undefined4 uVar18;
  int iVar19;
  int iVar20;
  uint uVar21;
  uint uVar22;
  int iVar23;
  uint uVar24;
  uint uVar25;
  uint uVar26;
  double dVar27;
  int local_584;
  uint local_580;
  int local_564;
  int local_560;
  int local_55c;
  int local_558;
  int local_554;
  int local_530;
  int local_52c;
  int local_520;
  int local_51c;
  int local_518;
  int local_514;
  uint local_510;
  int local_504 [320];
  
  iVar23 = _ciecz;
  if (0 < iVar23) {
    _ciecz = iVar23 + 1;
    if (iVar23 + 1 == 2) {
      puVar5 = (uchar *)__polec;
      _load_pcx__FPcPUcs("dane/ole1.pcx",puVar5,0x80);
      _load_sample("dane/wav/woda.wav");
      _the_sample = spl;
      iVar19 = _pitch;
      iVar23 = _pan;
      _play_sample(spl,0xff,iVar23,iVar19,0);
    }
    iVar23 = _ciecz;
    if (iVar23 == 5) {
      puVar5 = (uchar *)__polec;
      _load_pcx__FPcPUcs("dane/ole2.pcx",puVar5,0x80);
    }
    iVar23 = _ciecz;
    if (iVar23 == 8) {
      puVar5 = (uchar *)__polec;
      _load_pcx__FPcPUcs("dane/ole3.pcx",puVar5,0x80);
    }
    iVar23 = _ciecz;
    if (iVar23 == 10) {
      puVar5 = (uchar *)__polec;
      _load_pcx__FPcPUcs("dane/ole4.pcx",puVar5,0x80);
    }
    iVar23 = _ciecz;
    if (iVar23 == 0xc) {
      puVar5 = (uchar *)__polec;
      _load_pcx__FPcPUcs("dane/ole5.pcx",puVar5,0x80);
    }
    iVar23 = _ciecz;
    if (iVar23 == 0xd) {
      iVar23 = _ijg;
      _ijg = iVar23 + 1;
      uVar18 = _prah;
      *(undefined4 *)(&_wod + (iVar23 + 1) * 4) = uVar18;
      _ciecz = 0;
    }
    iVar23 = _prah;
    iVar19 = _object;
    uVar18 = __polec;
    *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
  }
  iVar23 = _kury;
  if (0 < iVar23) {
    _kury = iVar23 + 1;
  }
  iVar23 = _kury;
  if (3 < iVar23) {
    _kury = 0;
    iVar23 = _hah;
    _hah = iVar23 + 1;
    if (iVar23 + 1 < 2) {
      iVar23 = _ost2;
      iVar19 = _object;
      uVar18 = __polis1;
    }
    else {
      iVar23 = _ost2;
      iVar19 = _object;
      uVar18 = __polis2;
    }
    *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    iVar23 = _hah;
    if (2 < iVar23) {
      _hah = 0;
    }
  }
  iVar23 = _wale;
  if (0 < iVar23) {
    _wale = iVar23 + 1;
  }
  iVar23 = _wale;
  if (7 < iVar23) {
    iVar23 = _pad;
    if (iVar23 == 1) {
      puVar5 = (uchar *)__kosz1;
      _load_pcx__FPcPUcs("dane/kosz1.pcx",puVar5,0x80);
    }
    iVar23 = _pad;
    if (iVar23 == 2) {
      iVar23 = _bron;
      if (iVar23 != 5) {
        puVar5 = (uchar *)__tree2;
        _load_pcx__FPcPUcs("dane/tree2.pcx",puVar5,0x80);
      }
      iVar23 = _pad;
      if ((iVar23 == 2) && (iVar23 = _bron, iVar23 == 5)) {
        iVar23 = _detree;
        iVar19 = _object;
        uVar18 = __tree3;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
        puVar5 = (uchar *)__tree2;
        _load_pcx__FPcPUcs("dane/tree2.pcx",puVar5,0x80);
      }
    }
    iVar23 = _pad;
    if (iVar23 == 3) {
      puVar5 = (uchar *)__men;
      _load_pcx__FPcPUcs("dane/mdead.pcx",puVar5,0x80);
    }
    iVar23 = _pad;
    if (iVar23 == 4) {
      puVar5 = (uchar *)__cop;
      _load_pcx__FPcPUcs("dane/cop.pcx",puVar5,0x80);
      iVar23 = _bron;
      if ((iVar23 == 2) || (4 < iVar23)) {
        uVar18 = _polz;
        uVar18 = _polz;
        iVar23 = _polz;
        _polz = iVar23 + 10;
        uVar18 = _polz;
        uVar18 = _polz;
        uVar18 = _polz;
      }
      iVar23 = _sam;
      if (0 < iVar23) {
        uVar18 = _polz;
        uVar18 = _polz;
        iVar23 = _polz;
        _polz = iVar23 + 0xc;
        uVar18 = _polz;
        uVar18 = _polz;
        uVar18 = _polz;
      }
    }
    iVar23 = _pad;
    if (iVar23 == 5) {
      puVar5 = (uchar *)__cop;
      _load_pcx__FPcPUcs("dane/cop.pcx",puVar5,0x80);
      iVar23 = _bron;
      if ((iVar23 == 2) || (4 < iVar23)) {
        uVar18 = _polz1;
        uVar18 = _polz1;
        iVar23 = _polz1;
        _polz1 = iVar23 + 10;
        uVar18 = _polz1;
        uVar18 = _polz1;
        uVar18 = _polz1;
      }
      iVar23 = _sam;
      if (0 < iVar23) {
        uVar18 = _polz1;
        uVar18 = _polz1;
        iVar23 = _polz1;
        _polz1 = iVar23 + 0xc;
        uVar18 = _polz1;
        uVar18 = _polz1;
        uVar18 = _polz1;
      }
    }
    _wale = 0;
  }
  iVar23 = _view_angle;
  local_530 = iVar23 + -0xa0;
  if (local_530 < 0) {
    local_530 = iVar23 + 0x6e0;
  }
  uVar8 = _y;
  uVar25 = uVar8 & 0xffffff80;
  uVar26 = uVar25 + 0x80;
  uVar15 = _x;
  uVar21 = uVar15 & 0xffffff80;
  uVar22 = uVar21 + 0x80;
  local_514 = 0;
  do {
    if (local_530 < 0x3c0) {
      iVar19 = _inv_tan_table;
      iVar23 = _x;
      dVar27 = *(double *)(iVar19 + local_530 * 8) * (double)(int)(uVar26 - uVar8) + (double)iVar23;
      local_554 = 0x80;
      local_584 = 0;
      local_580 = uVar26;
    }
    else {
      iVar19 = _inv_tan_table;
      iVar23 = _x;
      dVar27 = *(double *)(iVar19 + local_530 * 8) * (double)(int)(uVar25 - uVar8) + (double)iVar23;
      local_554 = -0x80;
      local_584 = -1;
      local_580 = uVar25;
    }
    if (local_530 - 0x1e0U < 0x3c0) {
      iVar19 = _tan_table;
      iVar23 = _y;
      dVar2 = *(double *)(iVar19 + local_530 * 8) * (double)(int)(uVar21 - uVar15) + (double)iVar23;
      local_558 = -0x80;
      local_55c = -1;
      uVar24 = uVar21;
    }
    else {
      iVar19 = _tan_table;
      iVar23 = _y;
      dVar2 = *(double *)(iVar19 + local_530 * 8) * (double)(int)(uVar22 - uVar15) + (double)iVar23;
      local_558 = 0x80;
      local_55c = 0;
      uVar24 = uVar22;
    }
    iVar23 = Ram0005d0dc;
    dVar3 = (double)Ram0005d0d4;
    for (; (dVar27 <= (double)iVar23 && (0.0 <= dVar27));
        dVar27 = dVar27 + *(double *)(iVar19 + local_530 * 8)) {
      local_560 = *(int *)(&_world +
                          (int)ROUND(dVar27 * dVar3) * 0x7c +
                          (local_584 + (int)ROUND(dVar3 * (double)(int)local_580)) * 4);
      if (0 < local_560) {
        iVar23 = _x;
        iVar19 = _inv_cos_table;
        dVar3 = (dVar27 - (double)iVar23) * *(double *)(iVar19 + local_530 * 8);
        goto LAB_000092f6;
      }
      iVar19 = _x_step;
      local_580 = local_580 + local_554;
    }
    dVar3 = _DAT_00008c88;
LAB_000092f6:
    iVar23 = Ram0005d0e0;
    dVar4 = (double)Ram0005d0d4;
    for (; (dVar2 <= (double)iVar23 && (0.0 <= dVar2));
        dVar2 = dVar2 + *(double *)(iVar19 + local_530 * 8)) {
      local_564 = *(int *)(&_world +
                          (local_55c + (int)ROUND(dVar4 * (double)(int)uVar24)) * 0x7c +
                          (int)ROUND(dVar2 * dVar4) * 4);
      if (0 < local_564) {
        iVar23 = _y;
        iVar19 = _inv_sin_table;
        dVar4 = (dVar2 - (double)iVar23) * *(double *)(iVar19 + local_530 * 8);
        goto LAB_000093f6;
      }
      iVar19 = _y_step;
      uVar24 = uVar24 + local_558;
    }
    dVar4 = _DAT_00008c88;
LAB_000093f6:
    if (dVar4 <= dVar3) {
      local_510 = 0x80 - (int)ROUND(dVar2);
      iVar23 = _cos_table;
      dVar3 = *(double *)(iVar23 + local_514 * 8) / dVar4;
      iVar23 = local_564;
    }
    else {
      local_510 = (uint)ROUND(dVar27);
      iVar23 = _cos_table;
      dVar3 = *(double *)(iVar23 + local_514 * 8) / dVar3;
      iVar23 = local_560;
    }
    local_510 = local_510 & 0x7f;
    iVar19 = (int)ROUND(_DAT_00008c90 * dVar3);
    uVar24 = iVar19 - (iVar19 >> 0x1f) & 0xfffffffe;
    iVar20 = _fazyz;
    local_504[local_514] = iVar20 + uVar24;
    local_580 = iVar20 - (iVar19 / 2 + -100);
    *(uint *)(&_zas + local_514 * 4) = local_580 + 2;
    local_518 = local_580 + uVar24;
    if (0x10 < iVar23) {
      iVar23 = 1;
    }
    iVar19 = _etap;
    if (((iVar19 == 0) || (iVar19 == 3)) || (iVar19 == 7)) {
      local_52c = uVar24 * 3;
    }
    iVar19 = _etap;
    if (((iVar19 == 2) || (iVar19 - 4U < 2)) || (iVar19 == 6)) {
      local_52c = uVar24 * 7;
    }
    if (0xff < local_52c) {
      local_52c = 0xff;
    }
    local_52c = local_52c * 0x100;
    dVar27 = _DAT_00008c98 / (double)(int)uVar24;
    if ((int)local_580 < 0) {
      local_584 = -local_580 * (int)ROUND(dVar27);
      local_580 = 0;
      local_518 = 200;
    }
    else {
      local_584 = 0;
    }
    iVar19 = _sam;
    if (0 < iVar19) {
      uVar18 = _ohno;
      uVar18 = _ohno;
      iVar19 = _ohno;
      if (200 - iVar19 < local_518) {
        local_518 = 200 - iVar19;
      }
    }
    iVar23 = *(int *)(&_wall_textures + iVar23 * 4);
    uVar18 = _off_scr;
    uVar18 = _off_scr;
    iVar19 = _off_scr;
    puVar13 = (undefined1 *)(local_514 + iVar19 + local_580 * 0x140);
    for (; (int)local_580 < local_518; local_580 = local_580 + 1) {
      uVar18 = _shade;
      uVar18 = _shade;
      iVar19 = _shade;
      *puVar13 = *(undefined1 *)
                  ((uint)*(byte *)((local_584 >> 9 & 0x3f80U) + local_510 + iVar23) +
                  local_52c + iVar19);
      puVar13 = puVar13 + 0x140;
      local_584 = local_584 + (int)ROUND(dVar27);
    }
    if (local_518 != 200) {
      uVar18 = _off_scr;
      uVar18 = _off_scr;
      iVar23 = _off_scr;
      puVar13 = (undefined1 *)(local_514 + iVar23 + local_518 * 0x140);
      iVar23 = _sint;
      iVar23 = *(int *)(iVar23 + local_530 * 4);
      iVar19 = _cost;
      iVar19 = *(int *)(iVar19 + local_530 * 4);
      local_580 = local_518 + -100;
      uVar18 = _view_angle;
      uVar18 = _view_angle;
      iVar20 = _view_angle;
      iVar14 = _abs(local_530 - iVar20);
      uVar18 = _magict;
      uVar18 = _magict;
      iVar20 = _magict;
      piVar16 = (int *)(iVar14 * 400 + iVar20 + local_580 * 4);
      local_52c = local_580 * 0x600;
      uVar18 = _ohno;
      uVar18 = _ohno;
      iVar20 = _ohno;
      if ((int)local_580 < 100 - iVar20) {
        do {
          uVar18 = _y;
          uVar18 = _y;
          iVar14 = _y;
          uVar18 = _x;
          uVar18 = _x;
          iVar20 = _x;
          if (0xff00 < local_52c) {
            local_52c = 0xff00;
          }
          iVar6 = __floor;
          uVar18 = _shade;
          uVar18 = _shade;
          iVar17 = _shade;
          *puVar13 = *(undefined1 *)
                      ((uint)*(byte *)(((iVar23 * *piVar16 >> 0x14) + iVar14 & 0x7fU) +
                                       ((*piVar16 * iVar19 >> 0x14) + iVar20 & 0x7fU) * 0x80 + iVar6
                                      ) + local_52c + iVar17);
          puVar13 = puVar13 + 0x140;
          local_580 = local_580 + 1;
          piVar16 = piVar16 + 1;
          local_52c = local_52c + 0x600;
          uVar18 = _ohno;
          uVar18 = _ohno;
          iVar20 = _ohno;
        } while ((int)local_580 < 100 - iVar20);
      }
    }
    local_530 = local_530 + 1;
    if (0x77f < local_530) {
      local_530 = 0;
    }
    local_514 = local_514 + 1;
  } while (local_514 < 0x140);
  iVar23 = _view_angle;
  local_530 = iVar23 + -0xa0;
  if (local_530 < 0) {
    local_530 = iVar23 + 0x6e0;
  }
  local_514 = 0;
  do {
    if (local_530 < 0x3c0) {
      iVar19 = _inv_tan_table;
      iVar23 = _x;
      dVar27 = *(double *)(iVar19 + local_530 * 8) * (double)(int)(uVar26 - uVar8) + (double)iVar23;
      local_554 = 0x80;
      local_584 = 0;
      local_580 = uVar26;
    }
    else {
      iVar19 = _inv_tan_table;
      iVar23 = _x;
      dVar27 = *(double *)(iVar19 + local_530 * 8) * (double)(int)(uVar25 - uVar8) + (double)iVar23;
      local_554 = -0x80;
      local_584 = -1;
      local_580 = uVar25;
    }
    if (local_530 - 0x1e0U < 0x3c0) {
      iVar19 = _tan_table;
      iVar23 = _y;
      dVar2 = *(double *)(iVar19 + local_530 * 8) * (double)(int)(uVar21 - uVar15) + (double)iVar23;
      local_558 = -0x80;
      local_55c = -1;
      uVar24 = uVar21;
    }
    else {
      iVar19 = _tan_table;
      iVar23 = _y;
      dVar2 = *(double *)(iVar19 + local_530 * 8) * (double)(int)(uVar22 - uVar15) + (double)iVar23;
      local_558 = 0x80;
      local_55c = 0;
      uVar24 = uVar22;
    }
    iVar23 = Ram0005d0dc;
    dVar3 = (double)Ram0005d0d4;
    for (; (dVar27 <= (double)iVar23 && (0.0 <= dVar27));
        dVar27 = dVar27 + *(double *)(iVar19 + local_530 * 8)) {
      local_560 = *(int *)(&_world1 +
                          (int)ROUND(dVar27 * dVar3) * 0x7c +
                          (local_584 + (int)ROUND(dVar3 * (double)(int)local_580)) * 4);
      if (local_560 == 9) {
        iVar23 = _x;
        iVar19 = _inv_cos_table;
        dVar3 = (dVar27 - (double)iVar23) * *(double *)(iVar19 + local_530 * 8);
        goto LAB_00009ac6;
      }
      if ((local_560 == 8) || (local_560 == 0xd)) {
        iVar23 = _x;
        iVar19 = _inv_cos_table;
        dVar3 = (dVar27 - (double)iVar23) * *(double *)(iVar19 + local_530 * 8);
        goto LAB_00009ac6;
      }
      iVar19 = _x_step;
      local_580 = local_580 + local_554;
    }
    dVar3 = _DAT_00008c88;
LAB_00009ac6:
    iVar23 = Ram0005d0e0;
    dVar4 = (double)Ram0005d0d4;
    while( true ) {
      dVar11 = _DAT_00008c88;
      if (((double)iVar23 < dVar2) || (dVar2 < 0.0)) goto LAB_00009bde;
      local_564 = *(int *)(&_world1 +
                          (local_55c + (int)ROUND(dVar4 * (double)(int)uVar24)) * 0x7c +
                          (int)ROUND(dVar2 * dVar4) * 4);
      if (local_564 == 9) break;
      if ((local_564 == 8) || (local_564 == 0xd)) {
        iVar23 = _y;
        iVar19 = _inv_sin_table;
        dVar11 = (dVar2 - (double)iVar23) * *(double *)(iVar19 + local_530 * 8);
        goto LAB_00009bde;
      }
      iVar19 = _y_step;
      dVar2 = dVar2 + *(double *)(iVar19 + local_530 * 8);
      uVar24 = uVar24 + local_558;
    }
    iVar23 = _y;
    iVar19 = _inv_sin_table;
    dVar11 = (dVar2 - (double)iVar23) * *(double *)(iVar19 + local_530 * 8);
LAB_00009bde:
    iVar23 = local_564;
    if (dVar3 < dVar11) {
      iVar23 = local_560;
    }
    if ((iVar23 == 9) || (iVar23 == 0xd)) {
      if (dVar11 <= dVar3) {
        local_510 = 0x80 - (int)ROUND(dVar2);
        iVar19 = _cos_table;
        dVar3 = *(double *)(iVar19 + local_514 * 8) / dVar11;
      }
      else {
        local_510 = (uint)ROUND(dVar27);
        iVar19 = _cos_table;
        dVar3 = *(double *)(iVar19 + local_514 * 8) / dVar3;
      }
      local_510 = local_510 & 0x7f;
      iVar19 = (int)ROUND(_DAT_00008c90 * dVar3);
      local_51c = (int)ROUND(_DAT_00008ca8 - _DAT_00008ca0 * (double)iVar19);
      local_520 = local_51c + iVar19;
      if (0x10 < iVar23) {
        iVar23 = 1;
      }
      iVar20 = _etap;
      if (((iVar20 == 0) || (iVar20 == 3)) || (iVar20 == 7)) {
        local_52c = iVar19 * 3;
      }
      iVar20 = _etap;
      if (((iVar20 == 2) || (iVar20 - 4U < 2)) || (iVar20 == 6)) {
        local_52c = iVar19 * 7;
      }
      if (0xff < local_52c) {
        local_52c = 0xff;
      }
      local_52c = local_52c * 0x100;
      dVar27 = _DAT_00008c98 / (double)iVar19;
      if (local_51c < 0) {
        local_584 = -local_51c * (int)ROUND(dVar27);
        local_51c = 0;
        local_520 = 100 - (iVar19 >> 1);
      }
      else {
        local_584 = 0;
      }
      iVar19 = *(int *)(&_wall_textures + iVar23 * 4);
      uVar18 = _off_scr;
      uVar18 = _off_scr;
      iVar23 = _off_scr;
      puVar13 = (undefined1 *)(local_514 + iVar23 + local_51c * 0x140);
      for (iVar23 = local_51c; iVar23 < local_520; iVar23 = iVar23 + 1) {
        if (iVar23 < *(int *)(&_zas + local_514 * 4)) {
          uVar18 = _shade;
          uVar18 = _shade;
          iVar20 = _shade;
          *puVar13 = *(undefined1 *)
                      ((uint)*(byte *)((local_584 >> 9 & 0x3f80U) + local_510 + iVar19) +
                      local_52c + iVar20);
        }
        puVar13 = puVar13 + 0x140;
        local_584 = local_584 + (int)ROUND(dVar27);
      }
      if (local_51c + 2 < *(int *)(&_zas + local_514 * 4)) {
        *(int *)(&_zas + local_514 * 4) = local_51c + 1;
      }
    }
    local_530 = local_530 + 1;
    if (0x77f < local_530) {
      local_530 = 0;
    }
    local_514 = local_514 + 1;
  } while (local_514 < 0x140);
  iVar23 = _raz;
  if (iVar23 == 0) {
    _raz = 1;
    uVar18 = _off_scr;
    _tvb = uVar18;
    for (iVar23 = 0; iVar23 < 0xa0; iVar23 = iVar23 + 1) {
      uVar18 = Ram0005f908;
      uVar18 = Ram0005f908;
      iVar19 = Ram0005f908;
      iVar19 = (iVar23 + -0x140) - iVar19;
      _para = iVar19;
      if (((iVar19 < 0) && (_para = iVar19 + 0x140, iVar19 + 0x140 < 0)) &&
         ((_para = iVar19 + 0x280, iVar19 + 0x280 < 0 &&
          ((((_para = iVar19 + 0x3c0, iVar19 + 0x3c0 < 0 &&
             (_para = iVar19 + 0x500, iVar19 + 0x500 < 0)) &&
            (_para = iVar19 + 0x640, iVar19 + 0x640 < 0)) &&
           (_para = iVar19 + 0x780, iVar19 + 0x780 < 0)))))) {
        _para = iVar19 + 0x8c0;
      }
      local_584 = 0;
      do {
        iVar19 = _para;
        if (local_584 < *(int *)(&_zas + iVar19 * 4)) {
          iVar19 = __miasto;
          cVar1 = *(char *)(local_584 * 0xa0 + iVar23 + iVar19);
          if (cVar1 != -1) {
            uVar18 = Ram0005f908;
            uVar18 = Ram0005f908;
            iVar20 = Ram0005f908;
            iVar19 = _tvb;
            *(char *)(((local_584 * 0x140 + -0x140) - iVar20) + iVar23 + iVar19) = cVar1;
          }
        }
        local_584 = local_584 + 1;
      } while (local_584 < 100);
      iVar19 = _para;
      *(undefined4 *)(&_zas + iVar19 * 4) = 100;
    }
    uVar18 = _off_scr;
    _tvb = uVar18;
    for (iVar23 = 0; iVar23 < 0xa0; iVar23 = iVar23 + 1) {
      uVar18 = Ram0005f908;
      uVar18 = Ram0005f908;
      iVar19 = Ram0005f908;
      iVar19 = (iVar23 + -0xa0) - iVar19;
      _para = iVar19;
      if (((iVar19 < 0) && (_para = iVar19 + 0x140, iVar19 + 0x140 < 0)) &&
         ((((_para = iVar19 + 0x280, iVar19 + 0x280 < 0 &&
            ((_para = iVar19 + 0x3c0, iVar19 + 0x3c0 < 0 &&
             (_para = iVar19 + 0x500, iVar19 + 0x500 < 0)))) &&
           (_para = iVar19 + 0x640, iVar19 + 0x640 < 0)) &&
          (_para = iVar19 + 0x780, iVar19 + 0x780 < 0)))) {
        _para = iVar19 + 0x8c0;
      }
      local_584 = 0;
      do {
        iVar19 = _para;
        if (local_584 < *(int *)(&_zas + iVar19 * 4)) {
          iVar19 = __miasto1;
          cVar1 = *(char *)(local_584 * 0xa0 + iVar23 + iVar19);
          if (cVar1 != -1) {
            uVar18 = Ram0005f908;
            uVar18 = Ram0005f908;
            iVar20 = Ram0005f908;
            iVar19 = _tvb;
            *(char *)(((local_584 * 0x140 + -0xa0) - iVar20) + iVar23 + iVar19) = cVar1;
          }
        }
        local_584 = local_584 + 1;
      } while (local_584 < 100);
      iVar19 = _para;
      *(undefined4 *)(&_zas + iVar19 * 4) = 100;
    }
  }
  _sort_sprites__FPi(local_504);
  iVar23 = DAT_0005fc78;
  if (iVar23 < 0) {
    if (iVar23 == -2) {
      Ram0005fc68 = 0x54;
      iVar23 = _explosion_state;
      if (iVar23 < 0) {
        iVar23 = iVar23 + 3;
      }
      Ram0005fc70 = (&__exp)[iVar23 >> 2];
      iVar19 = _blood;
      if (((iVar19 == 1) && (iVar19 = _bron, iVar19 != 6)) && (iVar19 = _etap, iVar19 < 6)) {
        Ram0005fc70 = (&__krew)[iVar23 >> 2];
      }
      uVar18 = _explosion_state;
      iVar23 = _explosion_state;
      _explosion_state = iVar23 + 1;
      uVar18 = _explosion_state;
      uVar18 = _explosion_state;
      uVar18 = _explosion_state;
      iVar23 = _explosion_state;
      if (iVar23 == 10) {
        DAT_0005fc78 = 0xffffffff;
        iVar23 = _endra;
        if ((iVar23 == 1) &&
           ((iVar23 = _bron, iVar23 == 6 ||
            (((iVar23 = _sam, iVar23 == 3 && (iVar23 = _etap, iVar23 == 7)) &&
             (iVar23 = _sose, iVar23 == 1)))))) {
          uVar18 = __fire_ball;
          Ram0005fc70 = uVar18;
          Ram0005fc68 = 0x14;
          uVar18 = _view_angle;
          DAT_0005fc78 = uVar18;
          _move_fire_ball__FP7Tsprite(&_fire_ball);
        }
        _endra = 0;
        _sose = 0;
        iVar23 = _sam;
        if ((iVar23 == 3) && (iVar23 = _etap, iVar23 == 7)) {
          puVar5 = (uchar *)__fire_ball;
          _load_pcx__FPcPUcs("dane/fireball.pcx",puVar5,0x80);
          puVar5 = (uchar *)__exp;
          _load_pcx__FPcPUcs("dane/fireball.pcx",puVar5,0x80);
          puVar5 = (uchar *)DAT_0005d258;
          _load_pcx__FPcPUcs("dane/fireball.pcx",puVar5,0x80);
          puVar5 = (uchar *)DAT_0005d25c;
          _load_pcx__FPcPUcs("dane/fireball.pcx",puVar5,0x80);
        }
      }
      iVar14 = DAT_0005fc64;
      uVar18 = _y;
      uVar18 = _y;
      iVar19 = _y;
      iVar20 = _fire_ball;
      uVar18 = _x;
      uVar18 = _x;
      iVar23 = _x;
      dVar27 = _sqrt((double)((iVar14 - iVar19) * (iVar14 - iVar19) +
                             (iVar20 - iVar23) * (iVar20 - iVar23)));
      Ram0005fc6c = (int)ROUND(dVar27);
      if ((int)ROUND(dVar27) - 0x29U < 0x99b) {
        _draw_sprite__FPiP7Tsprite(local_504,&_fire_ball);
      }
    }
  }
  else {
    iVar14 = DAT_0005fc64;
    uVar18 = _y;
    uVar18 = _y;
    iVar19 = _y;
    iVar20 = _fire_ball;
    uVar18 = _x;
    uVar18 = _x;
    iVar23 = _x;
    dVar27 = _sqrt((double)((iVar14 - iVar19) * (iVar14 - iVar19) +
                           (iVar20 - iVar23) * (iVar20 - iVar23)));
    Ram0005fc6c = (int)ROUND(dVar27);
    if ((int)ROUND(dVar27) - 0x29U < 0x99b) {
      _draw_sprite__FPiP7Tsprite(local_504,&_fire_ball);
    }
    _move_fire_ball__FP7Tsprite(&_fire_ball);
    _check_bullet_collison_with_monster__FP7Tsprite(&_fire_ball);
  }
  iVar19 = _pl;
  _pl = iVar19 + 1;
  iVar23 = _ijg;
  if (0 < iVar23) {
    if (iVar19 + 1 == 1) {
      iVar23 = DAT_0005f898;
      iVar19 = _object;
      uVar18 = __pole1;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 3) {
      iVar23 = DAT_0005f898;
      iVar19 = _object;
      uVar18 = __pole2;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 5) {
      iVar23 = DAT_0005f898;
      iVar19 = _object;
      uVar18 = __pole3;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 7) {
      iVar23 = DAT_0005f898;
      iVar19 = _object;
      uVar18 = __pole4;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (8 < iVar23) {
      iVar23 = DAT_0005f898;
      iVar19 = _object;
      uVar18 = __pole5;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
  }
  iVar23 = _ijg;
  if (1 < iVar23) {
    iVar23 = _pl;
    if (iVar23 == 1) {
      iVar23 = DAT_0005f89c;
      iVar19 = _object;
      uVar18 = __pole1;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 3) {
      iVar23 = DAT_0005f89c;
      iVar19 = _object;
      uVar18 = __pole2;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 5) {
      iVar23 = DAT_0005f89c;
      iVar19 = _object;
      uVar18 = __pole3;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 7) {
      iVar23 = DAT_0005f89c;
      iVar19 = _object;
      uVar18 = __pole4;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (8 < iVar23) {
      iVar23 = DAT_0005f89c;
      iVar19 = _object;
      uVar18 = __pole5;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
  }
  iVar23 = _ijg;
  if (2 < iVar23) {
    iVar23 = _pl;
    if (iVar23 == 1) {
      iVar23 = DAT_0005f8a0;
      iVar19 = _object;
      uVar18 = __pole1;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 3) {
      iVar23 = DAT_0005f8a0;
      iVar19 = _object;
      uVar18 = __pole2;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 5) {
      iVar23 = DAT_0005f8a0;
      iVar19 = _object;
      uVar18 = __pole3;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 7) {
      iVar23 = DAT_0005f8a0;
      iVar19 = _object;
      uVar18 = __pole4;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (8 < iVar23) {
      iVar23 = DAT_0005f8a0;
      iVar19 = _object;
      uVar18 = __pole5;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
  }
  iVar23 = _ijg;
  if (3 < iVar23) {
    iVar23 = _pl;
    if (iVar23 == 1) {
      iVar23 = DAT_0005f8a4;
      iVar19 = _object;
      uVar18 = __pole1;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 3) {
      iVar23 = DAT_0005f8a4;
      iVar19 = _object;
      uVar18 = __pole2;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 5) {
      iVar23 = DAT_0005f8a4;
      iVar19 = _object;
      uVar18 = __pole3;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 7) {
      iVar23 = DAT_0005f8a4;
      iVar19 = _object;
      uVar18 = __pole4;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (8 < iVar23) {
      iVar23 = DAT_0005f8a4;
      iVar19 = _object;
      uVar18 = __pole5;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
  }
  iVar23 = _ijg;
  if (4 < iVar23) {
    iVar23 = _pl;
    if (iVar23 == 1) {
      iVar23 = DAT_0005f8a8;
      iVar19 = _object;
      uVar18 = __pole1;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 3) {
      iVar23 = DAT_0005f8a8;
      iVar19 = _object;
      uVar18 = __pole2;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 5) {
      iVar23 = DAT_0005f8a8;
      iVar19 = _object;
      uVar18 = __pole3;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 7) {
      iVar23 = DAT_0005f8a8;
      iVar19 = _object;
      uVar18 = __pole4;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (8 < iVar23) {
      iVar23 = DAT_0005f8a8;
      iVar19 = _object;
      uVar18 = __pole5;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
  }
  iVar23 = _ijg;
  if (5 < iVar23) {
    iVar23 = _pl;
    if (iVar23 == 1) {
      iVar23 = _pl;
      iVar19 = _object;
      uVar18 = __pole1;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 3) {
      iVar23 = _pl;
      iVar19 = _object;
      uVar18 = __pole2;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 5) {
      iVar23 = _pl;
      iVar19 = _object;
      uVar18 = __pole3;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (iVar23 == 7) {
      iVar23 = _pl;
      iVar19 = _object;
      uVar18 = __pole4;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pl;
    if (8 < iVar23) {
      iVar23 = _pl;
      iVar19 = _object;
      uVar18 = __pole5;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
  }
  iVar23 = _pl;
  if (9 < iVar23) {
    _pl = 0;
  }
  iVar23 = _sam;
  if (iVar23 == 0) {
    uVar18 = _radz;
    iVar23 = _radz;
    _radz = iVar23 + 1;
    uVar18 = _radz;
    uVar18 = _radz;
    uVar18 = _radz;
    iVar23 = _bron;
    if (iVar23 == 6) {
      Ram0005f8e0 = 0xffffff92;
      _rach = 0;
      iVar23 = _wala;
      if (0 < iVar23) {
        iVar23 = _ani;
        _ani = iVar23 + 1;
        if (iVar23 + 1 == 2) {
          _load_sample("dane/wav/firebazo.wav");
          _gun_fire = spl_00;
          iVar19 = _pitch;
          iVar23 = _pan;
          _play_sample(spl_00,0xff,iVar23,iVar19,0);
        }
        iVar23 = _ani;
        if (3 < iVar23) {
          _ani = 0;
          _wala = 0;
        }
      }
    }
    iVar23 = _piro;
    if ((0 < iVar23) && (iVar19 = _etap, 4 < iVar19)) {
      iVar19 = _firee1;
      _firee1 = iVar19 + 1;
      if (iVar19 + 1 == 2) {
        iVar19 = _object;
        uVar18 = __firek1;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      }
      iVar23 = _firee1;
      if (3 < iVar23) {
        iVar23 = _piro;
        iVar19 = _object;
        uVar18 = __firek;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
        _firee1 = 0;
      }
    }
    iVar23 = _bron;
    if (iVar23 == 5) {
      iVar23 = _firee;
      iVar23 = iVar23 + 1;
      _firee = iVar23;
      if (iVar23 == 2) {
        uVar18 = __reka1;
        __reka = uVar18;
      }
      if (3 < iVar23) {
        uVar18 = __reka2;
        __reka = uVar18;
        _firee = 0;
      }
      iVar23 = _wala;
      if (0 < iVar23) {
        iVar23 = _ani;
        _ani = iVar23 + 1;
        if (iVar23 + 1 == 1) {
          _load_sample("dane/wav/fire.wav");
          _gun_fire = spl_01;
          iVar19 = _pitch;
          iVar23 = _pan;
          _play_sample(spl_01,0xff,iVar23,iVar19,-1);
          puVar5 = (uchar *)__reka1;
          _load_pcx__FPcPUcs("dane/firee1.pcx",puVar5,100);
          puVar5 = (uchar *)__reka2;
          _load_pcx__FPcPUcs("dane/firee2.pcx",puVar5,100);
        }
        iVar23 = _ani;
        if ((iVar23 == 4) && (iVar23 = _jest, iVar23 == 1)) {
          _ani = 2;
        }
        iVar23 = _ani;
        if (iVar23 == 7) {
          _wala = 0;
          _ani = 0;
          pvVar9 = (void *)_gun_fire;
          _stop_sample(pvVar9);
          puVar5 = (uchar *)__reka1;
          _load_pcx__FPcPUcs("dane/fire1.pcx",puVar5,100);
          puVar5 = (uchar *)__reka2;
          _load_pcx__FPcPUcs("dane/fire2.pcx",puVar5,100);
        }
      }
    }
    iVar23 = _bron;
    if ((iVar23 == 4) && (iVar23 = _wala, 0 < iVar23)) {
      Ram0005f8e0 = 0xffffffba;
      _rach = 0;
      iVar23 = _ani;
      _ani = iVar23 + 1;
      if (iVar23 + 1 == 1) {
        iVar19 = _pitch;
        iVar23 = _pan;
        pvVar9 = (void *)_gun_fire;
        _play_sample(pvVar9,0xff,iVar23,iVar19,-1);
        iVar23 = _blood;
        if (iVar23 < 1) {
          puVar5 = (uchar *)__reka;
          _load_pcx__FPcPUcs("dane/p2.pcx",puVar5,100);
        }
        iVar23 = _blood;
        if (0 < iVar23) {
          puVar5 = (uchar *)__reka;
          _load_pcx__FPcPUcs("dane/op2.pcx",puVar5,100);
        }
        uVar18 = Ram0005f8e0;
        iVar23 = Ram0005f8e0;
        Ram0005f8e0 = iVar23 + -1;
        uVar18 = Ram0005f8e0;
        uVar18 = Ram0005f8e0;
        uVar18 = Ram0005f8e0;
      }
      iVar23 = _ani;
      if (iVar23 == 3) {
        iVar23 = _blood;
        if (iVar23 < 1) {
          puVar5 = (uchar *)__reka;
          _load_pcx__FPcPUcs("dane/p3.pcx",puVar5,100);
          iVar23 = _blood;
          if (iVar23 < 1) goto LAB_0000abe7;
        }
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/op3.pcx",puVar5,100);
      }
LAB_0000abe7:
      iVar23 = _ani;
      if (iVar23 == 5) {
        iVar23 = _blood;
        if (iVar23 < 1) {
          puVar5 = (uchar *)__reka;
          _load_pcx__FPcPUcs("dane/p4.pcx",puVar5,100);
          iVar23 = _blood;
          if (iVar23 < 1) goto LAB_0000ac2c;
        }
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/op4.pcx",puVar5,100);
      }
LAB_0000ac2c:
      iVar23 = _ani;
      if (iVar23 == 2) {
        uVar18 = Ram0005f8e0;
        iVar19 = Ram0005f8e0;
        Ram0005f8e0 = iVar19 + 1;
        uVar18 = Ram0005f8e0;
        uVar18 = Ram0005f8e0;
        uVar18 = Ram0005f8e0;
      }
      if (iVar23 == 3) {
        uVar18 = Ram0005f8e0;
        iVar19 = Ram0005f8e0;
        Ram0005f8e0 = iVar19 + -1;
        uVar18 = Ram0005f8e0;
        uVar18 = Ram0005f8e0;
        uVar18 = Ram0005f8e0;
      }
      if (iVar23 == 4) {
        uVar18 = Ram0005f8e0;
        iVar19 = Ram0005f8e0;
        Ram0005f8e0 = iVar19 + 1;
        uVar18 = Ram0005f8e0;
        uVar18 = Ram0005f8e0;
        uVar18 = Ram0005f8e0;
      }
      if (iVar23 == 5) {
        uVar18 = Ram0005f8e0;
        iVar19 = Ram0005f8e0;
        Ram0005f8e0 = iVar19 + -1;
        uVar18 = Ram0005f8e0;
        uVar18 = Ram0005f8e0;
        uVar18 = Ram0005f8e0;
      }
      if (iVar23 == 6) {
        uVar18 = Ram0005f8e0;
        iVar23 = Ram0005f8e0;
        Ram0005f8e0 = iVar23 + 1;
        uVar18 = Ram0005f8e0;
        uVar18 = Ram0005f8e0;
        uVar18 = Ram0005f8e0;
        iVar23 = _jest;
        if (iVar23 == 1) {
          _ani = 1;
        }
      }
      iVar23 = _ani;
      if (7 < iVar23) {
        Ram0005f8e0 = 0;
        pvVar9 = (void *)_gun_fire;
        _stop_sample(pvVar9);
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/p1.pcx",puVar5,100);
        _ani = 0;
        _wala = 0;
      }
    }
    iVar23 = _kraw;
    if (iVar23 - 2U < 0x12) {
      iVar23 = _bron;
      if (iVar23 == 0) {
        _kraw = 0x1e;
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/beka.pcx",puVar5,100);
        goto LAB_0000acfb;
      }
    }
    else {
LAB_0000acfb:
      iVar23 = _bron;
      if ((iVar23 == 0) && (iVar23 = _wala, 0 < iVar23)) {
        iVar23 = _ani;
        _ani = iVar23 + 1;
        if (iVar23 + 1 == 1) {
          iVar19 = _pitch;
          iVar23 = _pan;
          pvVar9 = (void *)_gun_fire;
          _play_sample(pvVar9,0xff,iVar23,iVar19,0);
          iVar23 = _kraw;
          if (iVar23 < 2) {
            puVar5 = (uchar *)__reka;
            _load_pcx__FPcPUcs("dane/reka1.pcx",puVar5,100);
          }
          iVar23 = _kraw;
          if (1 < iVar23) {
            puVar5 = (uchar *)__reka;
            _load_pcx__FPcPUcs("dane/beka1.pcx",puVar5,100);
          }
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
          iVar23 = Ram0005f8e0;
          Ram0005f8e0 = iVar23 + -0x32;
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
        }
        iVar23 = _ani;
        if (iVar23 == 3) {
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
          iVar23 = Ram0005f8e0;
          Ram0005f8e0 = iVar23 + -0x32;
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
          iVar23 = _kraw;
          if (iVar23 < 2) {
            puVar5 = (uchar *)__reka;
            _load_pcx__FPcPUcs("dane/reka2.pcx",puVar5,100);
            iVar23 = _kraw;
            if (iVar23 < 2) goto LAB_0000add5;
          }
          puVar5 = (uchar *)__reka;
          _load_pcx__FPcPUcs("dane/beka2.pcx",puVar5,100);
        }
LAB_0000add5:
        iVar23 = _ani;
        if (iVar23 == 5) {
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
          iVar23 = Ram0005f8e0;
          Ram0005f8e0 = iVar23 + -0x32;
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
          iVar23 = _kraw;
          if (iVar23 < 2) {
            puVar5 = (uchar *)__reka;
            _load_pcx__FPcPUcs("dane/reka3.pcx",puVar5,100);
            iVar23 = _kraw;
            if (iVar23 < 2) goto LAB_0000ae21;
          }
          puVar5 = (uchar *)__reka;
          _load_pcx__FPcPUcs("dane/beka3.pcx",puVar5,100);
        }
LAB_0000ae21:
        iVar23 = _ani;
        if (iVar23 == 7) {
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
          iVar23 = Ram0005f8e0;
          Ram0005f8e0 = iVar23 + 0x96;
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
          puVar5 = (uchar *)__reka;
          _load_pcx__FPcPUcs("dane/reka4.pcx",puVar5,100);
        }
        iVar23 = _ani;
        if (7 < iVar23) {
          iVar23 = _kraw;
          if (iVar23 < 2) {
            puVar5 = (uchar *)__reka;
            _load_pcx__FPcPUcs("dane/reka.pcx",puVar5,100);
            iVar23 = _kraw;
            if (1 < iVar23) goto LAB_0000ae79;
          }
          else {
LAB_0000ae79:
            puVar5 = (uchar *)__reka;
            _load_pcx__FPcPUcs("dane/beka.pcx",puVar5,100);
          }
          _ani = 0;
          _wala = 0;
        }
      }
    }
    iVar23 = _bron;
    if ((iVar23 == 3) && (iVar23 = _wala, iVar23 == 1)) {
      iVar23 = _ani;
      if (iVar23 == 0) {
        iVar19 = _pitch;
        iVar23 = _pan;
        pvVar9 = (void *)_gun_fire;
        _play_sample(pvVar9,0xff,iVar23,iVar19,-1);
      }
      iVar23 = _ani;
      _ani = iVar23 + 1;
      if ((iVar23 + 1 == 7) && (iVar23 = _jest, iVar23 == 1)) {
        _ani = 1;
      }
      iVar23 = _ani;
      if (iVar23 == 1) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/ma1.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (iVar23 == 3) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/ma2.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (iVar23 == 5) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/ma3.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (6 < iVar23) {
        pvVar9 = (void *)_gun_fire;
        _stop_sample(pvVar9);
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/ma.pcx",puVar5,100);
        _ani = 0;
        _wala = 0;
      }
    }
    iVar23 = _bron;
    if ((iVar23 == 1) && (iVar23 = _wala, iVar23 == 1)) {
      iVar23 = _ani;
      _ani = iVar23 + 1;
      if (iVar23 + 1 == 1) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/pis1.pcx",puVar5,100);
        iVar19 = _pitch;
        iVar23 = _pan;
        pvVar9 = (void *)_gun_fire;
        _play_sample(pvVar9,0xff,iVar23,iVar19,0);
      }
      iVar23 = _ani;
      if (iVar23 == 3) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/pis2.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (iVar23 == 5) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/pis3.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (iVar23 == 7) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/pis4.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (7 < iVar23) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/pis.pcx",puVar5,100);
        _ani = 0;
        _wala = 0;
      }
    }
    iVar23 = _bron;
    if ((iVar23 == 2) && (iVar23 = _wala, iVar23 == 1)) {
      iVar23 = _ani;
      _ani = iVar23 + 1;
      if (iVar23 + 1 == 1) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/2.pcx",puVar5,100);
        _load_sample("dane/wav/dubeltow.wav");
        _gun_fire = spl_02;
        iVar19 = _pitch;
        iVar23 = _pan;
        _play_sample(spl_02,0xff,iVar23,iVar19,0);
      }
      iVar23 = _ani;
      if (iVar23 == 3) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/3.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (iVar23 == 5) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/4.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (iVar23 == 7) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/5.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (iVar23 == 9) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/6.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (iVar23 == 0xb) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/1.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (iVar23 == 0x12) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/7.pcx",puVar5,100);
        _load_sample("dane/wav/mymmag.wav");
        _gun_fire = spl_03;
        iVar19 = _pitch;
        iVar23 = _pan;
        _play_sample(spl_03,0xff,iVar23,iVar19,0);
      }
      iVar23 = _ani;
      if (iVar23 == 0x14) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/8.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (iVar23 == 0x16) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/9.pcx",puVar5,100);
      }
      iVar23 = _ani;
      if (0x16 < iVar23) {
        puVar5 = (uchar *)__reka;
        _load_pcx__FPcPUcs("dane/1.pcx",puVar5,100);
        _ani = 0;
        _wala = 0;
      }
    }
  }
  iVar23 = _rach;
  if (0x14 < iVar23) {
    _kir = 1;
  }
  if (iVar23 < 1) {
    _kir = 0;
  }
  uVar15 = _keystate;
  if ((uVar15 & 2) != 0) {
    iVar19 = _kir;
    if (iVar19 < 1) {
      uVar18 = Ram0005f8e0;
      uVar18 = Ram0005f8e0;
      iVar19 = Ram0005f8e0;
      Ram0005f8e0 = iVar19 + 0x280;
      uVar18 = Ram0005f8e0;
      uVar18 = Ram0005f8e0;
      uVar18 = Ram0005f8e0;
      iVar23 = iVar23 + 2;
    }
    else {
      uVar18 = Ram0005f8e0;
      uVar18 = Ram0005f8e0;
      iVar19 = Ram0005f8e0;
      Ram0005f8e0 = iVar19 + -0x280;
      uVar18 = Ram0005f8e0;
      uVar18 = Ram0005f8e0;
      uVar18 = Ram0005f8e0;
      iVar23 = iVar23 + -2;
    }
    _rach = iVar23;
  }
  iVar23 = _zycie;
  if ((0x50 < iVar23) && (iVar23 = _akct, 200 < iVar23)) {
    _set_gfx_mode(1,0x140,200,0,0);
    _load_bitmap("dane/blodi.pcx",&_the_pallete);
    _the_image = extraout_EAX;
    _set_pallete(&_the_pallete);
    piVar16 = (int *)_the_image;
    iVar23 = piVar16[1];
    iVar19 = _gfx_driver;
    if (iVar19 == 0) {
      iVar19 = -iVar23;
    }
    else {
      iVar19 = *(int *)(iVar19 + 0x20) - iVar23;
    }
    piVar10 = (int *)_the_image;
    iVar20 = _gfx_driver;
    if (iVar20 == 0) {
      iVar20 = -*piVar10;
    }
    else {
      iVar20 = *(int *)(iVar20 + 0x1c) - *piVar10;
    }
    dst = (void *)_screen;
    pvVar9 = (void *)_the_image;
    _blit(pvVar9,dst,0,0,iVar20 / 2,iVar19 / 2,*piVar16,iVar23);
    do {
      iVar23 = _keyb;
    } while (iVar23 != 0x39);
    _allegro_exit();
                    /* WARNING: Subroutine does not return */
    _exit(1);
  }
  uVar18 = _off_scr;
  _tvb = uVar18;
  iVar23 = _sam;
  if (iVar23 == 0) {
    for (local_584 = 0; local_584 < 0x50; local_584 = local_584 + 1) {
      iVar23 = 0;
      do {
        iVar19 = __live;
        cVar1 = *(char *)(iVar23 * 0x50 + local_584 + iVar19);
        if (cVar1 != -1) {
          iVar19 = _tvb;
          *(char *)(iVar23 * 0x140 + local_584 + iVar19) = cVar1;
        }
        iVar23 = iVar23 + 1;
      } while (iVar23 < 0x23);
    }
    local_584 = 0;
    while( true ) {
      uVar18 = _zycie;
      uVar18 = _zycie;
      iVar23 = _zycie;
      if (0x50 - iVar23 <= local_584) break;
      iVar23 = 0;
      do {
        iVar19 = __live1;
        cVar1 = *(char *)(iVar23 * 0x50 + local_584 + iVar19);
        if (cVar1 != -1) {
          iVar19 = _tvb;
          *(char *)(iVar23 * 0x140 + local_584 + iVar19) = cVar1;
        }
        iVar23 = iVar23 + 1;
      } while (iVar23 < 0x23);
      local_584 = local_584 + 1;
    }
  }
  iVar23 = _ani;
  if (((0 < iVar23) && (iVar19 = _sam, iVar19 == 3)) && (iVar19 = _etap, iVar19 == 7)) {
    _ani = iVar23 + 1;
  }
  iVar23 = _ani;
  if (iVar23 < 4) {
LAB_0000b4c6:
    iVar23 = _sam;
    if (iVar23 == 3) {
      uVar15 = _keystate;
      if ((((uVar15 & 0x10) != 0) && (iVar23 = _ani, iVar23 == 0)) && (iVar23 = _etap, iVar23 == 7))
      {
        _ani = 1;
        _load_sample("dane/wav/firebazo.wav");
        _gun_fire = spl_04;
        iVar19 = _pitch;
        iVar23 = _pan;
        _play_sample(spl_04,0xff,iVar23,iVar19,0);
        puVar5 = (uchar *)__fire_ball;
        _load_pcx__FPcPUcs("dane/rakieta.pcx",puVar5,0x80);
        puVar5 = (uchar *)__exp;
        _load_pcx__FPcPUcs("dane/exp1b.pcx",puVar5,0x80);
        puVar5 = (uchar *)DAT_0005d258;
        _load_pcx__FPcPUcs("dane/exp2b.pcx",puVar5,0x80);
        puVar5 = (uchar *)DAT_0005d25c;
        _load_pcx__FPcPUcs("dane/exp3b.pcx",puVar5,0x80);
        uVar18 = _x;
        _fire_ball = uVar18;
        uVar18 = _y;
        DAT_0005fc64 = uVar18;
        uVar18 = __fire_ball;
        Ram0005fc70 = uVar18;
        Ram0005fc68 = 0x14;
        uVar18 = _view_angle;
        DAT_0005fc78 = uVar18;
        _move_fire_ball__FP7Tsprite(&_fire_ball);
        _sose = 1;
      }
      iVar23 = _sam;
      if (iVar23 == 3) {
        iVar23 = _etap;
        if (iVar23 == 7) {
          _ohno = 0x14;
          iVar23 = _buiu1;
          _buiu1 = iVar23 + 1;
          dVar27 = (double)Ram0005f5f0;
          if ((byte)(1.0 < dVar27 | (byte)((ushort)((ushort)NAN(dVar27) << 10) >> 8) |
                    (byte)((ushort)((ushort)(dVar27 == 1.0) << 0xe) >> 8)) == 1) {
            if ((3 < iVar23 + 1) && (iVar23 = _buiu2, iVar23 == 0)) {
              uVar18 = _buiu;
              iVar23 = _buiu;
              _buiu = iVar23 + 1;
              uVar18 = _buiu;
              uVar18 = _buiu;
              uVar18 = _buiu;
              _buiu1 = 0;
            }
            dVar27 = (double)Ram0005f5f0;
            if ((((byte)(1.0 < dVar27 | (byte)((ushort)((ushort)NAN(dVar27) << 10) >> 8) |
                        (byte)((ushort)((ushort)(dVar27 == 1.0) << 0xe) >> 8)) == 1) &&
                (iVar23 = _buiu1, 3 < iVar23)) && (iVar23 = _buiu2, iVar23 == 1)) {
              uVar18 = _buiu;
              iVar23 = _buiu;
              _buiu = iVar23 + -1;
              uVar18 = _buiu;
              uVar18 = _buiu;
              uVar18 = _buiu;
              _buiu1 = 0;
            }
          }
          iVar23 = _buiu;
          if (3 < iVar23) {
            _buiu2 = 1;
          }
          if (iVar23 < 1) {
            _buiu2 = 0;
          }
          for (iVar23 = 0; iVar23 < 0x140; iVar23 = iVar23 + 1) {
            local_584 = 0;
            do {
              iVar19 = __maska1;
              cVar1 = *(char *)(iVar23 + local_584 * 0x140 + iVar19);
              if (cVar1 != '\0') {
                iVar20 = _buiu;
                iVar19 = _tvb;
                *(char *)(local_584 * 0x140 + 16000 + iVar20 * -0x140 + iVar23 + iVar19) = cVar1;
              }
              local_584 = local_584 + 1;
            } while (local_584 < 0x32);
          }
          for (iVar23 = 0; iVar23 < 0x140; iVar23 = iVar23 + 1) {
            iVar19 = 0;
            do {
              iVar20 = __maska;
              iVar14 = iVar19 * 0x140 + iVar23;
              cVar1 = *(char *)(iVar14 + iVar20);
              if (cVar1 != -1) {
                uVar18 = _tvb;
                uVar18 = _tvb;
                iVar20 = _tvb;
                *(char *)(iVar14 + iVar20 + 48000) = cVar1;
              }
              iVar19 = iVar19 + 1;
            } while (iVar19 < 0x32);
          }
          for (iVar23 = 0; iVar23 < 0x140; iVar23 = iVar23 + 1) {
            iVar19 = 0;
            do {
              iVar20 = __maska;
              iVar14 = iVar19 * 0x140 + iVar23;
              cVar1 = *(char *)(iVar14 + iVar20);
              if (cVar1 != -1) {
                iVar20 = _tvb;
                *(char *)(iVar14 + iVar20) = cVar1;
              }
              iVar19 = iVar19 + 1;
            } while (iVar19 < 0x32);
          }
        }
        iVar23 = _sam;
        if ((iVar23 == 3) && (iVar23 = _etap, iVar23 < 6)) {
          _ohno = 0x14;
          for (iVar23 = 0; dVar27 = _DAT_00008cb8, iVar23 < 0x140; iVar23 = iVar23 + 1) {
            iVar19 = 0x1e;
            do {
              iVar20 = __maska;
              iVar14 = iVar19 * 0x140 + iVar23;
              cVar1 = *(char *)(iVar14 + iVar20);
              if (cVar1 != -1) {
                uVar18 = _tvb;
                uVar18 = _tvb;
                iVar20 = _tvb;
                *(char *)(iVar14 + iVar20 + 48000) = cVar1;
              }
              iVar19 = iVar19 + 1;
            } while (iVar19 < 0x32);
          }
          dVar2 = (double)Ram0005f5d8;
          dVar3 = (double)Ram0005f5f8;
          dVar2 = dVar2 + dVar3;
          Ram0005f5d8 = dVar2;
          if ((byte)(_DAT_00008cb0 < dVar2 |
                     (byte)((ushort)((ushort)(NAN(_DAT_00008cb0) || NAN(dVar2)) << 10) >> 8) |
                    (byte)((ushort)((ushort)(_DAT_00008cb0 == dVar2) << 0xe) >> 8)) == 1) {
            _pala = 0;
            DAT_0005f5dc = 0;
          }
          for (local_584 = 0; local_584 < 0x140; local_584 = local_584 + 1) {
            uVar18 = _pala;
            uVar7 = DAT_0005f5dc;
            Ram0005f5c0 = uVar18;
            Ram0005f5c4 = uVar7;
            iVar23 = 0;
            do {
              dVar2 = (double)Ram0005f5c0;
              if ((byte)(dVar27 < dVar2 |
                         (byte)((ushort)((ushort)(NAN(dVar27) || NAN(dVar2)) << 10) >> 8) |
                        (byte)((ushort)((ushort)(dVar27 == dVar2) << 0xe) >> 8)) == 1) {
                Ram0005f5c0 = 0;
                Ram0005f5c4 = 0x3ff00000;
              }
              dVar2 = (double)Ram0005f5c0;
              if (dVar2 < 0.0) {
                Ram0005f5c0 = dVar27;
              }
              dVar2 = (double)Ram0005f5c0;
              Ram0005f664 = (int)ROUND(dVar2);
              iVar19 = __maska1;
              iVar20 = iVar23 * 0x140 + local_584;
              if (*(char *)(iVar20 + iVar19) != '\0') {
                uVar18 = _tvb;
                uVar18 = _tvb;
                iVar19 = _tvb;
                iVar14 = __maska2;
                *(undefined1 *)(iVar20 + iVar19 + 48000) =
                     *(undefined1 *)((int)ROUND(dVar2) * 0x140 + local_584 + iVar14);
              }
              dVar2 = (double)Ram0005f5c0;
              Ram0005f5c0 = dVar2 + 1.0;
              iVar23 = iVar23 + 1;
            } while (iVar23 < 0x1e);
          }
        }
      }
    }
  }
  else {
    iVar23 = _sam;
    if (iVar23 == 3) {
      iVar23 = _etap;
      if (iVar23 == 7) {
        _ani = 0;
      }
      goto LAB_0000b4c6;
    }
  }
  iVar23 = _sam;
  if (iVar23 == 4) {
    uVar15 = _keystate;
    if ((uVar15 & 1) != 0) {
      uVar18 = _liop;
      iVar23 = _liop;
      _liop = iVar23 + -1;
      uVar18 = _liop;
      uVar18 = _liop;
      uVar18 = _liop;
    }
    uVar15 = _keystate;
    if ((uVar15 & 2) != 0) {
      uVar18 = _liop;
      iVar23 = _liop;
      _liop = iVar23 + 1;
      uVar18 = _liop;
      uVar18 = _liop;
      uVar18 = _liop;
    }
    uVar18 = _iki2;
    iVar23 = _iki2;
    _iki2 = iVar23 + 1;
    uVar18 = _iki2;
    uVar18 = _iki2;
    uVar18 = _iki2;
    dVar27 = (double)Ram0005d0ac;
    if (((((byte)(_DAT_00008ca8 < dVar27 |
                  (byte)((ushort)((ushort)(NAN(_DAT_00008ca8) || NAN(dVar27)) << 10) >> 8) |
                 (byte)((ushort)((ushort)(_DAT_00008ca8 == dVar27) << 0xe) >> 8)) == 1) &&
         (iVar23 = _view_angle, iVar23 < 0x5dc)) && (uVar15 = _keystate, (uVar15 & 8) != 0)) ||
       ((iVar23 = _ikoa, iVar23 == 1 && (iVar23 = _view_angle, iVar23 < 0x5dc)))) {
      _ikoa = 1;
      dVar27 = (double)Ram0005d0ac;
      Ram0005d0ac = dVar27 - _DAT_00008cc0;
      uVar18 = _iki2;
      uVar18 = _iki2;
      iVar23 = _iki2;
      _iki2 = iVar23 + 9;
      uVar18 = _iki2;
      uVar18 = _iki2;
      uVar18 = _iki2;
      if ((dVar27 - _DAT_00008cc0 < _DAT_00008ca8) && (iVar23 = _view_angle, iVar23 < 0x5aa)) {
        _iki4 = 1;
      }
    }
    iVar23 = _view_angle;
    if (((iVar23 < 0x578) && (uVar15 = _keystate, (uVar15 & 8) != 0)) &&
       (iVar23 = _iki2, 10 < iVar23)) {
      _iki4 = 1;
    }
    iVar23 = _view_angle;
    if (((0x5dc < iVar23) && (iVar23 = _iki4, iVar23 == 1)) &&
       (dVar27 = (double)Ram0005d0ac,
       (byte)(_DAT_00008cc8 < dVar27 |
              (byte)((ushort)((ushort)(NAN(_DAT_00008cc8) || NAN(dVar27)) << 10) >> 8) |
             (byte)((ushort)((ushort)(_DAT_00008cc8 == dVar27) << 0xe) >> 8)) == 1)) {
      _ikoa = 0;
      uVar18 = _iki3;
      iVar23 = _iki3;
      _iki3 = iVar23 + 1;
      uVar18 = _iki3;
      uVar18 = _iki3;
      uVar18 = _iki3;
      _iki4 = 0;
      _iki2 = 0;
      _ziemia = 1;
      _load_sample("dane/wav/bum.wav");
      _gun_fire = spl_05;
      iVar19 = _pitch;
      iVar23 = _pan;
      _play_sample(spl_05,0xff,iVar23,iVar19,0);
      iVar19 = _pitch;
      iVar23 = _pan;
      pvVar9 = (void *)_gun_fire;
      _play_sample(pvVar9,0xff,iVar23,iVar19,0);
      iVar19 = _pitch;
      iVar23 = _pan;
      pvVar9 = (void *)_gun_fire;
      _play_sample(pvVar9,0xff,iVar23,iVar19,0);
    }
    iVar23 = _iki3;
    if (iVar23 == 1) {
      Ram0005dfc8 = 0xd;
    }
    if (iVar23 == 2) {
      Ram0005dfc8 = 0x10;
    }
    if (iVar23 == 3) {
      Ram0005dfc4 = 0x10;
      Ram0005dfcc = 0x10;
      Ram0005e0c4 = 0x10;
      Ram0005eec8 = 0xd;
      Ram0005eecc = 0xd;
      Ram0005eed0 = 0xd;
      Ram0005ef4c = 0xd;
      Ram0005efc8 = 0xd;
    }
    if (iVar23 == 7) {
      Ram0005dfc4 = 0x10;
      Ram0005dfc8 = 0x10;
      Ram0005dfcc = 0x10;
      Ram0005e048 = 0x10;
      Ram0005e0c4 = 0x10;
      Ram0005ef44 = 0xd;
      Ram0005efc4 = 0xd;
    }
    if (iVar23 == 6) {
      puVar5 = (uchar *)DAT_0005d144;
      _load_pcx__FPcPUcs("dane/kblok.pcx",puVar5,0x80);
      Ram0005eec8 = 0;
      Ram0005eecc = 0;
      Ram0005eed0 = 0;
      Ram0005ef4c = 0;
      Ram0005efc8 = 0;
      Ram0005dfc4 = 0xd;
      Ram0005dfc8 = 0xd;
      Ram0005dfcc = 0xd;
      Ram0005e048 = 0xd;
      Ram0005e0c4 = 0xd;
    }
    iVar23 = _iki3;
    if (iVar23 == 5) {
      puVar5 = (uchar *)DAT_0005d144;
      _load_pcx__FPcPUcs("dane/kblok2.pcx",puVar5,0x80);
      _iki3 = 6;
    }
    iVar23 = _iki3;
    if (iVar23 == 4) {
      puVar5 = (uchar *)DAT_0005d144;
      _load_pcx__FPcPUcs("dane/kblok1.pcx",puVar5,0x80);
      _iki3 = 5;
    }
    dVar27 = _DAT_00008ca8;
    iVar23 = _view_angle;
    if (iVar23 - 0x259U < 999) {
      uVar15 = _keystate;
      if ((uVar15 & 4) != 0) {
        _ikoa = 0;
        _iki2 = 0;
        dVar2 = (double)Ram0005d0ac;
        Ram0005d0ac = _DAT_00008cd0 + dVar2;
      }
      uVar15 = _keystate;
      if ((uVar15 & 8) != 0) {
        _iki2 = 0;
        dVar2 = (double)Ram0005d0ac;
        Ram0005d0ac = dVar2 - _DAT_00008cd0;
      }
    }
    iVar23 = _iki2;
    if (0x1e < iVar23) {
      _iki2 = 0x1e;
    }
    dVar2 = (double)Ram0005d0ac;
    if (dVar2 < _DAT_00008ca8) {
      iVar23 = _iki2;
      Ram0005d0ac = dVar2 + (double)iVar23;
    }
    dVar2 = (double)Ram0005d0ac;
    if (_DAT_00008ca8 < dVar2) {
      iVar23 = _iki2;
      Ram0005d0ac = dVar2 - (double)iVar23;
    }
    dVar2 = (double)Ram0005d0ac;
    _iki1 = (int)ROUND(dVar2);
    iVar23 = _liop;
    if (100 < iVar23) {
      _liop = 100;
    }
    iVar23 = _liop;
    if (iVar23 < -0x50) {
      _liop = 0xffffffb0;
    }
    Ram0005f600 = 0;
    Ram0005f604 = 0;
    iVar23 = 0;
    do {
      iVar19 = _iki1;
      if (iVar19 < 0x96) {
        dVar2 = (double)Ram0005d0ac;
        dVar3 = (double)Ram0005f600;
        Ram0005f600 = dVar3 - (dVar27 - dVar2) / dVar27;
      }
      if (0x96 < iVar19) {
        dVar2 = (double)Ram0005d0ac;
        dVar3 = (double)Ram0005f600;
        Ram0005f600 = (dVar2 - dVar27) / dVar27 + dVar3;
      }
      dVar2 = (double)Ram0005f600;
      iVar19 = (int)ROUND(dVar2);
      Ram0005f618 = iVar19;
      if (iVar19 + 0x95U < 0x13f) {
        iVar20 = _liop;
        iVar17 = iVar23 * 0x140;
        uVar18 = _tvb;
        uVar18 = _tvb;
        iVar14 = _tvb;
        *(undefined1 *)(iVar19 + iVar17 + iVar20 * 0x140 + iVar14 + -0x7c6a) = 0;
        iVar19 = _liop;
        uVar18 = Ram0005f618;
        uVar18 = Ram0005f618;
        iVar14 = Ram0005f618;
        uVar18 = _tvb;
        uVar18 = _tvb;
        iVar20 = _tvb;
        *(undefined1 *)(iVar17 + iVar14 + iVar19 * 0x140 + iVar20 + -0x7c69) = 0;
        iVar19 = _liop;
        uVar18 = Ram0005f618;
        uVar18 = Ram0005f618;
        iVar14 = Ram0005f618;
        uVar18 = _tvb;
        uVar18 = _tvb;
        iVar20 = _tvb;
        *(undefined1 *)(iVar17 + iVar14 + iVar19 * 0x140 + iVar20 + -0x7daa) = 0;
      }
      dVar2 = _DAT_00008ca8;
      iVar23 = iVar23 + 1;
    } while (iVar23 < 100);
    Ram0005f600 = 0;
    Ram0005f604 = 0;
    Ram0005f608 = 0;
    Ram0005f60c = 0x40340000;
    for (iVar23 = 0; iVar23 < 100; iVar23 = iVar23 + 1) {
      iVar19 = _iki1;
      if (iVar19 < 0x96) {
        dVar27 = (double)Ram0005d0ac;
        dVar3 = (double)Ram0005f600;
        Ram0005f600 = dVar3 - (dVar2 - dVar27) / dVar2;
      }
      if (0x96 < iVar19) {
        dVar27 = (double)Ram0005d0ac;
        dVar3 = (double)Ram0005f600;
        Ram0005f600 = (dVar27 - dVar2) / dVar2 + dVar3;
      }
      local_580 = 0;
      do {
        dVar27 = (double)Ram0005f600;
        Ram0005f618 = (int)ROUND(dVar27);
        dVar3 = (double)Ram0005f608;
        Ram0005f658 = (int)ROUND((double)iVar23 / dVar3);
        iVar19 = __wycie;
        cVar1 = *(char *)(iVar23 * 100 + local_580 + iVar19);
        if (cVar1 != -1) {
          uVar18 = _iki1;
          uVar18 = _iki1;
          iVar19 = _iki1;
          iVar19 = (int)ROUND(dVar27) + iVar19;
          if (local_580 + iVar19 < 0x140) {
            iVar20 = _liop;
            iVar14 = _tvb;
            *(char *)(iVar20 * 0x140 + iVar19 + iVar23 * 0x140 + local_580 + iVar14) = cVar1;
          }
        }
        local_580 = local_580 + 1;
      } while ((int)local_580 < 100);
    }
    for (iVar23 = 0; iVar23 < 0xaa; iVar23 = iVar23 + 1) {
      local_580 = 0;
      if (0 < iVar23 / 5 + 10) {
        do {
          uVar15 = (local_580 + 100) - iVar23;
          if (uVar15 < 0x140) {
            iVar19 = _tvb;
            *(undefined1 *)(uVar15 + iVar23 * 0x140 + iVar19) = 0xa3;
          }
          if (iVar23 + 200 + local_580 < 0x140) {
            uVar18 = _tvb;
            uVar18 = _tvb;
            iVar19 = _tvb;
            *(undefined1 *)(iVar23 * 0x141 + local_580 + iVar19 + 200) = 0xa3;
          }
          local_580 = local_580 + 1;
        } while ((int)local_580 < iVar23 / 5 + 10);
      }
    }
  }
  iVar23 = _sam;
  if (iVar23 == 2) {
    _ohno = 0x32;
    for (iVar23 = 0; iVar23 < 0x140; iVar23 = iVar23 + 1) {
      local_584 = 0;
      do {
        iVar14 = local_584 * 0x140 + iVar23;
        uVar18 = _tvb;
        uVar18 = _tvb;
        iVar19 = _tvb;
        iVar20 = __maska;
        *(undefined1 *)(iVar14 + iVar19 + 48000) = *(undefined1 *)(iVar14 + iVar20);
        local_584 = local_584 + 1;
      } while (local_584 < 0x32);
    }
    _yyx = 0;
    _xxy = 0;
    uVar15 = _keystate;
    if ((uVar15 & 2) != 0) {
      uVar15 = _keystate;
      if ((uVar15 & 4) != 0) {
        _yyx = 2;
        _xxy = 1;
      }
      uVar15 = _keystate;
      if ((uVar15 & 8) != 0) {
        _xxy = 2;
        _yyx = 1;
      }
      iVar23 = _yyx;
      if ((iVar23 == 0) && (iVar23 = _xxy, iVar23 == 0)) {
        _yyx = 1;
        _xxy = 1;
      }
    }
    uVar15 = _keystate;
    if ((uVar15 & 1) != 0) {
      uVar15 = _keystate;
      if ((uVar15 & 8) != 0) {
        _yyx = 1;
        _xxy = 2;
      }
      uVar15 = _keystate;
      if ((uVar15 & 4) != 0) {
        _xxy = 1;
        _yyx = 2;
      }
      iVar23 = _yyx;
      if ((iVar23 == 0) && (iVar23 = _xxy, iVar23 == 0)) {
        _yyx = 2;
        _xxy = 2;
      }
    }
    for (iVar23 = 0; iVar23 < 0x32; iVar23 = iVar23 + 1) {
      local_584 = 0;
      do {
        iVar19 = _yyx;
        if (iVar19 == 1) {
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar19 = _tvb;
          iVar20 = __maska2;
          *(undefined1 *)(local_584 * 0x140 + iVar23 + iVar19 + 0xbb92) =
               *(undefined1 *)(iVar23 + local_584 * 0x32 + iVar20);
        }
        iVar19 = _yyx;
        if (iVar19 == 2) {
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar19 = _tvb;
          iVar20 = __maska1;
          *(undefined1 *)(local_584 * 0x140 + iVar23 + iVar19 + 0xbb92) =
               *(undefined1 *)(iVar23 + local_584 * 0x32 + iVar20);
        }
        local_584 = local_584 + 1;
      } while (local_584 < 0x32);
    }
    for (iVar23 = 0; iVar23 < 0x32; iVar23 = iVar23 + 1) {
      local_584 = 0;
      do {
        iVar19 = _xxy;
        if (iVar19 == 1) {
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar19 = _tvb;
          iVar20 = __maska2;
          *(undefined1 *)(local_584 * 0x140 + iVar23 + iVar19 + 0xbbde) =
               *(undefined1 *)(iVar23 + local_584 * 0x32 + iVar20);
        }
        iVar19 = _xxy;
        if (iVar19 == 2) {
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar19 = _tvb;
          iVar20 = __maska1;
          *(undefined1 *)(local_584 * 0x140 + iVar23 + iVar19 + 0xbbde) =
               *(undefined1 *)(iVar23 + local_584 * 0x32 + iVar20);
        }
        local_584 = local_584 + 1;
      } while (local_584 < 0x32);
    }
    for (iVar23 = 0; iVar23 < 0x8c; iVar23 = iVar23 + 1) {
      iVar19 = 0;
      do {
        iVar20 = __wycie;
        cVar1 = *(char *)(iVar23 + iVar19 * 0x8c + iVar20);
        if (cVar1 != -0x58) {
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar20 = _tvb;
          *(char *)(iVar19 * 0x140 + iVar23 + iVar20 + 0xd2a) = cVar1;
        }
        iVar19 = iVar19 + 1;
      } while (iVar19 < 0x8c);
    }
    iVar23 = _star;
    _xxx = iVar23;
    dVar27 = (double)Ram0005f5f0;
    if ((byte)(1.0 < dVar27 | (byte)((ushort)((ushort)NAN(dVar27) << 10) >> 8) |
              (byte)((ushort)((ushort)(dVar27 == 1.0) << 0xe) >> 8)) == 1) {
      _star = (int)ROUND(dVar27 + (double)(iVar23 + 6));
    }
    if (dVar27 < _DAT_00008cd0) {
      uVar18 = _star;
      uVar18 = _star;
      iVar23 = _star;
      _star = iVar23 + 6;
      uVar18 = _star;
      uVar18 = _star;
      uVar18 = _star;
    }
    iVar23 = _star;
    if (0x14 < iVar23) {
      _star = 0;
    }
    _xzx = 0;
    while (iVar23 = _xzx, iVar23 < 4) {
      for (local_584 = 0; local_584 < 0x32; local_584 = local_584 + 1) {
        iVar23 = 0;
        do {
          iVar19 = __dym;
          cVar1 = *(char *)(local_584 + iVar23 * 0x32 + iVar19);
          if (cVar1 != -1) {
            iVar19 = _xxx;
            iVar19 = iVar23 * 0x140 + 0x2a30 + local_584 + iVar19 * -0x140;
            if ((-1 < iVar19) && (iVar20 = _speed2, iVar20 + 0x122 < 0x140)) {
              iVar14 = _tvb;
              *(char *)(iVar19 + iVar20 + iVar14) = cVar1;
            }
          }
          dVar27 = (double)Ram0005f5f0;
          iVar19 = _xxx;
          _speed2 = (int)ROUND((dVar27 * (double)iVar19) / _DAT_00008cd8);
          iVar23 = iVar23 + 1;
        } while (iVar23 < 0x32);
      }
      uVar18 = _xxx;
      uVar18 = _xxx;
      iVar23 = _xxx;
      _xxx = iVar23 + 0x14;
      uVar18 = _xxx;
      uVar18 = _xxx;
      uVar18 = _xxx;
      uVar18 = _xzx;
      iVar23 = _xzx;
      _xzx = iVar23 + 1;
      uVar18 = _xzx;
      uVar18 = _xzx;
      uVar18 = _xzx;
    }
  }
  iVar23 = _sam;
  if (iVar23 == 1) {
    _ohno = 0x32;
    bVar12 = false;
    iVar23 = _keystate;
    if ((iVar23 != 4) && (iVar23 = _keystate, iVar23 != 8)) {
      bVar12 = true;
    }
    if (bVar12) {
      for (iVar23 = 0; iVar23 < 0x140; iVar23 = iVar23 + 1) {
        local_584 = 0;
        do {
          iVar14 = local_584 * 0x140 + iVar23;
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar19 = _tvb;
          iVar20 = __maska;
          *(undefined1 *)(iVar14 + iVar19 + 48000) = *(undefined1 *)(iVar14 + iVar20);
          local_584 = local_584 + 1;
        } while (local_584 < 0x32);
      }
    }
    uVar15 = _keystate;
    if ((uVar15 & 8) != 0) {
      for (iVar23 = 0; iVar23 < 0x140; iVar23 = iVar23 + 1) {
        local_584 = 0;
        do {
          iVar14 = local_584 * 0x140 + iVar23;
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar19 = _tvb;
          iVar20 = __maska1;
          *(undefined1 *)(iVar14 + iVar19 + 48000) = *(undefined1 *)(iVar14 + iVar20);
          local_584 = local_584 + 1;
        } while (local_584 < 0x32);
      }
    }
    uVar15 = _keystate;
    if ((uVar15 & 4) != 0) {
      for (iVar23 = 0; iVar23 < 0x140; iVar23 = iVar23 + 1) {
        local_584 = 0;
        do {
          iVar14 = local_584 * 0x140 + iVar23;
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar19 = _tvb;
          iVar20 = __maska2;
          *(undefined1 *)(iVar14 + iVar19 + 48000) = *(undefined1 *)(iVar14 + iVar20);
          local_584 = local_584 + 1;
        } while (local_584 < 0x32);
      }
    }
    iVar23 = _krw;
    if (0 < iVar23) {
      for (local_584 = 0; local_584 < 0x50; local_584 = local_584 + 1) {
        iVar23 = _wyc;
        if (2 < iVar23) {
          uVar18 = _blo1;
          iVar23 = _blo1;
          _blo1 = iVar23 + 1;
          uVar18 = _blo1;
          uVar18 = _blo1;
          uVar18 = _blo1;
        }
        iVar23 = _blo1;
        if (3 < iVar23) {
          _blo1 = 0;
        }
        iVar23 = 0;
        do {
          iVar19 = _blo1;
          if (2 < iVar19) {
            uVar18 = _blo;
            uVar18 = _blo;
            iVar19 = _blo;
            _blo = iVar19 + 5;
            uVar18 = _blo;
            uVar18 = _blo;
            uVar18 = _blo;
          }
          iVar19 = __krew1;
          iVar20 = iVar23 * 0x50 + local_584;
          cVar1 = *(char *)(iVar20 + iVar19);
          if (cVar1 != '\0') {
            iVar14 = local_584 + iVar23 * 0x140;
            uVar18 = _tvb;
            uVar18 = _tvb;
            iVar19 = _tvb;
            *(char *)(iVar14 + iVar19 + 0x39d0) = cVar1;
            iVar19 = __krew1;
            cVar1 = *(char *)(iVar20 + iVar19);
            if ((cVar1 != '\0') && (iVar19 = _blo, 0 < iVar19)) {
              uVar18 = _tvb;
              uVar18 = _tvb;
              iVar20 = _tvb;
              *(char *)(iVar19 + iVar14 + iVar20 + 0x39d0) = cVar1;
            }
          }
          iVar23 = iVar23 + 1;
        } while (iVar23 < 0x50);
        _blo = 0;
      }
    }
    iVar23 = _krw;
    if (1 < iVar23) {
      for (local_584 = 0; local_584 < 0x50; local_584 = local_584 + 1) {
        iVar23 = _wyc;
        if (2 < iVar23) {
          uVar18 = _blo1;
          iVar23 = _blo1;
          _blo1 = iVar23 + 1;
          uVar18 = _blo1;
          uVar18 = _blo1;
          uVar18 = _blo1;
        }
        iVar23 = _blo1;
        if (3 < iVar23) {
          _blo1 = 0;
        }
        local_580 = 0;
        do {
          iVar23 = _blo1;
          if (2 < iVar23) {
            uVar18 = _blo;
            uVar18 = _blo;
            iVar23 = _blo;
            _blo = iVar23 + 3;
            uVar18 = _blo;
            uVar18 = _blo;
            uVar18 = _blo;
          }
          iVar23 = __krew2;
          iVar19 = local_584 + local_580 * 0x50;
          cVar1 = *(char *)(iVar19 + iVar23);
          if (cVar1 != '\0') {
            uVar18 = _tvb;
            uVar18 = _tvb;
            iVar23 = _tvb;
            *(char *)(local_580 * 0x140 + local_584 + iVar23 + 0x708) = cVar1;
          }
          iVar23 = __krew1;
          cVar1 = *(char *)(iVar19 + iVar23);
          if ((cVar1 != '\0') && (iVar23 = _blo, 0 < iVar23)) {
            uVar18 = _tvb;
            uVar18 = _tvb;
            iVar19 = _tvb;
            *(char *)(local_580 * 0x140 + local_584 + iVar23 + iVar19 + 0x708) = cVar1;
          }
          local_580 = local_580 + 1;
        } while ((int)local_580 < 0x50);
        _blo = 0;
      }
    }
    iVar23 = _krw;
    if (2 < iVar23) {
      for (local_584 = 0; local_584 < 0x50; local_584 = local_584 + 1) {
        iVar23 = _wyc;
        if (2 < iVar23) {
          uVar18 = _blo1;
          iVar23 = _blo1;
          _blo1 = iVar23 + 1;
          uVar18 = _blo1;
          uVar18 = _blo1;
          uVar18 = _blo1;
        }
        iVar23 = _blo1;
        if (3 < iVar23) {
          _blo1 = 0;
        }
        local_580 = 0;
        do {
          iVar23 = _blo1;
          if (2 < iVar23) {
            uVar18 = _blo;
            uVar18 = _blo;
            iVar23 = _blo;
            _blo = iVar23 + 2;
            uVar18 = _blo;
            uVar18 = _blo;
            uVar18 = _blo;
          }
          iVar23 = __krew3;
          iVar19 = local_584 + local_580 * 0x50;
          cVar1 = *(char *)(iVar19 + iVar23);
          if (cVar1 != '\0') {
            uVar18 = _tvb;
            uVar18 = _tvb;
            iVar23 = _tvb;
            *(char *)(local_580 * 0x140 + local_584 + iVar23 + 20000) = cVar1;
          }
          iVar23 = __krew1;
          cVar1 = *(char *)(iVar19 + iVar23);
          if ((cVar1 != '\0') && (iVar23 = _blo, 0 < iVar23)) {
            uVar18 = _tvb;
            uVar18 = _tvb;
            iVar19 = _tvb;
            *(char *)(local_580 * 0x140 + local_584 + iVar23 + iVar19 + 20000) = cVar1;
          }
          local_580 = local_580 + 1;
        } while ((int)local_580 < 0x50);
        _blo = 0;
      }
    }
    iVar23 = _krw;
    if (3 < iVar23) {
      for (iVar23 = 0; iVar23 < 0x50; iVar23 = iVar23 + 1) {
        iVar19 = 0;
        do {
          iVar20 = __krew2;
          cVar1 = *(char *)(iVar19 * 0x50 + iVar23 + iVar20);
          if (cVar1 != '\0') {
            uVar18 = _tvb;
            uVar18 = _tvb;
            iVar20 = _tvb;
            "dane/reka.pcx"[iVar19 * 0x140 + iVar23 + iVar20] = cVar1;
          }
          iVar19 = iVar19 + 1;
        } while (iVar19 < 0x50);
      }
    }
    iVar23 = _krw;
    if (4 < iVar23) {
      for (iVar23 = 0; iVar23 < 0x50; iVar23 = iVar23 + 1) {
        iVar19 = 0;
        do {
          iVar20 = __krew1;
          cVar1 = *(char *)(iVar19 * 0x50 + iVar23 + iVar20);
          if (cVar1 != '\0') {
            uVar18 = _tvb;
            uVar18 = _tvb;
            iVar20 = _tvb;
            *(char *)(iVar19 * 0x140 + iVar23 + iVar20 + 22000) = cVar1;
          }
          iVar19 = iVar19 + 1;
        } while (iVar19 < 0x50);
      }
    }
    _blo1 = 0;
    for (iVar23 = 0; iVar23 < 0x140; iVar23 = iVar23 + 1) {
      iVar19 = 0;
      do {
        iVar20 = __dach;
        iVar14 = iVar19 * 0x140 + iVar23;
        cVar1 = *(char *)(iVar14 + iVar20);
        if (cVar1 != -1) {
          iVar20 = _tvb;
          *(char *)(iVar14 + iVar20) = cVar1;
        }
        iVar19 = iVar19 + 1;
      } while (iVar19 < 0x32);
    }
  }
  iVar23 = _sam;
  if (iVar23 == 0) {
    _ohno = 0;
    for (iVar23 = 0; iVar23 < 0x14; iVar23 = iVar23 + 1) {
      iVar19 = 0;
      do {
        iVar20 = __cel;
        cVar1 = *(char *)(iVar23 + iVar19 * 0x14 + iVar20);
        if (cVar1 != '\0') {
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar20 = _tvb;
          *(char *)(iVar19 * 0x140 + iVar23 + iVar20 + 0x7116) = cVar1;
        }
        iVar19 = iVar19 + 1;
      } while (iVar19 < 0x14);
    }
    for (iVar23 = 0; iVar23 < 100; iVar23 = iVar23 + 1) {
      local_584 = 0;
      while( true ) {
        uVar18 = _rach;
        uVar18 = _rach;
        iVar19 = _rach;
        if (99 - iVar19 <= local_584) break;
        iVar19 = __reka;
        cVar1 = *(char *)(iVar23 + local_584 * 100 + iVar19);
        if (cVar1 != -1) {
          uVar18 = Ram0005f8e0;
          uVar18 = Ram0005f8e0;
          iVar20 = Ram0005f8e0;
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar19 = _tvb;
          *(char *)(local_584 * 0x140 + iVar20 + iVar23 + iVar19 + 0x7f1c) = cVar1;
        }
        local_584 = local_584 + 1;
      }
    }
  }
  iVar23 = _pol;
  if ((0x1e < iVar23) && (iVar23 = _etap, iVar23 != 7)) {
    for (iVar23 = 0; iVar23 < 0x50; iVar23 = iVar23 + 1) {
      iVar19 = 0;
      do {
        iVar20 = __goni;
        cVar1 = *(char *)(iVar19 * 0x50 + iVar23 + iVar20);
        if (cVar1 != -1) {
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar20 = _tvb;
          *(char *)(iVar19 * 0x140 + iVar23 + iVar20 + 0x3a02) = cVar1;
        }
        iVar19 = iVar19 + 1;
      } while (iVar19 < 0x3c);
    }
  }
  iVar23 = _wyc;
  if (4 < iVar23) {
    _krw = 0;
  }
  if (5 < iVar23) {
    _wyc = 0;
    puVar5 = (uchar *)__wycie;
    _load_pcx__FPcPUcs("dane/wyc.pcx",puVar5,0x8c);
  }
  iVar23 = _wyc;
  if (iVar23 - 3U < 2) {
    puVar5 = (uchar *)__wycie;
    _load_pcx__FPcPUcs("dane/wyc2.pcx",puVar5,0x8c);
    for (local_584 = 0; local_584 < 0x8c; local_584 = local_584 + 1) {
      iVar23 = 0;
      do {
        iVar20 = __wycie;
        iVar19 = local_584 + iVar23 * 0x8c;
        cVar1 = *(char *)(iVar19 + iVar20);
        if (cVar1 != -0x58) {
          iVar17 = iVar23 * 0x140 + local_584;
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar20 = _tvb;
          *(char *)(iVar17 + iVar20 + 0xc80) = cVar1;
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar20 = _tvb;
          iVar14 = __wycie;
          *(undefined1 *)(iVar17 + iVar20 + 0xd16) = *(undefined1 *)(iVar19 + iVar14);
        }
        iVar23 = iVar23 + 1;
      } while (iVar23 < 0x8c);
    }
  }
  iVar23 = _wyc;
  if ((iVar23 < 2) && (iVar23 = _sam, iVar23 == 1)) {
    for (local_584 = 0; local_584 < 0x8c; local_584 = local_584 + 1) {
      iVar23 = 0;
      do {
        iVar20 = __wycie;
        iVar19 = local_584 + iVar23 * 0x8c;
        cVar1 = *(char *)(iVar19 + iVar20);
        if (cVar1 != -0x58) {
          iVar17 = iVar23 * 0x140 + local_584;
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar20 = _tvb;
          *(char *)(iVar17 + iVar20 + 0xc80) = cVar1;
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar20 = _tvb;
          iVar14 = __wycie;
          *(undefined1 *)(iVar17 + iVar20 + 0xd16) = *(undefined1 *)(iVar19 + iVar14);
        }
        iVar23 = iVar23 + 1;
      } while (iVar23 < 0x8c);
    }
  }
  iVar23 = _wyc;
  if ((iVar23 == 2) || (iVar23 == 5)) {
    puVar5 = (uchar *)__wycie;
    _load_pcx__FPcPUcs("dane/wyc1.pcx",puVar5,0x8c);
    for (local_584 = 0; local_584 < 0x8c; local_584 = local_584 + 1) {
      iVar23 = 0;
      do {
        iVar20 = __wycie;
        iVar19 = local_584 + iVar23 * 0x8c;
        cVar1 = *(char *)(iVar19 + iVar20);
        if (cVar1 != -0x58) {
          iVar17 = iVar23 * 0x140 + local_584;
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar20 = _tvb;
          *(char *)(iVar17 + iVar20 + 0xc80) = cVar1;
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar20 = _tvb;
          iVar14 = __wycie;
          *(undefined1 *)(iVar17 + iVar20 + 0xd16) = *(undefined1 *)(iVar19 + iVar14);
        }
        iVar23 = iVar23 + 1;
      } while (iVar23 < 0x8c);
    }
  }
  iVar23 = _wyc;
  if (0 < iVar23) {
    iVar19 = _wyf;
    _wyf = iVar19 + 1;
    if (2 < iVar19 + 1) {
      _wyf = 0;
      _wyc = iVar23 + 1;
    }
  }
  iVar23 = _ala;
  if (iVar23 == 1) {
    _ala = 0;
    uVar18 = _off_scr;
    _tvb = uVar18;
    _ran = 0;
    do {
      iVar23 = _blo1;
      _blo1 = iVar23 + 1;
      if (0 < iVar23 + 1) {
        iVar23 = _etap;
        if ((iVar23 != 7) || (iVar23 = _sam, iVar23 == 0)) {
          iVar23 = _tvb;
          iVar19 = _ran;
          *(undefined1 *)(iVar19 + iVar23) = 0xb0;
        }
        _blo1 = 0;
      }
      uVar18 = _ran;
      iVar23 = _ran;
      _ran = iVar23 + 1;
      uVar18 = _ran;
      uVar18 = _ran;
      uVar18 = _ran;
      iVar23 = _ran;
    } while (iVar23 < 64000);
  }
  iVar23 = _pol;
  if (iVar23 < 0x1f) {
LAB_0000d087:
    iVar23 = _fore;
    iVar19 = _object;
    uVar18 = _nic;
    *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    iVar23 = _pol;
    if (0x1e < iVar23) goto LAB_0000d0b2;
LAB_0000d2a0:
    iVar23 = _fore1;
    iVar19 = _object;
    uVar18 = _nic;
    *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
  }
  else {
    iVar23 = _wale;
    if (iVar23 == 0) {
      uVar18 = _cops;
      iVar23 = _cops;
      _cops = iVar23 + 1;
      uVar18 = _cops;
      uVar18 = _cops;
      uVar18 = _cops;
    }
    iVar23 = _cops;
    if (iVar23 < 0x15) {
      iVar23 = _cops1;
      _cops1 = iVar23 + 1;
      if (iVar23 + 1 == 1) {
        iVar23 = _fore;
        iVar19 = _object;
        uVar18 = __cop;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      }
      iVar23 = _cops1;
      if (iVar23 == 4) {
        iVar23 = _fore;
        iVar19 = _object;
        uVar18 = __cop1;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      }
      iVar23 = _cops1;
      if (iVar23 == 8) {
        iVar23 = _fore;
        iVar19 = _object;
        uVar18 = __cop;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      }
      iVar23 = _cops1;
      if (iVar23 == 0xc) {
        iVar23 = _fore;
        iVar19 = _object;
        uVar18 = __cop2;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      }
      iVar23 = _cops1;
      if (0xd < iVar23) {
        _cops1 = 0;
      }
    }
    iVar23 = _cops;
    if (0x28 < iVar23) {
      _cops = 0;
      puVar5 = (uchar *)__cop1;
      _load_pcx__FPcPUcs("dane/COP1.pcx",puVar5,0x80);
      puVar5 = (uchar *)__cop2;
      _load_pcx__FPcPUcs("dane/COP2.pcx",puVar5,0x80);
    }
    iVar23 = _cops;
    if (iVar23 == 0x14) {
      _cops = 0x15;
      puVar5 = (uchar *)__cop1;
      _load_pcx__FPcPUcs("dane/COPs.pcx",puVar5,0x80);
      puVar5 = (uchar *)__cop2;
      _load_pcx__FPcPUcs("dane/COPs1.pcx",puVar5,0x80);
      iVar23 = _fore;
      iVar19 = _object;
      uVar18 = __cop1;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _cops;
    if (iVar23 == 0x18) {
      iVar23 = _fore;
      iVar19 = _object;
      uVar18 = __cop2;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _cops;
    if (iVar23 == 0x1c) {
      iVar23 = _fore;
      iVar19 = _object;
      uVar18 = __cop1;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _cops;
    if (iVar23 == 0x20) {
      iVar23 = _fore;
      iVar19 = _object;
      uVar18 = __cop;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pol;
    if (iVar23 < 0x1f) goto LAB_0000d087;
LAB_0000d0b2:
    iVar23 = _wale;
    if (iVar23 == 0) {
      uVar18 = _copsh;
      iVar23 = _copsh;
      _copsh = iVar23 + 1;
      uVar18 = _copsh;
      uVar18 = _copsh;
      uVar18 = _copsh;
    }
    iVar23 = _copsh;
    if (iVar23 < 0x15) {
      iVar23 = _copsh1;
      _copsh1 = iVar23 + 1;
      if (iVar23 + 1 == 1) {
        iVar23 = _fore1;
        iVar19 = _object;
        uVar18 = __cop;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      }
      iVar23 = _copsh1;
      if (iVar23 == 4) {
        iVar23 = _fore1;
        iVar19 = _object;
        uVar18 = __cop1;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      }
      iVar23 = _copsh1;
      if (iVar23 == 8) {
        iVar23 = _fore1;
        iVar19 = _object;
        uVar18 = __cop;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      }
      iVar23 = _copsh1;
      if (iVar23 == 0xc) {
        iVar23 = _fore1;
        iVar19 = _object;
        uVar18 = __cop2;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      }
      iVar23 = _copsh1;
      if (0xd < iVar23) {
        _copsh1 = 0;
      }
    }
    iVar23 = _copsh;
    if (0x28 < iVar23) {
      _copsh = 0;
      puVar5 = (uchar *)__cop1;
      _load_pcx__FPcPUcs("dane/COP1.pcx",puVar5,0x80);
      puVar5 = (uchar *)__cop2;
      _load_pcx__FPcPUcs("dane/COP2.pcx",puVar5,0x80);
    }
    iVar23 = _copsh;
    if (iVar23 == 0x14) {
      _copsh = 0x15;
      puVar5 = (uchar *)__cop1;
      _load_pcx__FPcPUcs("dane/COPs.pcx",puVar5,0x80);
      puVar5 = (uchar *)__cop2;
      _load_pcx__FPcPUcs("dane/COPs1.pcx",puVar5,0x80);
      iVar23 = _fore1;
      iVar19 = _object;
      uVar18 = __cop1;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _copsh;
    if (iVar23 == 0x18) {
      iVar23 = _fore1;
      iVar19 = _object;
      uVar18 = __cop2;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _copsh;
    if (iVar23 == 0x1c) {
      iVar23 = _fore1;
      iVar19 = _object;
      uVar18 = __cop1;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _copsh;
    if (iVar23 == 0x20) {
      iVar23 = _fore1;
      iVar19 = _object;
      uVar18 = __cop;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _pol;
    if (iVar23 < 0x1f) goto LAB_0000d2a0;
  }
  iVar23 = _polz;
  if (10 < iVar23) {
    iVar23 = _foze1;
    _foze1 = iVar23 + 1;
    if (1 < iVar23 + 1) {
      uVar18 = _faza;
      iVar23 = _faza;
      _faza = iVar23 + 1;
      uVar18 = _faza;
      uVar18 = _faza;
      uVar18 = _faza;
      _foze1 = 0;
    }
    iVar23 = _sam;
    if ((iVar23 == 1) && (iVar23 = _faza, iVar23 == 1)) {
      uVar18 = _krw;
      iVar23 = _krw;
      _krw = iVar23 + 1;
      uVar18 = _krw;
      uVar18 = _krw;
      uVar18 = _krw;
    }
    iVar23 = _bron;
    if (iVar23 < 5) {
      iVar23 = _faza;
      if (iVar23 == 1) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/COPu.pcx",puVar5,0x80);
      }
      iVar23 = _faza;
      if (iVar23 == 2) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/COPu1.pcx",puVar5,0x80);
      }
      iVar23 = _faza;
      if (iVar23 == 3) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/COPu2.pcx",puVar5,0x80);
      }
      iVar23 = _faza;
      if (iVar23 == 4) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/COPu3.pcx",puVar5,0x80);
      }
      iVar23 = _faza;
      if (iVar23 == 5) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/COPu4.pcx",puVar5,0x80);
      }
    }
    iVar23 = _bron;
    if (iVar23 == 5) {
      iVar23 = _faza;
      if (iVar23 == 1) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/firemen.pcx",puVar5,0x80);
      }
      iVar23 = _faza;
      if (iVar23 == 2) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/firemen1.pcx",puVar5,0x80);
      }
      iVar23 = _faza;
      if (iVar23 == 3) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/firemen.pcx",puVar5,0x80);
      }
      iVar23 = _faza;
      if (iVar23 == 4) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/firemen1.pcx",puVar5,0x80);
      }
      iVar23 = _faza;
      if (iVar23 == 5) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/firemen.pcx",puVar5,0x80);
      }
    }
    iVar23 = _bron;
    if (iVar23 == 6) {
      iVar23 = _faza;
      if (iVar23 == 1) {
        _endra = 1;
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/flak1.pcx",puVar5,0x80);
        iVar23 = _bron;
        if ((iVar23 == 6) ||
           (((iVar23 = _sam, iVar23 == 3 && (iVar23 = _sose, iVar23 == 1)) &&
            (iVar23 = _etap, iVar23 == 7)))) {
          _load_sample("dane/wav/bum.wav");
          _the_sample = spl_06;
          iVar19 = _pitch;
          iVar23 = _pan;
          _play_sample(spl_06,0xff,iVar23,iVar19,0);
        }
      }
      iVar23 = _faza;
      if (iVar23 == 2) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/flak2.pcx",puVar5,0x80);
      }
      iVar23 = _faza;
      if (iVar23 == 3) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/flak3.pcx",puVar5,0x80);
      }
      iVar23 = _faza;
      if (iVar23 == 4) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/flak4.pcx",puVar5,0x80);
      }
      iVar23 = _faza;
      if (iVar23 == 5) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/flak5.pcx",puVar5,0x80);
      }
    }
    iVar23 = _faza;
    if (5 < iVar23) {
      puVar5 = (uchar *)__cop;
      _load_pcx__FPcPUcs("dane/COP.pcx",puVar5,0x80);
      _fazer1 = 0;
      iVar23 = _bron;
      if (iVar23 == 6) {
        _faza = 0;
      }
      _polz = 0;
      iVar23 = _pol;
      _pol = iVar23 + -5;
      if (iVar23 + -5 < 0x1f) {
        _pol = 0;
      }
      iVar23 = _fore;
      iVar19 = _object;
      uVar18 = _nic;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      dVar3 = _DAT_00008ce8;
      dVar2 = _DAT_00008ce0;
      iVar23 = _forf;
      dVar27 = (double)Ram0005f5b0;
      *(int *)(iVar19 + iVar23 * 0x1c) = (int)ROUND(dVar27 * _DAT_00008ce0 + _DAT_00008ce8);
      dVar27 = (double)Ram0005f5b8;
      *(int *)(iVar19 + 4 + iVar23 * 0x1c) = (int)ROUND(dVar2 * dVar27 + dVar3);
      _oneh = 0;
      iVar23 = _glin;
      _glin = iVar23 + 1;
      if (6 < iVar23 + 1) {
        _glin = 1;
      }
      iVar23 = _glin;
      Ram0005f5b8 = (double)*(int *)(&_pozycja2 + iVar23 * 4);
      Ram0005f5b0 = (double)*(int *)(&_pozycja1 + iVar23 * 4);
    }
    iVar23 = _fore;
    iVar19 = _object;
    uVar18 = __cop;
    *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
  }
  iVar23 = _polz1;
  if (10 < iVar23) {
    iVar23 = _foze;
    _foze = iVar23 + 1;
    if (1 < iVar23 + 1) {
      uVar18 = _faza11;
      iVar23 = _faza11;
      _faza11 = iVar23 + 1;
      uVar18 = _faza11;
      uVar18 = _faza11;
      uVar18 = _faza11;
      _foze = 0;
    }
    iVar23 = _sam;
    if ((iVar23 == 1) && (iVar23 = _faza, iVar23 == 1)) {
      uVar18 = _krw;
      iVar23 = _krw;
      _krw = iVar23 + 1;
      uVar18 = _krw;
      uVar18 = _krw;
      uVar18 = _krw;
    }
    iVar23 = _bron;
    if (iVar23 == 5) {
LAB_0000d7d6:
      iVar23 = _faza11;
      if (iVar23 == 1) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/firemen.pcx",puVar5,0x80);
      }
      iVar23 = _faza11;
      if (iVar23 == 2) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/firemen1.pcx",puVar5,0x80);
      }
      iVar23 = _faza11;
      if (iVar23 == 3) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/firemen.pcx",puVar5,0x80);
      }
      iVar23 = _faza11;
      if (iVar23 == 4) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/firemen1.pcx",puVar5,0x80);
      }
      iVar23 = _faza11;
      if (iVar23 == 5) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/firemen.pcx",puVar5,0x80);
      }
    }
    else {
      iVar23 = _faza11;
      if (iVar23 == 1) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/COPu.pcx",puVar5,0x80);
      }
      iVar23 = _faza11;
      if (iVar23 == 2) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/COPu1.pcx",puVar5,0x80);
      }
      iVar23 = _faza11;
      if (iVar23 == 3) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/COPu2.pcx",puVar5,0x80);
      }
      iVar23 = _faza11;
      if (iVar23 == 4) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/COPu3.pcx",puVar5,0x80);
      }
      iVar23 = _faza11;
      if (iVar23 == 5) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/COPu4.pcx",puVar5,0x80);
      }
      iVar23 = _bron;
      if (iVar23 == 5) goto LAB_0000d7d6;
    }
    iVar23 = _bron;
    if (iVar23 == 6) {
      iVar23 = _faza11;
      if (iVar23 == 1) {
        _endra = 1;
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/flak1.pcx",puVar5,0x80);
        iVar23 = _bron;
        if ((iVar23 == 6) ||
           (((iVar23 = _sam, iVar23 == 3 && (iVar23 = _sose, iVar23 == 1)) &&
            (iVar23 = _etap, iVar23 == 7)))) {
          _load_sample("dane/wav/bum.wav");
          _the_sample = spl_07;
          iVar19 = _pitch;
          iVar23 = _pan;
          _play_sample(spl_07,0xff,iVar23,iVar19,0);
        }
      }
      iVar23 = _faza11;
      if (iVar23 == 2) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/flak2.pcx",puVar5,0x80);
      }
      iVar23 = _faza11;
      if (iVar23 == 3) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/flak3.pcx",puVar5,0x80);
      }
      iVar23 = _faza11;
      if (iVar23 == 4) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/flak4.pcx",puVar5,0x80);
      }
      iVar23 = _faza11;
      if (iVar23 == 5) {
        puVar5 = (uchar *)__cop;
        _load_pcx__FPcPUcs("dane/flak5.pcx",puVar5,0x80);
      }
    }
    iVar23 = _faza11;
    if (5 < iVar23) {
      puVar5 = (uchar *)__cop;
      _load_pcx__FPcPUcs("dane/COP.pcx",puVar5,0x80);
      _fazer = 0;
      _faza11 = 0;
      _polz1 = 0;
      iVar23 = _sam;
      if (iVar23 == 1) {
        uVar18 = _krw;
        iVar23 = _krw;
        _krw = iVar23 + 1;
        uVar18 = _krw;
        uVar18 = _krw;
        uVar18 = _krw;
      }
      iVar23 = _pol;
      _pol = iVar23 + -5;
      if (iVar23 + -5 < 0x1f) {
        _pol = 0;
      }
      iVar23 = _fore1;
      iVar19 = _object;
      uVar18 = _nic;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      dVar3 = _DAT_00008ce8;
      dVar2 = _DAT_00008ce0;
      iVar23 = _forf1;
      dVar27 = (double)Ram0005f5e0;
      *(int *)(iVar19 + iVar23 * 0x1c) = (int)ROUND(dVar27 * _DAT_00008ce0 + _DAT_00008ce8);
      dVar27 = (double)Ram0005f5e8;
      *(int *)(iVar19 + 4 + iVar23 * 0x1c) = (int)ROUND(dVar2 * dVar27 + dVar3);
      iVar23 = _glin1;
      _glin1 = iVar23 + -1;
      if (iVar23 + -1 < 1) {
        _glin1 = 6;
      }
      iVar23 = _glin1;
      Ram0005f5e8 = (double)*(int *)(&_pozycja2 + iVar23 * 4);
      Ram0005f5e0 = (double)*(int *)(&_pozycja1 + iVar23 * 4);
    }
    iVar23 = _fore1;
    iVar19 = _object;
    uVar18 = __cop;
    *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
  }
  dVar2 = _DAT_00008ce8;
  dVar27 = _DAT_00008ce0;
  iVar23 = _etap;
  if ((iVar23 == 2) && (iVar23 = _infor, iVar23 == 1)) {
    iVar23 = _limu;
    iVar19 = _object;
    dVar4 = (double)Ram0005f5d0;
    *(int *)(iVar19 + iVar23 * 0x1c) = (int)ROUND(dVar4 * _DAT_00008ce0 + _DAT_00008ce8);
    dVar3 = (double)Ram0005f5c8;
    *(int *)(iVar19 + 4 + iVar23 * 0x1c) = (int)ROUND(dVar27 * dVar3 + dVar2);
    iVar23 = _kira;
    if (iVar23 == 0) {
      Ram0005f5d0 = _DAT_00008cf0 + dVar4;
    }
    if (iVar23 == 1) {
      Ram0005f5c8 = dVar3 - _DAT_00008cf0;
    }
    if (iVar23 == 2) {
      dVar27 = (double)Ram0005f5d0;
      Ram0005f5d0 = dVar27 - _DAT_00008cf0;
    }
    if (iVar23 == 3) {
      dVar27 = (double)Ram0005f5c8;
      Ram0005f5c8 = _DAT_00008cf0 + dVar27;
    }
    dVar27 = (double)Ram0005f5c8;
    if (((byte)(_DAT_00008cf8 < dVar27 |
                (byte)((ushort)((ushort)(NAN(_DAT_00008cf8) || NAN(dVar27)) << 10) >> 8) |
               (byte)((ushort)((ushort)(_DAT_00008cf8 == dVar27) << 0xe) >> 8)) == 1) &&
       (iVar23 == 3)) {
      _kira = 0;
    }
    dVar27 = (double)Ram0005f5d0;
    if ((dVar27 < _DAT_00008c90) && (iVar23 = _kira, iVar23 == 2)) {
      Ram0005f5d0 = _DAT_00008d00 + dVar27;
      _kira = 3;
    }
    dVar27 = (double)Ram0005f5d0;
    if (((byte)(_DAT_00008d08 < dVar27 |
                (byte)((ushort)((ushort)(NAN(_DAT_00008d08) || NAN(dVar27)) << 10) >> 8) |
               (byte)((ushort)((ushort)(_DAT_00008d08 == dVar27) << 0xe) >> 8)) == 1) &&
       (iVar23 = _kira, iVar23 == 0)) {
      Ram0005f5d0 = dVar27 - _DAT_00008d00;
      _kira = 1;
    }
    dVar27 = (double)Ram0005f5c8;
    if ((dVar27 < _DAT_00008d10) && (iVar23 = _kira, iVar23 == 1)) {
      Ram0005f5c8 = _DAT_00008d00 + dVar27;
      _kira = 2;
    }
  }
  iVar23 = _bum;
  if ((0x8c < iVar23) && (iVar23 = _etap, iVar23 != 3)) {
    _texty = 9;
    _bum = 0;
  }
  iVar23 = _bum;
  if (0 < iVar23) {
    _bum = iVar23 + 1;
  }
  iVar23 = _zycie;
  if (0x50 < iVar23) {
    uVar18 = _akct;
    uVar18 = _akct;
    iVar23 = _akct;
    _akct = iVar23 + 3;
    uVar18 = _akct;
    uVar18 = _akct;
    uVar18 = _akct;
    iVar23 = _taka;
    _taka = iVar23 + 1;
    if (iVar23 + 1 == 1) {
      puVar5 = (uchar *)__blod;
      _load_pcx__FPcPUcs("dane/blod.pcx",puVar5,0x140);
    }
    iVar23 = _taka;
    if (iVar23 == 3) {
      _taka = 0xffffffff;
      puVar5 = (uchar *)__blod;
      _load_pcx__FPcPUcs("dane/blod1.pcx",puVar5,0x140);
    }
    for (iVar23 = 0; iVar23 < 0x140; iVar23 = iVar23 + 1) {
      iVar20 = 0;
      iVar19 = _akct;
      if (0 < iVar19) {
        do {
          iVar19 = _tvb;
          *(undefined1 *)(iVar20 * 0x140 + iVar23 + iVar19) = 0xb0;
          iVar20 = iVar20 + 1;
          iVar19 = _akct;
        } while (iVar20 < iVar19);
      }
    }
    for (iVar23 = 0; iVar23 < 0x140; iVar23 = iVar23 + 1) {
      iVar19 = 0;
      do {
        iVar20 = __blod;
        cVar1 = *(char *)(iVar19 * 0x140 + iVar23 + iVar20);
        if (cVar1 != -1) {
          iVar14 = _akct;
          iVar20 = _tvb;
          *(char *)((iVar14 + iVar19) * 0x140 + iVar23 + iVar20) = cVar1;
        }
        iVar19 = iVar19 + 1;
      } while (iVar19 < 0x14);
    }
  }
  iVar23 = _etap;
  if ((iVar23 == 3) && (iVar23 = _mina, 0 < iVar23)) {
    for (local_584 = 0; local_584 < 0x46; local_584 = local_584 + 1) {
      iVar23 = 0;
      do {
        iVar19 = _licz;
        if (*(char *)(iVar23 * 0x46 + local_584 + iVar19) != '\0') {
          uVar18 = _tvb;
          uVar18 = _tvb;
          iVar20 = _tvb;
          *(undefined1 *)(iVar23 * 0x140 + local_584 + iVar20 + 0xfa) =
               *(undefined1 *)(iVar23 * 0x46 + local_584 + iVar19);
        }
        iVar23 = iVar23 + 1;
      } while (iVar23 < 0x46);
    }
  }
  dVar2 = _DAT_00008ce8;
  dVar27 = _DAT_00008ce0;
  _fiz = 0;
  iVar23 = _etap;
  if (iVar23 == 6) {
    iVar23 = _pro;
    iVar20 = _object;
    iVar23 = iVar23 * 0x1c;
    dVar3 = (double)Ram0005d0bc;
    *(int *)(iVar20 + iVar23) = (int)ROUND(dVar3 * _DAT_00008ce0 + _DAT_00008ce8);
    dVar3 = (double)Ram0005d0b4;
    *(int *)(iVar20 + 4 + iVar23) = (int)ROUND(dVar27 * dVar3 + dVar2);
    iVar19 = _odpr;
    if (iVar19 < 0x14) {
      iVar14 = _ruchu;
      _ruchu = iVar14 + 1;
      iVar19 = _fifi;
      if (iVar19 < 5) {
        if (iVar14 + 1 == 1) {
          uVar18 = __ter1;
          *(undefined4 *)(iVar20 + 0x10 + iVar23) = uVar18;
        }
        iVar23 = _ruchu;
        if (iVar23 == 6) {
          iVar23 = _pro;
          iVar19 = _object;
          uVar18 = __ter;
          *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
        }
        iVar23 = _ruchu;
        if (iVar23 == 0xc) {
          iVar23 = _pro;
          iVar19 = _object;
          uVar18 = __ter2;
          *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
        }
        iVar23 = _ruchu;
        if (iVar23 == 0x12) {
          iVar23 = _pro;
          iVar19 = _object;
          uVar18 = __ter;
          *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
        }
      }
      iVar23 = _fifi;
      if (iVar23 == 5) {
        iVar23 = _ruchu;
        if (iVar23 == 1) {
          iVar23 = _pro;
          iVar19 = _object;
          uVar18 = __ter4;
          *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
        }
        iVar23 = _ruchu;
        if (iVar23 == 6) {
          iVar23 = _pro;
          iVar19 = _object;
          uVar18 = __ter5;
          *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
          _load_sample("dane/wav/dubeltow.wav");
          _the_sample = spl_08;
          iVar23 = _pan;
          _play_sample(spl_08,0xff,iVar23,1000,0);
        }
        iVar23 = _ruchu;
        if (iVar23 == 0xc) {
          iVar23 = _pro;
          iVar19 = _object;
          uVar18 = __ter4;
          *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
        }
        iVar23 = _ruchu;
        if (iVar23 == 0x12) {
          iVar23 = _pro;
          iVar19 = _object;
          uVar18 = __ter;
          *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
        }
      }
      iVar23 = _ruchu;
      if (iVar23 == 0x17) {
        _ruchu = 0;
        iVar23 = _fifi;
        if (iVar23 == 5) {
          _fifi = 0;
        }
        uVar18 = _fifi;
        iVar23 = _fifi;
        _fifi = iVar23 + 1;
        uVar18 = _fifi;
        uVar18 = _fifi;
        uVar18 = _fifi;
      }
      iVar23 = _odpr;
      if (iVar23 < 0x14) goto LAB_0000e40d;
    }
    iVar23 = _smier;
    if (iVar23 == 0x14) {
      iVar23 = _ruchu;
      _ruchu = iVar23 + 1;
      if (iVar23 + 1 == 1) {
        iVar23 = _pro;
        iVar19 = _object;
        *(undefined4 *)(iVar19 + 0x14 + iVar23 * 0x1c) = 1;
        puVar5 = (uchar *)__ter;
        _load_pcx__FPcPUcs("dane/tr1.pcx",puVar5,0x80);
        _load_sample("dane/wav/bum.wav");
        _the_sample = spl_09;
        iVar19 = _pitch;
        iVar23 = _pan;
        _play_sample(spl_09,0xff,iVar23,iVar19,0);
        iVar19 = _pitch;
        iVar23 = _pan;
        pvVar9 = (void *)_the_sample;
        _play_sample(pvVar9,0xff,iVar23,iVar19,0);
        iVar19 = _pitch;
        iVar23 = _pan;
        pvVar9 = (void *)_the_sample;
        _play_sample(pvVar9,0xff,iVar23,iVar19,0);
        iVar19 = _pitch;
        iVar23 = _pan;
        pvVar9 = (void *)_the_sample;
        _play_sample(pvVar9,0xff,iVar23,iVar19,0);
      }
      iVar23 = _ruchu;
      if (iVar23 == 5) {
        puVar5 = (uchar *)__ter;
        _load_pcx__FPcPUcs("dane/tr2.pcx",puVar5,0x80);
      }
      iVar23 = _ruchu;
      if (iVar23 == 10) {
        puVar5 = (uchar *)__ter;
        _load_pcx__FPcPUcs("dane/tr3.pcx",puVar5,0x80);
      }
      iVar23 = _ruchu;
      if (iVar23 == 0xf) {
        puVar5 = (uchar *)__ter;
        _load_pcx__FPcPUcs("dane/tr4.pcx",puVar5,0x80);
      }
      iVar23 = _ruchu;
      if (iVar23 == 0x14) {
        puVar5 = (uchar *)__ter;
        _load_pcx__FPcPUcs("dane/tr5.pcx",puVar5,0x80);
      }
      iVar23 = _ruchu;
      if (iVar23 == 0x19) {
        puVar5 = (uchar *)__ter;
        _load_pcx__FPcPUcs("dane/tr6.pcx",puVar5,0x80);
      }
      iVar23 = _ruchu;
      if (iVar23 == 0x1e) {
        _smier = 0x19;
        puVar5 = (uchar *)__ter;
        _load_pcx__FPcPUcs("dane/tr7.pcx",puVar5,0x80);
      }
      iVar23 = _pro;
      iVar19 = _object;
      uVar18 = __ter;
      *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
    }
    iVar23 = _odpr;
    if ((0x13 < iVar23) && (iVar23 = _smier, iVar23 < 0x14)) {
      uVar18 = _ruchu;
      iVar23 = _ruchu;
      _ruchu = iVar23 + 1;
      uVar18 = _ruchu;
      uVar18 = _ruchu;
      uVar18 = _ruchu;
      pvVar9 = (void *)_termi;
      _stop_sample(pvVar9);
      iVar23 = _ruchu;
      if (iVar23 == 1) {
        iVar23 = _pro;
        iVar19 = _object;
        uVar18 = __ter;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      }
      iVar23 = _ruchu;
      if (iVar23 == 2) {
        iVar23 = _pro;
        iVar19 = _object;
        uVar18 = __ter1;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      }
      iVar23 = _ruchu;
      if (iVar23 == 3) {
        iVar23 = _pro;
        iVar19 = _object;
        uVar18 = __ter2;
        *(undefined4 *)(iVar19 + 0x10 + iVar23 * 0x1c) = uVar18;
      }
      iVar23 = _ruchu;
      if (2 < iVar23) {
        _ruchu = 0;
        iVar23 = _smier;
        iVar23 = iVar23 + 1;
        _smier = iVar23;
        if (iVar23 == 0x14) {
          _ruchu = 0;
        }
        if (iVar23 == 10) {
          _load_sample("dane/wav/back.wav");
          _the_sample = spl_10;
          iVar19 = _pitch;
          iVar23 = _pan;
          _play_sample(spl_10,0xff,iVar23,iVar19,0);
          iVar19 = _pitch;
          iVar23 = _pan;
          pvVar9 = (void *)_the_sample;
          _play_sample(pvVar9,0xff,iVar23,iVar19,0);
          iVar19 = _pitch;
          iVar23 = _pan;
          pvVar9 = (void *)_the_sample;
          _play_sample(pvVar9,0xff,iVar23,iVar19,0);
          iVar19 = _pitch;
          iVar23 = _pan;
          pvVar9 = (void *)_the_sample;
          _play_sample(pvVar9,0xff,iVar23,iVar19,0);
        }
      }
    }
  }
LAB_0000e40d:
  iVar23 = _ziemia;
  if (0 < iVar23) {
    _ziemia = iVar23 + 1;
  }
  iVar23 = _ziemia;
  if (iVar23 == 2) {
    _fazyz = 4;
  }
  if (iVar23 == 3) {
    _fazyz = 0xfffffffe;
  }
  if (iVar23 == 4) {
    _fazyz = 2;
  }
  if (iVar23 == 5) {
    _fazyz = 0xffffffff;
  }
  if (iVar23 == 6) {
    _fazyz = 4;
  }
  if (6 < iVar23) {
    _ziemia = 0;
    _fazyz = 0;
  }
  iVar23 = _smier;
  if ((((0x18 < iVar23) && (iVar23 = _iki3, 5 < iVar23)) && (iVar23 = _texty, iVar23 == 0)) &&
     (iVar23 = _etap, iVar23 == 6)) {
    _texty = 9;
  }
  _jest = 0;
  _raz = 0;
  iVar23 = _sam;
  if (0 < iVar23) {
    iVar23 = _czas;
    _czas = iVar23 + 1;
    if (5 < iVar23 + 1) {
      pvVar9 = (void *)_moto;
      _stop_sample(pvVar9);
      iVar19 = _sep;
      iVar23 = _pan;
      pvVar9 = (void *)_moto;
      _play_sample(pvVar9,0xff,iVar23,iVar19 + 1000,-1);
      _czas = 0;
    }
  }
  return;
}

