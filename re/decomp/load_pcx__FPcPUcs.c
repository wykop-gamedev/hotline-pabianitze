// _load_pcx__FPcPUcs @ 00014640

void _load_pcx__FPcPUcs(char *name,uchar *dst,short pitch)

{
  char cVar1;
  undefined2 uVar2;
  short sVar3;
  void *f;
  short sVar4;
  short sVar5;
  short sVar6;
  byte local_48;
  byte local_39;
  undefined1 local_38 [28];
  undefined2 local_1c;
  
  _fopen(name,"rb");
  if (f == (void *)0x0) {
    local_1c = 3;
    ___dpmi_int(0x10,local_38);
    _printf("Couldn\'t open %s ",name);
                    /* WARNING: Subroutine does not return */
    _exit(1);
  }
  _fread(&_Header,0x80,1,f);
  cVar1 = DAT_0006009d;
  if (cVar1 != '\x05') {
    _fclose(f);
    local_1c = 3;
    ___dpmi_int(0x10,local_38);
    _printf("Error in %s",name);
                    /* WARNING: Subroutine does not return */
    _exit(1);
  }
  _fseek(f,-0x301,2);
  _fread(&local_39,1,1,f);
  _fread(&_Palette,0x300,1,f);
  _fseek(f,0x80,0);
  sVar6 = DAT_000600a2;
  sVar5 = DAT_000600a0;
  uVar2 = DAT_000600a4;
  sVar4 = DAT_000600a4;
  DAT_000600a4 = sVar4 + 1;
  uVar2 = DAT_000600a4;
  uVar2 = DAT_000600a4;
  uVar2 = DAT_000600a4;
  uVar2 = DAT_000600a6;
  sVar4 = DAT_000600a6;
  DAT_000600a6 = sVar4 + 1;
  uVar2 = DAT_000600a6;
  uVar2 = DAT_000600a6;
  uVar2 = DAT_000600a6;
  sVar4 = DAT_000600a6;
  if (sVar6 < sVar4) {
    do {
      _fread(&local_39,1,1,f);
      local_48 = 1;
      if ((local_39 & 0xc0) == 0xc0) {
        local_48 = local_39 & 0x3f;
        _fread(&local_39,1,1,f);
      }
      sVar4 = 1;
      if (local_48 != 0) {
        do {
          dst[(int)sVar5 + (int)sVar6 * (int)pitch] = local_39;
          sVar5 = sVar5 + 1;
          sVar3 = DAT_000600a4;
          if (sVar3 <= sVar5) {
            sVar6 = sVar6 + 1;
            sVar5 = DAT_000600a0;
          }
          sVar4 = sVar4 + 1;
        } while (sVar4 <= (short)(ushort)local_48);
      }
      sVar4 = DAT_000600a6;
    } while (sVar6 < sVar4);
  }
  _fclose(f);
  return;
}

