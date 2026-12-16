// _setmode__Fs @ 00014600

void _setmode__Fs(short mode)

{
  undefined1 local_38 [28];
  short local_1c;
  
  local_1c = mode;
  ___dpmi_int(0x10,local_38);
  return;
}

