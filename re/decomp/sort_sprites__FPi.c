// _sort_sprites__FPi @ 0000e52c

void _sort_sprites__FPi(int *buf)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  double dVar8;
  int local_14;
  int local_10;
  
  local_14 = 0;
  for (iVar7 = 0; iVar3 = _num_objects, iVar7 < iVar3; iVar7 = iVar7 + 1) {
    iVar6 = _object;
    iVar5 = iVar7 * 0x1c;
    uVar1 = _y;
    uVar1 = _y;
    iVar4 = _y;
    iVar4 = *(int *)(iVar6 + 4 + iVar5) - iVar4;
    uVar1 = _x;
    uVar1 = _x;
    iVar3 = _x;
    iVar3 = *(int *)(iVar6 + iVar5) - iVar3;
    dVar8 = _sqrt((double)(iVar4 * iVar4 + iVar3 * iVar3));
    iVar3 = _object;
    *(int *)(iVar3 + 0xc + iVar5) = (int)ROUND(dVar8);
    if ((int)ROUND(dVar8) - 0x3dU < 0x987) {
      (&_close_sprites)[local_14 * 2] = 1;
      (&DAT_0005f944)[local_14 * 2] = iVar7;
      local_14 = local_14 + 1;
    }
  }
  for (iVar7 = 0; iVar3 = _num_monsters, iVar7 < iVar3; iVar7 = iVar7 + 1) {
    iVar6 = _monster;
    iVar5 = iVar7 * 0x20;
    uVar1 = _y;
    uVar1 = _y;
    iVar4 = _y;
    iVar4 = *(int *)(iVar6 + 4 + iVar5) - iVar4;
    uVar1 = _x;
    uVar1 = _x;
    iVar3 = _x;
    iVar3 = *(int *)(iVar6 + iVar5) - iVar3;
    dVar8 = _sqrt((double)(iVar4 * iVar4 + iVar3 * iVar3));
    iVar3 = _monster;
    *(int *)(iVar3 + 0x10 + iVar5) = (int)ROUND(dVar8);
    if ((int)ROUND(dVar8) - 0x3dU < 0x987) {
      (&_close_sprites)[local_14 * 2] = 2;
      (&DAT_0005f944)[local_14 * 2] = iVar7;
      local_14 = local_14 + 1;
    }
  }
  local_10 = 0;
  if (0 < local_14 + -1) {
    iVar4 = _object;
    iVar3 = _monster;
    iVar7 = local_10;
    do {
      for (; iVar7 < local_14; iVar7 = iVar7 + 1) {
        if ((&_close_sprites)[local_10 * 2] == 1) {
          iVar6 = *(int *)(iVar4 + 0xc + (&DAT_0005f944)[local_10 * 2] * 0x1c);
        }
        else {
          iVar6 = *(int *)(iVar3 + 0x10 + (&DAT_0005f944)[local_10 * 2] * 0x20);
        }
        if ((&_close_sprites)[iVar7 * 2] == 1) {
          iVar5 = *(int *)(iVar4 + 0xc + (&DAT_0005f944)[iVar7 * 2] * 0x1c);
        }
        else {
          iVar5 = *(int *)(iVar3 + 0x10 + (&DAT_0005f944)[iVar7 * 2] * 0x20);
        }
        if (iVar6 < iVar5) {
          uVar1 = (&_close_sprites)[iVar7 * 2];
          uVar2 = (&DAT_0005f944)[iVar7 * 2];
          (&_close_sprites)[iVar7 * 2] = (&_close_sprites)[local_10 * 2];
          (&DAT_0005f944)[iVar7 * 2] = (&DAT_0005f944)[local_10 * 2];
          (&_close_sprites)[local_10 * 2] = uVar1;
          (&DAT_0005f944)[local_10 * 2] = uVar2;
        }
      }
      iVar7 = local_10 + 1;
      local_10 = iVar7;
    } while (iVar7 < local_14 + -1);
  }
  iVar7 = 0;
  if (0 < local_14) {
    do {
      _lud = (&DAT_0005f944)[iVar7 * 2];
      if ((&_close_sprites)[iVar7 * 2] == 1) {
        uVar1 = _object;
        uVar1 = _object;
        iVar3 = _object;
        _draw_sprite__FPiP7Tsprite(buf,(void *)((&DAT_0005f944)[iVar7 * 2] * 0x1c + iVar3));
      }
      else {
        uVar1 = _monster;
        uVar1 = _monster;
        iVar3 = _monster;
        _draw_monster__FPiP8Tmonster(buf,(void *)((&DAT_0005f944)[iVar7 * 2] * 0x20 + iVar3));
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < local_14);
  }
  return;
}

