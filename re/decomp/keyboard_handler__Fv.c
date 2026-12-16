// _keyboard_handler__Fv @ 00014d38

void _keyboard_handler__Fv(void)

{
  int iVar1;
  char cVar2;
  undefined4 uVar3;
  uint uVar4;
  
  cVar2 = _prog;
  if (cVar2 != '\0') goto LAB_00014e9e;
  _prog = 1;
  uVar3 = _inp(0x60);
  _keyb = uVar3;
  iVar1 = _keyb;
  if (iVar1 == 0x50) {
    uVar4 = _keystate;
    uVar4 = uVar4 | 1;
LAB_00014e92:
    _keystate = uVar4;
  }
  else {
    if (0x50 < iVar1) {
      if (iVar1 == 0xcb) {
        uVar4 = _keystate;
        uVar4 = uVar4 & 0xfb;
      }
      else if (iVar1 < 0xcc) {
        if (iVar1 == 0x9d) {
          uVar4 = _keystate;
          uVar4 = uVar4 & 0xef;
        }
        else {
          if (iVar1 != 200) goto LAB_00014e97;
          uVar4 = _keystate;
          uVar4 = uVar4 & 0xfd;
        }
      }
      else if (iVar1 == 0xcd) {
        uVar4 = _keystate;
        uVar4 = uVar4 & 0xf7;
      }
      else {
        if (iVar1 != 0xd0) goto LAB_00014e97;
        uVar4 = _keystate;
        uVar4 = uVar4 & 0xfe;
      }
      goto LAB_00014e92;
    }
    if (iVar1 == 0x48) {
      uVar4 = _keystate;
      uVar4 = uVar4 | 2;
      goto LAB_00014e92;
    }
    if (0x48 < iVar1) {
      if (iVar1 == 0x4b) {
        uVar4 = _keystate;
        uVar4 = uVar4 | 4;
      }
      else {
        if (iVar1 != 0x4d) goto LAB_00014e97;
        uVar4 = _keystate;
        uVar4 = uVar4 | 8;
      }
      goto LAB_00014e92;
    }
    if (iVar1 == 0x1d) {
      uVar4 = _keystate;
      uVar4 = uVar4 | 0x10;
      goto LAB_00014e92;
    }
  }
LAB_00014e97:
  _prog = 0;
LAB_00014e9e:
  out(0x20,0x20);
  return;
}

