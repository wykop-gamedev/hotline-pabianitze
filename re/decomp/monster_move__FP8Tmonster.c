// _monster_move__FP8Tmonster @ 000127ac

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _monster_move__FP8Tmonster(void *mon)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  double dVar8;
  double dVar9;
  
  dVar9 = _DAT_00012788;
  dVar8 = _cos((_DAT_00012788 * (double)*(int *)((int)mon + 0xc)) / _DAT_00012790);
  dVar8 = dVar8 * _DAT_00012798;
  dVar9 = _sin((dVar9 * (double)*(int *)((int)mon + 0xc)) / _DAT_00012790);
  dVar9 = dVar9 * _DAT_00012798;
  iVar5 = *(int *)mon;
  iVar1 = *(int *)((int)mon + 4);
  *(int *)mon = *(int *)mon + (int)ROUND(dVar8);
  uVar6 = *(int *)((int)mon + 4) + (int)ROUND(dVar9);
  *(uint *)((int)mon + 4) = uVar6;
  uVar2 = *(uint *)mon;
  uVar3 = uVar2;
  if ((int)uVar2 < 0) {
    uVar3 = uVar2 + 0x7f;
  }
  iVar7 = (int)uVar3 >> 7;
  uVar3 = uVar6;
  if ((int)uVar6 < 0) {
    uVar3 = uVar6 + 0x7f;
  }
  iVar4 = (int)uVar3 >> 7;
  uVar3 = uVar2 & 0x7f;
  uVar6 = uVar6 & 0x7f;
  if ((byte)(0.0 < dVar8 | (byte)((ushort)((ushort)NAN(dVar8) << 10) >> 8) |
            (byte)((ushort)((ushort)(dVar8 == 0.0) << 0xe) >> 8)) == 1) {
    if (((&DAT_0005d324)[iVar4 + iVar7 * 0x1f] != 0) && (0x40 < uVar3)) {
LAB_000128cd:
      *(uint *)mon = (uVar2 + 0x40) - uVar3;
    }
  }
  else if (((&__polis2)[iVar4 + iVar7 * 0x1f] != 0) && (uVar3 < 0x40)) goto LAB_000128cd;
  if ((byte)(0.0 < dVar9 | (byte)((ushort)((ushort)NAN(dVar9) << 10) >> 8) |
            (byte)((ushort)((ushort)(dVar9 == 0.0) << 0xe) >> 8)) == 1) {
    if ((*(int *)(&DAT_0005d2ac + iVar7 * 0x7c + iVar4 * 4) == 0) || (uVar6 < 0x41))
    goto LAB_00012937;
  }
  else if (((&_n_dead)[iVar4 + iVar7 * 0x1f] == 0) || (0x3f < uVar6)) goto LAB_00012937;
  *(uint *)((int)mon + 4) = (*(int *)((int)mon + 4) + 0x40) - uVar6;
LAB_00012937:
  if ((*(int *)mon == iVar5) && (*(int *)((int)mon + 4) == iVar1)) {
    iVar5 = _random();
  }
  else {
    iVar5 = _random();
    if (0 < iVar5 % 100) {
      return;
    }
    iVar5 = _random();
  }
  if (iVar5 % 100 < 0x32) {
    *(int *)((int)mon + 0xc) = *(int *)((int)mon + 0xc) + -0x1e0;
  }
  else {
    *(int *)((int)mon + 0xc) = *(int *)((int)mon + 0xc) + 0x1e0;
  }
  iVar5 = *(int *)((int)mon + 0xc);
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0x780;
  }
  else {
    if (iVar5 < 0x781) {
      return;
    }
    iVar5 = iVar5 + -0x780;
  }
  *(int *)((int)mon + 0xc) = iVar5;
  return;
}

