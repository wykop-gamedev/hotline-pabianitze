// _write_pcx__FPUcPc @ 00014820

void _write_pcx__FPUcPc(uchar *src,char *name)

{
  uchar uVar1;
  void *f;
  void *f_00;
  char cVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar3 = 0;
  _fopen("pcxhead.dat","rb");
  _fread(&_Header,0x80,1,f);
  _fclose(f);
  _fopen(name,"wb");
  _fwrite(&_Header,0x80,1,f_00);
  do {
    if (((iVar3 < 63999) && (uVar1 = src[iVar3], src[iVar3 + 1] == uVar1)) && (iVar4 < 0x13f)) {
      cVar2 = '\x02';
      iVar3 = iVar3 + 2;
      iVar4 = iVar4 + 2;
      if ((iVar3 < 64000) && ((int)(char)uVar1 == (uint)src[iVar3])) {
        while (iVar4 < 0x140) {
          cVar2 = cVar2 + '\x01';
          iVar3 = iVar3 + 1;
          iVar4 = iVar4 + 1;
          if (((63999 < iVar3) || ((int)(char)uVar1 != (uint)src[iVar3])) || ('>' < cVar2)) break;
        }
      }
      _putc((int)(char)(cVar2 + -0x40),f_00);
      _putc((int)(char)uVar1,f_00);
    }
    else {
      if (0xbf < src[iVar3]) {
        _putc(-0x3f,f_00);
      }
      _putc((uint)src[iVar3],f_00);
      iVar3 = iVar3 + 1;
      iVar4 = iVar4 + 1;
    }
    if (iVar4 == 0x140) {
      iVar4 = 0;
    }
    if (63999 < iVar3) {
      _putc(0xc,f_00);
      _fwrite(&_Palette,0x300,1,f_00);
      _fclose(f_00);
      _sound(500);
      _delay(100);
      _sound(0);
      return;
    }
  } while( true );
}

