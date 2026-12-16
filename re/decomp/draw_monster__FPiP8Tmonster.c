// _draw_monster__FPiP8Tmonster @ 0000ee6c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _draw_monster__FPiP8Tmonster(int *buf,void *mon)

{
  uint uVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  uchar *puVar6;
  double *pdVar7;
  undefined4 uVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined1 *puVar14;
  double dVar15;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  iVar4 = *(int *)((int)mon + 0x10);
  uVar8 = _x;
  uVar8 = _x;
  iVar13 = _x;
  uVar8 = _y;
  uVar8 = _y;
  iVar11 = _y;
  dVar15 = _atan2((double)(*(int *)((int)mon + 4) - iVar11),(double)(*(int *)mon - iVar13));
  iVar13 = (int)ROUND((dVar15 - _DAT_0000ee40) / _DAT_0000ee48);
  if (iVar13 < 0) {
    iVar13 = iVar13 + 0x780;
  }
  else if (0x780 < iVar13) {
    iVar13 = iVar13 + -0x780;
  }
  iVar11 = _view_angle;
  iVar9 = iVar13 - iVar11;
  if (0x1b6 < iVar9 + 0xdbU) {
    iVar9 = iVar13 + -0x3c0;
    if (iVar9 < 0) {
      iVar9 = iVar13 + 0x3c0;
    }
    iVar13 = iVar11 + -0x3c0;
    if (iVar13 < 0) {
      iVar13 = iVar11 + 0x3c0;
    }
    iVar9 = iVar9 - iVar13;
    if (0x1b6 < iVar9 + 0xdbU) {
      return;
    }
  }
  uVar10 = iVar9 + 0xa0;
  if ((int)uVar10 < 0x140) {
    if ((int)uVar10 < 0) {
      pdVar7 = (double *)_cos_table;
      dVar15 = *pdVar7;
    }
    else {
      iVar13 = _cos_table;
      dVar15 = *(double *)(iVar13 + uVar10 * 8);
    }
  }
  else {
    iVar13 = _cos_table;
    dVar15 = *(double *)(iVar13 + 0x9f8);
  }
  iVar13 = (int)ROUND(_DAT_0000ee50 * (dVar15 / (double)iVar4));
  local_38 = iVar13 * 3;
  if (0xff < local_38) {
    local_38 = 0xff;
  }
  iVar4 = (int)ROUND(_DAT_0000ee58 / (double)iVar13);
  iVar11 = _frames;
  if (iVar11 % 10 == 0) {
    *(int *)((int)mon + 8) = -*(int *)((int)mon + 8);
  }
  iVar11 = _view_angle;
  for (iVar11 = (iVar11 - *(int *)((int)mon + 0xc)) + -0xf0; iVar11 < 0; iVar11 = iVar11 + 0x780) {
  }
  if (*(byte *)((int)mon + 0x1c) < 2) {
    iVar9 = _lud;
    if ((&_ludzi)[iVar9] != 0) goto LAB_0000f8c4;
    if (iVar11 < 0x1e0) {
      if (*(int *)((int)mon + 8) == 1) {
        uVar8 = _m_side1;
        *(undefined4 *)((int)mon + 0x14) = uVar8;
      }
      else {
        uVar8 = _m_side2;
LAB_0000f8a1:
        *(undefined4 *)((int)mon + 0x14) = uVar8;
      }
LAB_0000f8a7:
      local_1c = (int)ROUND(_DAT_0000ee58 / (double)iVar13);
    }
    else {
      if (iVar11 - 0x1e0U < 0x1e0) {
        if (*(int *)((int)mon + 8) == 1) {
          uVar8 = _m_front1;
          *(undefined4 *)((int)mon + 0x14) = uVar8;
        }
        else {
          uVar8 = _m_front2;
          *(undefined4 *)((int)mon + 0x14) = uVar8;
        }
        goto LAB_0000f8a7;
      }
      if (iVar11 - 0x3c0U < 0x1e0) {
        if (*(int *)((int)mon + 8) == 1) {
          uVar8 = _m_side1;
          *(undefined4 *)((int)mon + 0x14) = uVar8;
        }
        else {
          uVar8 = _m_side2;
          *(undefined4 *)((int)mon + 0x14) = uVar8;
        }
        local_1c = -(int)ROUND(_DAT_0000ee58 / (double)iVar13);
      }
      else if (iVar11 - 0x5a0U < 0x1e1) {
        if (*(int *)((int)mon + 8) != 1) {
          uVar8 = _m_back2;
          goto LAB_0000f8a1;
        }
        uVar8 = _m_back1;
        *(undefined4 *)((int)mon + 0x14) = uVar8;
        goto LAB_0000f8a7;
      }
    }
LAB_0000f8c4:
    iVar9 = _lud;
    if ((&_ludzi)[iVar9] != 1) goto LAB_0000f9f4;
    if (iVar11 < 0x1e0) {
      if (*(int *)((int)mon + 8) == 1) {
        uVar8 = _n_side1;
        *(undefined4 *)((int)mon + 0x14) = uVar8;
      }
      else {
        uVar8 = _n_side2;
LAB_0000f9d1:
        *(undefined4 *)((int)mon + 0x14) = uVar8;
      }
    }
    else if (iVar11 - 0x1e0U < 0x1e0) {
      if (*(int *)((int)mon + 8) == 1) {
        uVar8 = _n_front1;
        *(undefined4 *)((int)mon + 0x14) = uVar8;
      }
      else {
        uVar8 = _n_front2;
        *(undefined4 *)((int)mon + 0x14) = uVar8;
      }
    }
    else {
      if (iVar11 - 0x3c0U < 0x1e0) {
        if (*(int *)((int)mon + 8) == 1) {
          uVar8 = _n_side1;
          *(undefined4 *)((int)mon + 0x14) = uVar8;
        }
        else {
          uVar8 = _n_side2;
          *(undefined4 *)((int)mon + 0x14) = uVar8;
        }
        local_1c = -(int)ROUND(_DAT_0000ee58 / (double)iVar13);
        goto LAB_0000f9f4;
      }
      if (0x1e0 < iVar11 - 0x5a0U) goto LAB_0000f9f4;
      if (*(int *)((int)mon + 8) != 1) {
        uVar8 = _n_back2;
        goto LAB_0000f9d1;
      }
      uVar8 = _n_back1;
      *(undefined4 *)((int)mon + 0x14) = uVar8;
    }
  }
  else {
    iVar9 = _monster;
    iVar11 = _lud;
    cVar2 = *(char *)(iVar9 + 0x1c + iVar11 * 0x20);
    if ((byte)(cVar2 - 2U) < 0x17) {
      *(char *)(iVar9 + 0x1c + iVar11 * 0x20) = cVar2 + '\x01';
      _blood = 1;
    }
    iVar11 = _bron;
    if (((iVar11 < 5) && (iVar11 = _etap, iVar11 < 7)) ||
       ((iVar11 = _sam, iVar11 == 0 && (iVar11 = _etap, iVar11 == 7)))) {
      iVar11 = _lud;
      if ((&_ludzi)[iVar11] == 0) {
        iVar11 = _etap;
        if (3 < iVar11) {
          if (*(byte *)((int)mon + 0x1c) < 5) {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/odead1.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\x05') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/odead2.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\n') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/odead3.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\x0f') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/odead4.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\x14') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/odead5.pcx",puVar6,0x80);
          }
          goto LAB_0000f140;
        }
LAB_0000f14d:
        iVar11 = _bron;
        if ((iVar11 - 1U < 3) && (iVar11 = _lud, (&_ludzi)[iVar11] == 0)) {
          if (*(byte *)((int)mon + 0x1c) < 5) {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/mdead1.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\x05') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/mdead2.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\n') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/mdead3.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\x0f') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/mdead4.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\x14') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/mdead5.pcx",puVar6,0x80);
          }
        }
        iVar11 = _bron;
        if ((iVar11 == 0) && (iVar11 = _lud, (&_ludzi)[iVar11] == 0)) {
          if (*(byte *)((int)mon + 0x1c) < 5) {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/ndead1.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\x05') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/ndead2.pcx",puVar6,0x80);
            iVar11 = _bron;
            if (iVar11 == 0) {
              uVar8 = _kraw;
              iVar11 = _kraw;
              _kraw = iVar11 + 1;
              uVar8 = _kraw;
              uVar8 = _kraw;
              uVar8 = _kraw;
            }
          }
          if (*(char *)((int)mon + 0x1c) == '\n') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/ndead3.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\x0f') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/ndead4.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\x14') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/ndead5.pcx",puVar6,0x80);
          }
        }
        iVar11 = _bron;
        if ((iVar11 == 4) && (iVar11 = _lud, (&_ludzi)[iVar11] == 0)) {
          if (*(byte *)((int)mon + 0x1c) < 5) {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/sdead1.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\x05') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/sdead2.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\n') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/sdead3.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\x0f') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/sdead4.pcx",puVar6,0x80);
          }
          if (*(char *)((int)mon + 0x1c) == '\x14') {
            puVar6 = (uchar *)_m_dead1;
            _load_pcx__FPcPUcs("dane/sdead5.pcx",puVar6,0x80);
          }
        }
      }
      else {
LAB_0000f140:
        iVar11 = _etap;
        if (iVar11 < 4) goto LAB_0000f14d;
      }
      iVar11 = _lud;
      if ((&_ludzi)[iVar11] == 1) {
        if (*(byte *)((int)mon + 0x1c) < 5) {
          puVar6 = (uchar *)_m_dead1;
          _load_pcx__FPcPUcs("dane/au1.pcx",puVar6,0x80);
        }
        if (*(char *)((int)mon + 0x1c) == '\x05') {
          puVar6 = (uchar *)_m_dead1;
          _load_pcx__FPcPUcs("dane/au2.pcx",puVar6,0x80);
        }
        if (*(char *)((int)mon + 0x1c) == '\n') {
          puVar6 = (uchar *)_m_dead1;
          _load_pcx__FPcPUcs("dane/au3.pcx",puVar6,0x80);
        }
        if (*(char *)((int)mon + 0x1c) == '\x0f') {
          puVar6 = (uchar *)_m_dead1;
          _load_pcx__FPcPUcs("dane/au4.pcx",puVar6,0x80);
        }
        if (*(char *)((int)mon + 0x1c) == '\x14') {
          puVar6 = (uchar *)_m_dead1;
          _load_pcx__FPcPUcs("dane/au5.pcx",puVar6,0x80);
        }
      }
    }
    iVar11 = _bron;
    if (iVar11 == 5) {
      if (*(byte *)((int)mon + 0x1c) < 5) {
        puVar6 = (uchar *)_m_dead1;
        _load_pcx__FPcPUcs("dane/firemen.pcx",puVar6,0x80);
      }
      if (*(char *)((int)mon + 0x1c) == '\x05') {
        puVar6 = (uchar *)_m_dead1;
        _load_pcx__FPcPUcs("dane/firemen1.pcx",puVar6,0x80);
      }
      if (*(char *)((int)mon + 0x1c) == '\n') {
        puVar6 = (uchar *)_m_dead1;
        _load_pcx__FPcPUcs("dane/firemen.pcx",puVar6,0x80);
      }
      if (*(char *)((int)mon + 0x1c) == '\x0f') {
        puVar6 = (uchar *)_m_dead1;
        _load_pcx__FPcPUcs("dane/firemen1.pcx",puVar6,0x80);
      }
      if (*(char *)((int)mon + 0x1c) == '\x14') {
        puVar6 = (uchar *)_m_dead1;
        _load_pcx__FPcPUcs("dane/firemen.pcx",puVar6,0x80);
      }
    }
    iVar11 = _bron;
    if ((iVar11 == 6) || ((iVar11 = _sam, iVar11 == 3 && (iVar11 = _etap, iVar11 == 7)))) {
      if (*(byte *)((int)mon + 0x1c) < 5) {
        puVar6 = (uchar *)_m_dead1;
        _load_pcx__FPcPUcs("dane/flak1.pcx",puVar6,0x80);
      }
      if (*(char *)((int)mon + 0x1c) == '\x05') {
        puVar6 = (uchar *)_m_dead1;
        _load_pcx__FPcPUcs("dane/flak2.pcx",puVar6,0x80);
      }
      if (*(char *)((int)mon + 0x1c) == '\n') {
        puVar6 = (uchar *)_m_dead1;
        _load_pcx__FPcPUcs("dane/flak3.pcx",puVar6,0x80);
      }
      if (*(char *)((int)mon + 0x1c) == '\x0f') {
        puVar6 = (uchar *)_m_dead1;
        _load_pcx__FPcPUcs("dane/flak4.pcx",puVar6,0x80);
      }
      if (*(char *)((int)mon + 0x1c) == '\x14') {
        puVar6 = (uchar *)_m_dead1;
        _load_pcx__FPcPUcs("dane/flak5.pcx",puVar6,0x80);
      }
    }
    if (0x18 < *(byte *)((int)mon + 0x1c)) {
      iVar11 = _lud;
      if (((&_ludzi)[iVar11] == 0) && ((&_ludzi1)[iVar11] == 0)) {
        uVar8 = _m_dead;
        *(undefined4 *)((int)mon + 0x14) = uVar8;
      }
      if (0x18 < *(byte *)((int)mon + 0x1c)) {
        iVar11 = _lud;
        if (((&_ludzi)[iVar11] == 1) && ((&_ludzi1)[iVar11] == 0)) {
          uVar8 = _n_dead;
          *(undefined4 *)((int)mon + 0x14) = uVar8;
        }
        if ((0x18 < *(byte *)((int)mon + 0x1c)) && (iVar11 = _lud, (&_ludzi1)[iVar11] == 1)) {
          uVar8 = _flaki;
          *(undefined4 *)((int)mon + 0x14) = uVar8;
        }
      }
    }
    iVar11 = _fiz;
    if (iVar11 == 0) {
      _fiz = 1;
      iVar11 = _fazok;
      _fazok = iVar11 + 1;
      if (1 < iVar11 + 1) {
        iVar11 = _fazk;
        _fazk = iVar11 + 1;
        if (iVar11 + 1 == 4) {
          _fazk = 1;
        }
        _fazok = 0;
      }
    }
    if (0x18 < *(byte *)((int)mon + 0x1c)) {
      iVar11 = _lud;
      if (((&_ludzi1)[iVar11] == 2) && (iVar11 = _fazk, iVar11 == 1)) {
        uVar8 = _flaki1;
        *(undefined4 *)((int)mon + 0x14) = uVar8;
      }
      if (0x18 < *(byte *)((int)mon + 0x1c)) {
        iVar11 = _lud;
        if (((&_ludzi1)[iVar11] == 2) && (iVar11 = _fazk, iVar11 == 2)) {
          uVar8 = _flaki2;
          *(undefined4 *)((int)mon + 0x14) = uVar8;
        }
        if (((0x18 < *(byte *)((int)mon + 0x1c)) && (iVar11 = _lud, (&_ludzi1)[iVar11] == 2)) &&
           (iVar11 = _fazk, iVar11 == 3)) {
          uVar8 = _flaki3;
          *(undefined4 *)((int)mon + 0x14) = uVar8;
        }
      }
    }
    iVar11 = _etap;
    if ((iVar11 == 7) && (iVar11 = _sam, iVar11 == 3)) {
      if (0x18 < *(byte *)((int)mon + 0x1c)) {
        iVar11 = _lud;
        if ((&_ludzi1)[iVar11] == 1) {
          uVar8 = _flaki;
          *(undefined4 *)((int)mon + 0x14) = uVar8;
        }
        goto LAB_0000f744;
      }
LAB_0000f74d:
      uVar8 = _m_dead1;
      *(undefined4 *)((int)mon + 0x14) = uVar8;
    }
    else {
LAB_0000f744:
      if (*(byte *)((int)mon + 0x1c) < 0x19) goto LAB_0000f74d;
    }
    iVar9 = _monster;
    iVar11 = _lud;
    if (0x13 < *(byte *)(iVar9 + 0x1c + iVar11 * 0x20)) {
      _blood = 0;
    }
  }
  local_1c = (int)ROUND(_DAT_0000ee58 / (double)iVar13);
