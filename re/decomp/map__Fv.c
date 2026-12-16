// _map__Fv @ 000129ec

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _map__Fv(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  double dVar4;
  double dVar5;
  int iVar6;
  
  iVar3 = 0;
  do {
    iVar2 = 0;
    do {
      if (*(int *)(&_world + (iVar3 / 5) * 0x7c + (iVar2 / 5) * 4) < 0) {
        iVar6 = _off_scr;
        _memset("Znajdziesz go pod siedziba jego pedofilskiego portalu\n" +
                iVar2 * 0x140 + iVar3 + iVar6 + 0x12,0xe0,5);
        iVar6 = _off_scr;
        _memset("Znajdziesz go pod siedziba jego pedofilskiego portalu\n" +
                (iVar2 * 5 + 5) * 0x40 + iVar3 + iVar6 + 0x12,0xe0,5);
        iVar6 = _off_scr;
        _memset("Znajdziesz go pod siedziba jego pedofilskiego portalu\n" +
                (iVar2 * 5 + 10) * 0x40 + iVar3 + iVar6 + 0x12,0xe0,5);
        iVar6 = _off_scr;
        _memset("Znajdziesz go pod siedziba jego pedofilskiego portalu\n" +
                (iVar2 * 5 + 0xf) * 0x40 + iVar3 + iVar6 + 0x12,0xe0,5);
        iVar6 = 0xe0;
LAB_00012b4d:
        iVar1 = _off_scr;
        _memset("Znajdziesz go pod siedziba jego pedofilskiego portalu\n" +
                (iVar2 * 5 + 0x14) * 0x40 + iVar3 + iVar1 + 0x12,iVar6,5);
      }
      else if (*(int *)(&_world + (iVar3 / 5) * 0x7c + (iVar2 / 5) * 4) != 0) {
        iVar6 = _off_scr;
        _memset("Znajdziesz go pod siedziba jego pedofilskiego portalu\n" +
                iVar2 * 0x140 + iVar3 + iVar6 + 0x12,0x83,5);
        iVar6 = _off_scr;
        _memset("Znajdziesz go pod siedziba jego pedofilskiego portalu\n" +
                (iVar2 * 5 + 5) * 0x40 + iVar3 + iVar6 + 0x12,0x83,5);
        iVar6 = _off_scr;
        _memset("Znajdziesz go pod siedziba jego pedofilskiego portalu\n" +
                (iVar2 * 5 + 10) * 0x40 + iVar3 + iVar6 + 0x12,0x83,5);
        iVar6 = _off_scr;
        _memset("Znajdziesz go pod siedziba jego pedofilskiego portalu\n" +
                (iVar2 * 5 + 0xf) * 0x40 + iVar3 + iVar6 + 0x12,0x83,5);
        iVar6 = 0x83;
        goto LAB_00012b4d;
      }
      iVar2 = iVar2 + 5;
    } while (iVar2 < 0x96);
    iVar3 = iVar3 + 5;
    if (0x95 < iVar3) {
      iVar3 = _x;
      iVar3 = iVar3 * 5;
      if (iVar3 < 0) {
        iVar3 = iVar3 + 0x7f;
      }
      iVar2 = _y;
      iVar2 = iVar2 * 5;
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0x7f;
      }
      iVar6 = _off_scr;
      "Znajdziesz go pod siedziba jego pedofilskiego portalu\n"
      [(iVar2 >> 7) * 0x140 + (iVar3 >> 7) + iVar6 + 0x12] = '\x19';
      dVar5 = _DAT_000129c8;
      iVar2 = _x;
      iVar3 = _view_angle;
      dVar4 = _cos((_DAT_000129c8 * (double)iVar3) / _DAT_000129d0);
      dVar4 = dVar4 * _DAT_000129d8;
      iVar6 = _y;
      iVar3 = _view_angle;
      dVar5 = _sin((dVar5 * (double)iVar3) / _DAT_000129d0);
      iVar3 = (int)ROUND(dVar4 + (double)iVar2) * 5;
      if (iVar3 < 0) {
        iVar3 = iVar3 + 0x7f;
      }
      iVar2 = (int)ROUND(dVar5 * _DAT_000129d8 + (double)iVar6) * 5;
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0x7f;
      }
      iVar6 = _off_scr;
      "Znajdziesz go pod siedziba jego pedofilskiego portalu\n"
      [(iVar2 >> 7) * 0x140 + (iVar3 >> 7) + iVar6 + 0x12] = '#';
      iVar2 = 0;
      iVar3 = _num_monsters;
      if (0 < iVar3) {
        do {
          iVar3 = _monster;
          iVar6 = *(int *)(iVar3 + iVar2 * 0x20) * 5;
          if (iVar6 < 0) {
            iVar6 = iVar6 + 0x7f;
          }
          iVar3 = *(int *)(iVar3 + 4 + iVar2 * 0x20) * 5;
          if (iVar3 < 0) {
            iVar3 = iVar3 + 0x7f;
          }
          iVar1 = _off_scr;
          "Znajdziesz go pod siedziba jego pedofilskiego portalu\n"
          [(iVar3 >> 7) * 0x140 + (iVar6 >> 7) + iVar1 + 0x12] = '2';
          iVar2 = iVar2 + 1;
          iVar3 = _num_monsters;
        } while (iVar2 < iVar3);
      }
      return;
    }
  } while( true );
}

