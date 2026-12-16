// _load_gfx_data__Fv @ 0001399c

void _load_gfx_data__Fv(void)

{
  void *p;
  uchar *puVar1;
  int iVar2;
  void *f;
  void *extraout_EAX;
  void *extraout_EAX_00;
  void *f_00;
  
  puVar1 = (uchar *)_n_dead;
  _load_pcx__FPcPUcs("dane/ndead.pcx",puVar1,0x80);
  puVar1 = (uchar *)DAT_0005d108;
  _load_pcx__FPcPUcs("dane/brick1.pcx",puVar1,0x80);
  puVar1 = (uchar *)DAT_0005d10c;
  _load_pcx__FPcPUcs("dane/ca.pcx",puVar1,0x80);
  puVar1 = (uchar *)DAT_0005d110;
  _load_pcx__FPcPUcs("dane/met.pcx",puVar1,0x80);
  puVar1 = (uchar *)DAT_0005d118;
  _load_pcx__FPcPUcs("dane/gabor.pcx",puVar1,0x80);
  puVar1 = (uchar *)DAT_0005d11c;
  _load_pcx__FPcPUcs("dane/gabor2.pcx",puVar1,0x80);
  puVar1 = (uchar *)DAT_0005d120;
  _load_pcx__FPcPUcs("dane/brick3.pcx",puVar1,0x80);
  puVar1 = (uchar *)DAT_0005d124;
  _load_pcx__FPcPUcs("dane/gnr.pcx",puVar1,0x80);
  iVar2 = _etap;
  if (iVar2 < 6) {
    puVar1 = (uchar *)DAT_0005d128;
    _load_pcx__FPcPUcs("dane/brick4.pcx",puVar1,0x80);
    puVar1 = (uchar *)DAT_0005d12c;
    _load_pcx__FPcPUcs("dane/brick5.pcx",puVar1,0x80);
    puVar1 = (uchar *)DAT_0005d138;
    _load_pcx__FPcPUcs("dane/bow.pcx",puVar1,0x80);
    puVar1 = (uchar *)DAT_0005d13c;
    _load_pcx__FPcPUcs("dane/jewel.pcx",puVar1,0x80);
  }
  puVar1 = (uchar *)DAT_0005d130;
  _load_pcx__FPcPUcs("dane/brick6.pcx",puVar1,0x80);
  puVar1 = (uchar *)DAT_0005d134;
  _load_pcx__FPcPUcs("dane/green.pcx",puVar1,0x80);
  puVar1 = (uchar *)DAT_0005d140;
  _load_pcx__FPcPUcs("dane/death.pcx",puVar1,0x80);
  iVar2 = _etap;
  if (5 < iVar2) {
    puVar1 = (uchar *)DAT_0005d128;
    _load_pcx__FPcPUcs("dane/blok2.pcx",puVar1,0x80);
    puVar1 = (uchar *)DAT_0005d138;
    _load_pcx__FPcPUcs("dane/blok3.pcx",puVar1,0x80);
    puVar1 = (uchar *)DAT_0005d13c;
    _load_pcx__FPcPUcs("dane/blok4.pcx",puVar1,0x80);
    puVar1 = (uchar *)DAT_0005d12c;
    _load_pcx__FPcPUcs("dane/blok5.pcx",puVar1,0x80);
    puVar1 = (uchar *)DAT_0005d144;
    _load_pcx__FPcPUcs("dane/kblok.pcx",puVar1,0x80);
  }
  puVar1 = (uchar *)__cel;
  _load_pcx__FPcPUcs("dane/cel.pcx",puVar1,0x14);
  puVar1 = (uchar *)__ter;
  _load_pcx__FPcPUcs("dane/ter.pcx",puVar1,0x80);
  puVar1 = (uchar *)__ter1;
  _load_pcx__FPcPUcs("dane/ter1.pcx",puVar1,0x80);
  puVar1 = (uchar *)__ter2;
  _load_pcx__FPcPUcs("dane/ter2.pcx",puVar1,0x80);
  puVar1 = (uchar *)__ter4;
  _load_pcx__FPcPUcs("dane/ter4.pcx",puVar1,0x80);
  puVar1 = (uchar *)__ter5;
  _load_pcx__FPcPUcs("dane/ter5.pcx",puVar1,0x80);
  puVar1 = (uchar *)_n_back1;
  _load_pcx__FPcPUcs("dane/nback1.pcx",puVar1,0x80);
  puVar1 = (uchar *)_n_back2;
  _load_pcx__FPcPUcs("dane/nback2.pcx",puVar1,0x80);
  puVar1 = (uchar *)_n_front1;
  _load_pcx__FPcPUcs("dane/nfront1.pcx",puVar1,0x80);
  puVar1 = (uchar *)_n_front2;
  _load_pcx__FPcPUcs("dane/nfront2.pcx",puVar1,0x80);
  puVar1 = (uchar *)_n_side1;
  _load_pcx__FPcPUcs("dane/nside1.pcx",puVar1,0x80);
  puVar1 = (uchar *)_n_side2;
  _load_pcx__FPcPUcs("dane/nside2.pcx",puVar1,0x80);
  puVar1 = (uchar *)__lim;
  _load_pcx__FPcPUcs("dane/lim1.pcx",puVar1,0x80);
  puVar1 = (uchar *)__lim1;
  _load_pcx__FPcPUcs("dane/lim2.pcx",puVar1,0x80);
  puVar1 = (uchar *)__lim2;
  _load_pcx__FPcPUcs("dane/lim3.pcx",puVar1,0x80);
  puVar1 = (uchar *)__park;
  _load_pcx__FPcPUcs("dane/park.pcx",puVar1,0x80);
  puVar1 = (uchar *)__park1;
  _load_pcx__FPcPUcs("dane/park1.pcx",puVar1,0x80);
  puVar1 = (uchar *)__park2;
  _load_pcx__FPcPUcs("dane/park2.pcx",puVar1,0x80);
  puVar1 = (uchar *)__vase;
  _load_pcx__FPcPUcs("dane/vase.pcx",puVar1,0x80);
  puVar1 = (uchar *)_nic;
  _load_pcx__FPcPUcs("dane/fireball.pcx",puVar1,0x80);
  puVar1 = (uchar *)__polis;
  _load_pcx__FPcPUcs("dane/polis.pcx",puVar1,0x80);
  puVar1 = (uchar *)__polis1;
  _load_pcx__FPcPUcs("dane/crash.pcx",puVar1,0x80);
  puVar1 = (uchar *)_flaki;
  _load_pcx__FPcPUcs("dane/flaki.pcx",puVar1,0x80);
  puVar1 = (uchar *)_flaki1;
  _load_pcx__FPcPUcs("dane/fmen1.pcx",puVar1,0x80);
  puVar1 = (uchar *)_flaki2;
  _load_pcx__FPcPUcs("dane/fmen2.pcx",puVar1,0x80);
  puVar1 = (uchar *)_flaki3;
  _load_pcx__FPcPUcs("dane/fmen3.pcx",puVar1,0x80);
  puVar1 = (uchar *)__polis2;
  _load_pcx__FPcPUcs("dane/crash1.pcx",puVar1,0x80);
  puVar1 = (uchar *)__polis3;
  _load_pcx__FPcPUcs("dane/polis1.pcx",puVar1,0x80);
  puVar1 = (uchar *)__firek;
  _load_pcx__FPcPUcs("dane/firekosz.pcx",puVar1,0x80);
  puVar1 = (uchar *)__firek1;
  _load_pcx__FPcPUcs("dane/firekos1.pcx",puVar1,0x80);
  puVar1 = (uchar *)__bom;
  _load_pcx__FPcPUcs("dane/bom1.pcx",puVar1,0x80);
  puVar1 = (uchar *)__vase1;
  _load_pcx__FPcPUcs("dane/vase1.pcx",puVar1,0x80);
  puVar1 = (uchar *)__copdet;
  _load_pcx__FPcPUcs("dane/copd.pcx",puVar1,0x80);
  puVar1 = (uchar *)__cop;
  _load_pcx__FPcPUcs("dane/COP.pcx",puVar1,0x80);
  puVar1 = (uchar *)__cop1;
  _load_pcx__FPcPUcs("dane/COPs.pcx",puVar1,0x80);
  puVar1 = (uchar *)__cop2;
  _load_pcx__FPcPUcs("dane/COPs1.pcx",puVar1,0x80);
  puVar1 = (uchar *)__wycie;
  _load_pcx__FPcPUcs("dane/wyc1.pcx",puVar1,0x8c);
  puVar1 = (uchar *)__maska;
  _load_pcx__FPcPUcs("dane/maska1.pcx",puVar1,0x140);
  puVar1 = (uchar *)__maska1;
  _load_pcx__FPcPUcs("dane/maska2.pcx",puVar1,0x140);
  puVar1 = (uchar *)__maska2;
  _load_pcx__FPcPUcs("dane/maska3.pcx",puVar1,0x140);
  puVar1 = (uchar *)__dach;
  _load_pcx__FPcPUcs("dane/dach.pcx",puVar1,0x140);
  puVar1 = (uchar *)__krew1;
  _load_pcx__FPcPUcs("dane/blood1.pcx",puVar1,0x50);
  puVar1 = (uchar *)__krew2;
  _load_pcx__FPcPUcs("dane/blood2.pcx",puVar1,0x50);
  puVar1 = (uchar *)__krew3;
  _load_pcx__FPcPUcs("dane/blood3.pcx",puVar1,0x50);
  puVar1 = (uchar *)__wycie;
  _load_pcx__FPcPUcs("dane/wyc.pcx",puVar1,0x8c);
  puVar1 = (uchar *)__goni;
  _load_pcx__FPcPUcs("dane/goni.pcx",puVar1,0x50);
  puVar1 = (uchar *)__men;
  _load_pcx__FPcPUcs("dane/men.pcx",puVar1,0x80);
  puVar1 = (uchar *)__pole;
  _load_pcx__FPcPUcs("dane/pole.pcx",puVar1,0x80);
  puVar1 = (uchar *)__polec;
  _load_pcx__FPcPUcs("dane/ole1.pcx",puVar1,0x80);
  puVar1 = (uchar *)__pole1;
  _load_pcx__FPcPUcs("dane/pole1.pcx",puVar1,0x80);
  puVar1 = (uchar *)__pole2;
  _load_pcx__FPcPUcs("dane/pole2.pcx",puVar1,0x80);
  puVar1 = (uchar *)__pole3;
  _load_pcx__FPcPUcs("dane/pole3.pcx",puVar1,0x80);
  puVar1 = (uchar *)__pole4;
  _load_pcx__FPcPUcs("dane/pole4.pcx",puVar1,0x80);
  puVar1 = (uchar *)__pole5;
  _load_pcx__FPcPUcs("dane/pole5.pcx",puVar1,0x80);
  puVar1 = (uchar *)__kosz;
  _load_pcx__FPcPUcs("dane/kosz.pcx",puVar1,0x80);
  puVar1 = (uchar *)__kosz1;
  _load_pcx__FPcPUcs("dane/kosz1.pcx",puVar1,0x80);
  puVar1 = (uchar *)__tree;
  _load_pcx__FPcPUcs("dane/tree.pcx",puVar1,0x80);
  puVar1 = (uchar *)__tree2;
  _load_pcx__FPcPUcs("dane/tree2.pcx",puVar1,0x80);
  puVar1 = (uchar *)__tree3;
  _load_pcx__FPcPUcs("dane/borntree.pcx",puVar1,0x80);
  puVar1 = (uchar *)__dym;
  _load_pcx__FPcPUcs("dane/dym.pcx",puVar1,0x32);
  puVar1 = (uchar *)__live;
  _load_pcx__FPcPUcs("dane/live.pcx",puVar1,0x50);
  puVar1 = (uchar *)__live1;
  _load_pcx__FPcPUcs("dane/live1.pcx",puVar1,0x50);
  iVar2 = _etap;
  if (iVar2 < 6) {
    puVar1 = (uchar *)__fire_ball;
    _load_pcx__FPcPUcs("dane/fireball.pcx",puVar1,0x80);
    puVar1 = (uchar *)__exp;
    _load_pcx__FPcPUcs("dane/fireball.pcx",puVar1,0x80);
    puVar1 = (uchar *)DAT_0005d258;
    _load_pcx__FPcPUcs("dane/fireball.pcx",puVar1,0x80);
    puVar1 = (uchar *)DAT_0005d25c;
    _load_pcx__FPcPUcs("dane/fireball.pcx",puVar1,0x80);
  }
  puVar1 = (uchar *)__krew;
  _load_pcx__FPcPUcs("dane/krew1.pcx",puVar1,0x80);
  puVar1 = (uchar *)DAT_0005d264;
  _load_pcx__FPcPUcs("dane/krew2.pcx",puVar1,0x80);
  puVar1 = (uchar *)DAT_0005d268;
  _load_pcx__FPcPUcs("dane/krew3.pcx",puVar1,0x80);
  iVar2 = _etap;
  if (iVar2 == 0) {
    puVar1 = (uchar *)__car;
    _load_pcx__FPcPUcs("dane/car.pcx",puVar1,0x80);
    puVar1 = (uchar *)__car2;
    _load_pcx__FPcPUcs("dane/car2.pcx",puVar1,0x80);
  }
  iVar2 = _etap;
  if (iVar2 - 1U < 3) {
    puVar1 = (uchar *)__car;
    _load_pcx__FPcPUcs("dane/caar.pcx",puVar1,0x80);
    puVar1 = (uchar *)__car2;
    _load_pcx__FPcPUcs("dane/caar2.pcx",puVar1,0x80);
  }
  iVar2 = _etap;
  if (iVar2 < 3) {
    puVar1 = (uchar *)__car1;
    _load_pcx__FPcPUcs("dane/car1.pcx",puVar1,0x80);
  }
  iVar2 = _etap;
  if (iVar2 - 3U < 2) {
    puVar1 = (uchar *)__car1;
    _load_pcx__FPcPUcs("dane/carr1.pcx",puVar1,0x80);
  }
  iVar2 = _etap;
  if (3 < iVar2) {
    puVar1 = (uchar *)__car;
    _load_pcx__FPcPUcs("dane/cari.pcx",puVar1,0x80);
    puVar1 = (uchar *)__car2;
    _load_pcx__FPcPUcs("dane/cari1.pcx",puVar1,0x80);
  }
  iVar2 = _etap;
  if (iVar2 == 5) {
    puVar1 = (uchar *)__car;
    _load_pcx__FPcPUcs("dane/caro.pcx",puVar1,0x80);
    puVar1 = (uchar *)__car2;
    _load_pcx__FPcPUcs("dane/caro1.pcx",puVar1,0x80);
  }
  iVar2 = _etap;
  if (iVar2 == 7) {
    puVar1 = (uchar *)__car1;
    _load_pcx__FPcPUcs("dane/carc.pcx",puVar1,0x80);
  }
  iVar2 = _etap;
  if (iVar2 == 6) {
    puVar1 = (uchar *)__car1;
    _load_pcx__FPcPUcs("dane/dzwig.pcx",puVar1,0x80);
  }
  iVar2 = _etap;
  if (iVar2 < 4) {
    puVar1 = (uchar *)_m_back1;
    _load_pcx__FPcPUcs("dane/mback1.pcx",puVar1,0x80);
    puVar1 = (uchar *)_m_back2;
    _load_pcx__FPcPUcs("dane/mback2.pcx",puVar1,0x80);
    puVar1 = (uchar *)_m_front1;
    _load_pcx__FPcPUcs("dane/mfront1.pcx",puVar1,0x80);
    puVar1 = (uchar *)_m_front2;
    _load_pcx__FPcPUcs("dane/mfront2.pcx",puVar1,0x80);
    puVar1 = (uchar *)_m_side1;
    _load_pcx__FPcPUcs("dane/mside1.pcx",puVar1,0x80);
    puVar1 = (uchar *)_m_side2;
    _load_pcx__FPcPUcs("dane/mside2.pcx",puVar1,0x80);
    iVar2 = _etap;
    if (3 < iVar2) goto LAB_00014350;
  }
  else {
LAB_00014350:
    puVar1 = (uchar *)_m_side1;
    _load_pcx__FPcPUcs("dane/sside1.pcx",puVar1,0x80);
    puVar1 = (uchar *)_m_side2;
    _load_pcx__FPcPUcs("dane/sside2.pcx",puVar1,0x80);
    puVar1 = (uchar *)_m_back1;
    _load_pcx__FPcPUcs("dane/sback1.pcx",puVar1,0x80);
    puVar1 = (uchar *)_m_back2;
    _load_pcx__FPcPUcs("dane/sback2.pcx",puVar1,0x80);
    puVar1 = (uchar *)_m_front1;
    _load_pcx__FPcPUcs("dane/sfront1.pcx",puVar1,0x80);
    puVar1 = (uchar *)_m_front2;
    _load_pcx__FPcPUcs("dane/sfront2.pcx",puVar1,0x80);
  }
  iVar2 = _etap;
  if (((iVar2 == 0) || (iVar2 == 3)) || (iVar2 == 7)) {
    puVar1 = (uchar *)__miasto;
    _load_pcx__FPcPUcs("dane/logo.pcx",puVar1,0xa0);
    puVar1 = (uchar *)__miasto1;
    _load_pcx__FPcPUcs("dane/logo1.pcx",puVar1,0xa0);
  }
  iVar2 = _etap;
  if (((iVar2 == 2) || (iVar2 - 4U < 2)) || (iVar2 == 6)) {
    puVar1 = (uchar *)__miasto;
    _load_pcx__FPcPUcs("dane/logo3.pcx",puVar1,0xa0);
    puVar1 = (uchar *)__miasto1;
    _load_pcx__FPcPUcs("dane/logo4.pcx",puVar1,0xa0);
  }
  iVar2 = _etap;
  if (iVar2 < 4) {
    puVar1 = (uchar *)_m_dead;
    _load_pcx__FPcPUcs("dane/mdead.pcx",puVar1,0x80);
    iVar2 = _etap;
    if (3 < iVar2) goto LAB_00014483;
  }
  else {
LAB_00014483:
    puVar1 = (uchar *)_m_dead;
    _load_pcx__FPcPUcs("dane/odead.pcx",puVar1,0x80);
  }
  iVar2 = _etap;
  if (iVar2 == 0) {
    puVar1 = (uchar *)__reka;
    _load_pcx__FPcPUcs("dane/reka.pcx",puVar1,100);
  }
  puVar1 = (uchar *)__floor;
  _load_pcx__FPcPUcs("dane/floor.pcx",puVar1,0x80);
  iVar2 = _etap;
  if ((iVar2 - 3U < 2) || (iVar2 == 6)) {
    puVar1 = (uchar *)__floor;
    _load_pcx__FPcPUcs("dane/floor1.pcx",puVar1,0x80);
  }
  iVar2 = _etap;
  if (iVar2 == 7) {
    puVar1 = (uchar *)__floor;
    _load_pcx__FPcPUcs("dane/floor2.pcx",puVar1,0x80);
  }
  iVar2 = _etap;
  if (iVar2 != 4) {
    puVar1 = (uchar *)DAT_0005d114;
    _load_pcx__FPcPUcs("dane/brick2.pcx",puVar1,0x80);
    iVar2 = _etap;
    if (iVar2 != 4) goto LAB_0001455f;
  }
  puVar1 = (uchar *)DAT_0005d114;
  _load_pcx__FPcPUcs("dane/super.pcx",puVar1,0x80);
LAB_0001455f:
  _fopen("dane/pal.dat","rb");
  _fread(&_Palette,0x300,1,f);
  _fclose(f);
  iVar2 = _etap;
  if (((iVar2 == 0) || (iVar2 == 3)) || (f_00 = f, iVar2 == 7)) {
    _fopen("dane/shade.dat","rb");
    f_00 = extraout_EAX;
  }
  iVar2 = _etap;
  if (((iVar2 == 2) || (iVar2 - 4U < 2)) || (iVar2 == 6)) {
    _fopen("dane/fog.dat","rb");
    f_00 = extraout_EAX_00;
  }
  p = (void *)_shade;
  _fread(p,0x10000,1,f_00);
  _fclose(f_00);
  return;
}