LAB_0000f9f4:
  local_20 = 100 - (iVar13 >> 1);
  local_24 = local_20 + iVar13;
  if (local_20 < 0) {
    local_30 = -local_20 * iVar4;
    local_20 = 0;
    local_24 = 200;
  }
  else {
    local_30 = 0;
  }
  iVar11 = _sam;
  if (0 < iVar11) {
    uVar8 = _ohno;
    uVar8 = _ohno;
    iVar11 = _ohno;
    if (200 - iVar11 < local_24) {
      local_24 = 200 - iVar11;
    }
  }
  local_28 = uVar10 - (iVar13 >> 1);
  local_2c = local_28 + iVar13;
  if (local_28 < 0) {
    local_28 = 0;
  }
  else if (0x13f < local_28) {
    local_28 = 0x13f;
  }
  if (local_2c < 0) {
    local_2c = 0;
  }
  else if (0x13f < local_2c) {
    local_2c = 0x13f;
  }
  local_34 = 0x400000;
  for (uVar1 = uVar10; (int)uVar1 <= local_2c; uVar1 = uVar1 + 1) {
    if ((buf[uVar1] < iVar13) && (uVar1 < 0x140)) {
      uVar8 = _off_scr;
      uVar8 = _off_scr;
      iVar11 = _off_scr;
      puVar14 = (undefined1 *)(uVar1 + iVar11 + local_20 * 0x140);
      iVar9 = *(int *)((int)mon + 0x14);
      iVar11 = local_30;
      for (iVar12 = local_20; iVar12 < local_24; iVar12 = iVar12 + 1) {
        bVar3 = *(byte *)((iVar11 >> 9 & 0x3f80U) + (local_34 >> 0x10 & 0x7fU) + iVar9);
        if (bVar3 != 0) {
          uVar8 = _shade;
          uVar8 = _shade;
          iVar5 = _shade;
          *puVar14 = *(undefined1 *)((uint)bVar3 + local_38 * 0x100 + iVar5);
        }
        iVar11 = iVar11 + iVar4;
        puVar14 = puVar14 + 0x140;
      }
    }
    local_34 = local_34 + local_1c;
  }
  local_34 = 0x400000;
  for (; local_28 <= (int)uVar10; uVar10 = uVar10 - 1) {
    if ((buf[uVar10] < iVar13) && (uVar10 < 0x140)) {
      uVar8 = _off_scr;
      uVar8 = _off_scr;
      iVar11 = _off_scr;
      puVar14 = (undefined1 *)(uVar10 + iVar11 + local_20 * 0x140);
      iVar9 = *(int *)((int)mon + 0x14);
      iVar11 = local_30;
      for (iVar12 = local_20; iVar12 < local_24; iVar12 = iVar12 + 1) {
        bVar3 = *(byte *)((iVar11 >> 9 & 0x3f80U) + (local_34 >> 0x10 & 0x7fU) + iVar9);
        if (bVar3 != 0) {
          uVar8 = _shade;
          uVar8 = _shade;
          iVar5 = _shade;
          *puVar14 = *(undefined1 *)((uint)bVar3 + local_38 * 0x100 + iVar5);
        }
        iVar11 = iVar11 + iVar4;
        puVar14 = puVar14 + 0x140;
      }
    }
    local_34 = local_34 - local_1c;
  }
  return;
}

