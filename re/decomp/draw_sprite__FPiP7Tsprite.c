// _draw_sprite__FPiP7Tsprite @ 0000e81c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _draw_sprite__FPiP7Tsprite(int *buf,void *spr)

{
  int iVar1;
  uint uVar2;
  byte bVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  double *pdVar7;
  int iVar8;
  undefined1 *puVar9;
  int iVar10;
  int iVar11;
  double dVar12;
  int local_50;
  undefined1 *local_4c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  uint local_14;
  uint local_10;
  
  iVar4 = *(int *)((int)spr + 0xc);
  uVar5 = _x;
  uVar5 = _x;
  iVar8 = _x;
  uVar5 = _y;
  uVar5 = _y;
  iVar1 = _y;
  dVar12 = _atan2((double)(*(int *)((int)spr + 4) - iVar1),(double)(*(int *)spr - iVar8));
  iVar8 = (int)ROUND((dVar12 - _DAT_0000e7f8) / _DAT_0000e800);
  if (iVar8 < 0) {
    iVar8 = iVar8 + 0x780;
  }
  else if (0x780 < iVar8) {
    iVar8 = iVar8 + -0x780;
  }
  iVar1 = _view_angle;
  iVar11 = iVar8 - iVar1;
  if (0x1b6 < iVar11 + 0xdbU) {
    iVar11 = iVar8 + -0x3c0;
    if (iVar11 < 0) {
      iVar11 = iVar8 + 0x3c0;
    }
    iVar8 = iVar1 + -0x3c0;
    if (iVar8 < 0) {
      iVar8 = iVar1 + 0x3c0;
    }
    iVar11 = iVar11 - iVar8;
    if (0x1b6 < iVar11 + 0xdbU) {
      return;
    }
  }
  local_10 = iVar11 + 0xa0;
  if ((int)local_10 < 0x140) {
    if ((int)local_10 < 0) {
      pdVar7 = (double *)_cos_table;
      dVar12 = *pdVar7;
    }
    else {
      iVar8 = _cos_table;
      dVar12 = *(double *)(iVar8 + local_10 * 8);
    }
  }
  else {
    iVar8 = _cos_table;
    dVar12 = *(double *)(iVar8 + 0x9f8);
  }
  iVar8 = (int)ROUND(_DAT_0000e808 * (dVar12 / (double)iVar4));
  iVar4 = _etap;
  if (((iVar4 == 0) || (iVar4 == 3)) || (iVar4 == 7)) {
    local_38 = iVar8 * 3;
  }
  iVar4 = _etap;
  if (((iVar4 == 2) || (iVar4 - 4U < 2)) || (iVar4 == 6)) {
    local_38 = iVar8 * 7;
  }
  if (0xff < local_38) {
    local_38 = 0xff;
  }
  local_38 = local_38 * 0x100;
  iVar4 = (int)ROUND(_DAT_0000e810 / (double)iVar8);
  local_20 = 100 - (iVar8 >> 1);
  local_24 = local_20 + iVar8;
  if (local_20 < 0) {
    local_30 = -local_20 * iVar4;
    local_20 = 0;
    local_24 = 200;
  }
  else {
    local_30 = 0;
  }
  iVar1 = _sam;
  if (0 < iVar1) {
    uVar5 = _ohno;
    uVar5 = _ohno;
    iVar1 = _ohno;
    if (200 - iVar1 < local_24) {
      local_24 = 200 - iVar1;
    }
  }
  local_2c = iVar8 * *(int *)((int)spr + 8) >> 8;
  local_28 = local_10 - local_2c;
  local_2c = local_2c + local_10;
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
  for (uVar2 = local_10; (int)uVar2 <= local_2c; uVar2 = uVar2 + 1) {
    if ((buf[uVar2] < iVar8) && (uVar2 < 0x140)) {
      uVar5 = _off_scr;
      uVar5 = _off_scr;
      iVar1 = _off_scr;
      puVar9 = (undefined1 *)(uVar2 + iVar1 + local_20 * 0x140);
      iVar11 = *(int *)((int)spr + 0x10);
      iVar1 = local_30;
      for (iVar10 = local_20; iVar10 < local_24; iVar10 = iVar10 + 1) {
        bVar3 = *(byte *)((iVar1 >> 9 & 0x3f80U) + (local_34 >> 0x10 & 0x7fU) + iVar11);
        if (bVar3 != 0) {
          uVar5 = _shade;
          uVar5 = _shade;
          iVar6 = _shade;
          *puVar9 = *(undefined1 *)((uint)bVar3 + local_38 + iVar6);
        }
        iVar1 = iVar1 + iVar4;
        puVar9 = puVar9 + 0x140;
      }
    }
    local_34 = local_34 + iVar4;
  }
  local_34 = 0x400000;
  local_14 = local_10;
  if (local_28 <= (int)local_10) {
    do {
      if ((buf[local_14] < iVar8) && (local_14 < 0x140)) {
        uVar5 = _off_scr;
        uVar5 = _off_scr;
        iVar1 = _off_scr;
        local_4c = (undefined1 *)(local_14 + iVar1 + local_20 * 0x140);
        iVar1 = *(int *)((int)spr + 0x10);
        local_50 = local_30;
        if (local_20 < local_24) {
          iVar11 = local_20;
          do {
            bVar3 = *(byte *)((local_50 >> 9 & 0x3f80U) + (local_34 >> 0x10 & 0x7fU) + iVar1);
            if (bVar3 != 0) {
              uVar5 = _shade;
              uVar5 = _shade;
              iVar10 = _shade;
              *local_4c = *(undefined1 *)((uint)bVar3 + local_38 + iVar10);
            }
            if (bVar3 == 0xff) {
              local_38 = iVar8 * 0x1da;
              if (0xff < iVar8 * 0x1da) {
                local_38 = 0xff;
              }
              iVar10 = _shade;
              *local_4c = *(undefined1 *)(local_38 * 0x100 + 0xa0 + iVar10);
              local_38 = iVar8 * 3;
              if (0xff < iVar8 * 3) {
                local_38 = 0xff;
              }
              local_38 = local_38 << 8;
            }
            iVar11 = iVar11 + 1;
            local_50 = local_50 + iVar4;
            local_4c = local_4c + 0x140;
          } while (iVar11 < local_24);
        }
      }
      local_14 = local_14 - 1;
      local_34 = local_34 - iVar4;
    } while (local_28 <= (int)local_14);
  }
  return;
}

