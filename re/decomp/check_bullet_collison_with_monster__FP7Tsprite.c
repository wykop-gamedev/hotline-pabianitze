// _check_bullet_collison_with_monster__FP7Tsprite @ 0001251c

void _check_bullet_collison_with_monster__FP7Tsprite(void *spr)

{
  uchar *puVar1;
  undefined4 uVar2;
  void *spl;
  int iVar3;
  undefined4 extraout_EAX;
  undefined4 extraout_EAX_00;
  undefined4 extraout_EAX_01;
  void *spl_00;
  int iVar4;
  int iVar5;
  int iVar6;
  double dVar7;
  
  iVar6 = 0;
  do {
    iVar3 = _num_monsters;
    if (iVar3 <= iVar6) {
      return;
    }
    iVar3 = _monster;
    iVar5 = iVar6 * 0x20;
    iVar4 = *(int *)(iVar3 + 4 + iVar5) - *(int *)((int)spr + 4);
    iVar3 = *(int *)(iVar3 + iVar5) - *(int *)spr;
    dVar7 = _sqrt((double)(iVar4 * iVar4 + iVar3 * iVar3));
    iVar3 = _ohno;
    if (((int)ROUND(dVar7) < iVar3 + 0x32) &&
       (iVar3 = _monster, *(byte *)(iVar3 + 0x1c + iVar5) < 2)) {
      _endra = 1;
      iVar3 = _etap;
      if (iVar3 < 4) {
        if ((&_ludzi)[iVar6] == 0) {
          _load_sample("dane/wav/aaa.wav");
          _the_sample = extraout_EAX;
        }
        if ((&_ludzi)[iVar6] == 1) {
          _load_sample("dane/wav/aaa2.wav");
          _the_sample = extraout_EAX_00;
        }
        iVar3 = _etap;
        if (3 < iVar3) goto LAB_000125f7;
      }
      else {
LAB_000125f7:
        _load_sample("dane/wav/aaa2.wav");
        _the_sample = extraout_EAX_01;
      }
      iVar3 = _bron;
      if (iVar3 == 6) {
        _load_sample("dane/wav/aaa2.wav");
        _the_sample = spl_00;
        iVar4 = _pitch;
        iVar3 = _pan;
        _play_sample(spl_00,0xff,iVar3,iVar4,0);
      }
      iVar3 = _sam;
      if (iVar3 == 3) {
        iVar3 = _psych;
        _psych = iVar3 + 1;
        if (iVar3 + 1 == 1) {
          puVar1 = (uchar *)__maska2;
          _load_pcx__FPcPUcs("dane/wal3k1.pcx",puVar1,0x140);
        }
        iVar3 = _psych;
        if (iVar3 == 2) {
          puVar1 = (uchar *)__maska2;
          _load_pcx__FPcPUcs("dane/wal3k2.pcx",puVar1,0x140);
        }
        iVar3 = _psych;
        if (iVar3 == 3) {
          puVar1 = (uchar *)__maska2;
          _load_pcx__FPcPUcs("dane/wal3k3.pcx",puVar1,0x140);
        }
      }
      iVar4 = _pitch;
      iVar3 = _pan;
      spl = (void *)_the_sample;
      _play_sample(spl,0xff,iVar3,iVar4,0);
      (&_ludzi1)[iVar6] = 0;
      iVar3 = _bron;
      if (iVar3 == 6) {
        (&_ludzi1)[iVar6] = 1;
      }
      iVar3 = _etap;
      if ((iVar3 == 7) && (iVar3 = _sam, iVar3 == 3)) {
        (&_ludzi1)[iVar6] = 1;
      }
      iVar3 = _bron;
      if (iVar3 == 5) {
        (&_ludzi1)[iVar6] = 2;
      }
      iVar3 = _monster;
      *(undefined1 *)(iVar3 + 0x1c + iVar6 * 0x20) = 2;
      Ram0005f900 = iVar6;
      iVar3 = _sam;
      if (iVar3 == 1) {
        uVar2 = _krw;
        iVar3 = _krw;
        _krw = iVar3 + 1;
        uVar2 = _krw;
        uVar2 = _krw;
        uVar2 = _krw;
      }
      iVar3 = _texty;
      if (iVar3 == 0) {
        uVar2 = _pol;
        uVar2 = _pol;
        iVar3 = _pol;
        _pol = iVar3 + 8;
        uVar2 = _pol;
        uVar2 = _pol;
        uVar2 = _pol;
      }
      *(undefined4 *)((int)spr + 0x18) = 0xfffffffe;
      _explosion_state = 0;
    }
    iVar6 = iVar6 + 1;
  } while( true );
}

