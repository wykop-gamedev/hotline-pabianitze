// _set_pal__FPA3_Uci @ 000149a0

void _set_pal__FPA3_Uci(uchar *pal,int add)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_c;
  
  for (iVar4 = 0; iVar4 < 0x100; iVar4 = iVar4 + 1) {
    iVar1 = iVar4 * 3;
    iVar3 = (uint)pal[iVar1] + add;
    if (0x3f < iVar3) {
      iVar3 = 0x3f;
    }
    iVar2 = (uint)pal[iVar1 + 1] + add;
    if (0x3f < iVar2) {
      iVar2 = 0x3f;
    }
    local_c = (uint)pal[iVar1 + 2] + add;
    if (0x3f < local_c) {
      local_c = 0x3f;
    }
    out(0x3c8,(char)iVar4);
    out(0x3c9,(char)iVar3);
    out(0x3c9,(char)iVar2);
    out(0x3c9,(undefined1)local_c);
  }
  out(0x3c8,0);
  out(0x3c9,0);
  out(0x3c9,0);
  out(0x3c9,0);
  out(0x3c8,0xff);
  out(0x3c9,0);
  out(0x3c9,0);
  out(0x3c9,0);
  return;
}

