// _loadmap__FPc @ 0000fc5c

void _loadmap__FPc(char *name)

{
  undefined4 uVar1;
  int iVar2;
  void *f;
  undefined4 extraout_EAX;
  undefined4 extraout_EAX_00;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_28;
  int local_18;
  int local_14;
  int local_c;
  int local_8;
  
  _glin = 0;
  _glin1 = 6;
  _fopen(name,"rt");
  if (f == (void *)0x0) {
    _printf("\nERROR: Cannot open %s\n",name);
                    /* WARNING: Subroutine does not return */
    _exit(1);
  }
  _fscanf(f,"%i",&local_8);
  _fscanf(f,"%i",&local_c);
  _fscanf(f,"%i",&_num_monsters);
  _fscanf(f,"%i",&_num_objects);
  iVar5 = _num_monsters;
  _malloc(iVar5 << 5);
  _monster = extraout_EAX;
  iVar5 = _num_objects;
  _malloc(iVar5 * 0x1c);
  _object = extraout_EAX_00;
  local_18 = 0;
  iVar5 = 0;
  local_14 = 1;
  do {
    if (local_8 < local_14) {
      _fclose(f);
      return;
    }
    iVar8 = 1;
    if (0 < local_c) {
      iVar6 = local_14 * 4;
      iVar7 = local_14 * 0x80;
      do {
        iVar3 = iVar8 * 0x7c;
        _fscanf(f,"%i",&_world + iVar6 + iVar3);
        local_28 = iVar6 + iVar3;
        iVar4 = *(int *)(&_world + local_28);
        if (iVar4 == -1) {
          _start_x = iVar8;
          _start_y = local_14;
LAB_000105b0:
          *(undefined4 *)(&_world + local_28) = 0;
        }
        else if (iVar4 == -5) {
          *(undefined4 *)(&_world + local_28) = 0;
          iVar3 = _monster;
          iVar4 = local_18 * 0x20;
          *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
          *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
          *(undefined4 *)(iVar3 + 8 + iVar4) = 1;
          *(undefined4 *)(iVar3 + 0xc + iVar4) = 0;
          *(undefined1 *)(iVar3 + 0x1c + iVar4) = 1;
          local_18 = local_18 + 1;
          Ram0005f7b0 = 0;
          Ram0005f7b4 = 1;
          Ram0005f7b8 = 0;
          Ram0005f7bc = 1;
          Ram0005f7c0 = 0;
          Ram0005f7c4 = 0;
          Ram0005f7c8 = 1;
          Ram0005f7cc = 1;
          Ram0005f7d0 = 0;
          Ram0005f7d4 = 1;
          _ludzi1 = 0;
        }
        else {
          if (iVar4 + 0x17U < 4) {
            iVar3 = _object;
            iVar4 = iVar5 * 0x1c;
            *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
            *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
            uVar1 = __bom;
            *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
            *(undefined4 *)(iVar3 + 8 + iVar4) = 0x78;
            *(undefined4 *)(iVar3 + 0x14 + iVar4) = 1;
            if (*(int *)(&_world + local_28) == -0x14) {
              _min1 = iVar5;
            }
            if (*(int *)(&_world + local_28) == -0x15) {
              _min2 = iVar5;
            }
            if (*(int *)(&_world + local_28) == -0x16) {
              _min3 = iVar5;
            }
            if (*(int *)(&_world + local_28) == -0x17) {
              _min4 = iVar5;
            }
          }
          else if (iVar4 == -6) {
            iVar3 = _object;
            iVar4 = iVar5 * 0x1c;
            *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
            *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
            uVar1 = __vase;
            *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
            *(undefined4 *)(iVar3 + 8 + iVar4) = 0x32;
            *(undefined4 *)(iVar3 + 0x14 + iVar4) = 1;
          }
          else {
            if (iVar4 == -0x1d) {
              iVar3 = _object;
              iVar4 = iVar5 * 0x1c;
              *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
              *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
              uVar1 = __park;
              *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
              *(undefined4 *)(iVar3 + 8 + iVar4) = 0x55;
              goto LAB_00010596;
            }
            if (iVar4 == -0xd) {
              *(undefined4 *)(&_world + local_28) = 0;
              iVar3 = _object;
              iVar4 = iVar5 * 0x1c;
              *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
              *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
              uVar1 = _nic;
              *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
              *(undefined4 *)(iVar3 + 8 + iVar4) = 0x44;
              *(undefined4 *)(iVar3 + 0x14 + iVar4) = 0;
              _fore = iVar5;
              _cops = 0;
              Ram0005f5b0 = (double)iVar8;
              Ram0005f5b8 = (double)local_14;
            }
            else {
              if (iVar4 == -0x10) {
                iVar3 = _glin;
                iVar3 = iVar3 + 1;
                _glin = iVar3;
                *(undefined4 *)(&_world + local_28) = 0;
                *(int *)(&_pozycja1 + iVar3 * 4) = iVar8;
                *(int *)(&_pozycja2 + iVar3 * 4) = local_14;
                Ram0005f5e0 = (double)iVar8;
                Ram0005f5e8 = (double)local_14;
                goto LAB_000105bd;
              }
              if (iVar4 == -0xf) {
                *(undefined4 *)(&_world + local_28) = 0;
                iVar3 = _object;
                iVar4 = iVar5 * 0x1c;
                *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                uVar1 = _nic;
                *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                *(undefined4 *)(iVar3 + 8 + iVar4) = 0x45;
                *(undefined4 *)(iVar3 + 0x14 + iVar4) = 0;
                _fore1 = iVar5;
                _cops1 = 0;
              }
              else if (iVar4 == -0x13) {
                *(undefined4 *)(&_world + local_28) = 0;
                iVar3 = _object;
                iVar4 = iVar5 * 0x1c;
                *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                uVar1 = _nic;
                *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                *(undefined4 *)(iVar3 + 8 + iVar4) = 0x7d;
                *(undefined4 *)(iVar3 + 0x14 + iVar4) = 0;
                _limu = iVar5;
                Ram0005f5d0 = (double)iVar8;
                Ram0005f5c8 = (double)local_14;
              }
              else if (iVar4 == -0xe) {
                *(undefined4 *)(&_world + local_28) = 0;
                iVar3 = _object;
                iVar4 = iVar5 * 0x1c;
                *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                uVar1 = __copdet;
                *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                *(undefined4 *)(iVar3 + 8 + iVar4) = 0x4a;
                *(undefined4 *)(iVar3 + 0x14 + iVar4) = 1;
                _forf = iVar5;
              }
              else if (*(int *)(&_world + iVar6 + iVar3) == -0x12) {
                *(undefined4 *)(&_world + iVar6 + iVar3) = 0;
                iVar3 = _object;
                iVar4 = iVar5 * 0x1c;
                *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                uVar1 = __copdet;
                *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                *(undefined4 *)(iVar3 + 8 + iVar4) = 0x4a;
                *(undefined4 *)(iVar3 + 0x14 + iVar4) = 1;
                _forf1 = iVar5;
              }
              else if (*(int *)(&_world + iVar6 + iVar3) == -0xc) {
                iVar3 = _etap;
                if (iVar3 == 2) {
                  iVar3 = _object;
                  iVar4 = iVar5 * 0x1c;
                  *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                  *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                  uVar1 = __men;
                  *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                  *(undefined4 *)(iVar3 + 8 + iVar4) = 0x4d;
                  *(undefined4 *)(iVar3 + 0x14 + iVar4) = 0;
                }
                else {
                  if (iVar3 == 4) {
                    iVar3 = _object;
                    iVar4 = iVar5 * 0x1c;
                    *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                    *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                    uVar1 = _nic;
                    *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                    *(undefined4 *)(iVar3 + 8 + iVar4) = 0x7b;
                    *(undefined4 *)(iVar3 + 0x14 + iVar4) = 0;
                    _boba = iVar5;
                    goto LAB_0000ff6e;
                  }
                  if (iVar3 == 6) {
                    iVar3 = _object;
                    iVar4 = iVar5 * 0x1c;
                    *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                    *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                    uVar1 = __ter;
                    *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                    *(undefined4 *)(iVar3 + 8 + iVar4) = 0x7b;
                    *(undefined4 *)(iVar3 + 0x14 + iVar4) = 0;
                  }
                  else {
                    if (iVar3 != 0) goto LAB_0001038c;
                    iVar3 = _object;
                    iVar4 = iVar5 * 0x1c;
                    *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                    *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                    uVar1 = _nic;
                    *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                    *(undefined4 *)(iVar3 + 8 + iVar4) = 0x4d;
                    *(undefined4 *)(iVar3 + 0x14 + iVar4) = 1;
                  }
                }
                _pro = iVar5;
              }
              else {
LAB_0001038c:
                local_28 = iVar6 + iVar8 * 0x7c;
                iVar3 = *(int *)(&_world + local_28);
                if (iVar3 == -7) {
                  iVar3 = _object;
                  iVar4 = iVar5 * 0x1c;
                  *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                  *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                  uVar1 = __pole;
                  *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                  *(undefined4 *)(iVar3 + 8 + iVar4) = 0x7e;
                }
                else if (iVar3 == -8) {
                  iVar3 = _object;
                  iVar4 = iVar5 * 0x1c;
                  *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                  *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                  uVar1 = __kosz;
                  *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                  *(undefined4 *)(iVar3 + 8 + iVar4) = 0x5b;
                }
                else {
                  if (iVar3 != -0x25) {
                    if (iVar3 == -10) {
                      iVar4 = _object;
                      iVar2 = iVar5 * 0x1c;
                      *(uint *)(iVar4 + iVar2) = iVar8 << 7 | 0x40;
                      *(int *)(iVar4 + 4 + iVar2) = iVar7 + 0x40;
                      uVar1 = __car;
                      *(undefined4 *)(iVar4 + 0x10 + iVar2) = uVar1;
                      *(undefined4 *)(iVar4 + 8 + iVar2) = 0x80;
                      _last = iVar8;
                      _last1 = local_14;
                      _fan = iVar5;
                      *(undefined4 *)(iVar4 + 0x14 + iVar2) = 0;
                      iVar3 = _etap;
                      if (iVar3 == 5) {
                        *(undefined4 *)(&_world + local_28) = 0;
                        uVar1 = _nic;
                        *(undefined4 *)(iVar4 + 0x10 + iVar2) = uVar1;
                        *(undefined4 *)(iVar4 + 0x14 + iVar2) = 1;
                      }
                    }
                    else {
                      if (iVar3 != -0xb) {
                        if (iVar3 != -9) {
                          if (iVar3 < 0) goto LAB_000105b0;
                          goto LAB_000105bd;
                        }
                        iVar3 = _object;
                        iVar4 = iVar5 * 0x1c;
                        *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                        *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                        uVar1 = __tree;
                        *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                        *(undefined4 *)(iVar3 + 8 + iVar4) = 0x7f;
                        goto LAB_00010596;
                      }
                      iVar3 = _object;
                      iVar4 = iVar5 * 0x1c;
                      *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                      *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                      uVar1 = __car1;
                      *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                      *(undefined4 *)(iVar3 + 8 + iVar4) = 0x7f;
                      _wlast = iVar8;
                      _wlast1 = local_14;
                      _wfan = iVar5;
                    }
                    goto LAB_0000ff6e;
                  }
                  iVar3 = _object;
                  iVar4 = iVar5 * 0x1c;
                  *(uint *)(iVar3 + iVar4) = iVar8 << 7 | 0x40;
                  *(int *)(iVar3 + 4 + iVar4) = iVar7 + 0x40;
                  uVar1 = __polis;
                  *(undefined4 *)(iVar3 + 0x10 + iVar4) = uVar1;
                  *(undefined4 *)(iVar3 + 8 + iVar4) = 0x81;
                }
LAB_00010596:
                *(undefined4 *)(iVar3 + 0x14 + iVar5 * 0x1c) = 0;
              }
            }
          }
LAB_0000ff6e:
          iVar5 = iVar5 + 1;
        }
LAB_000105bd:
        iVar8 = iVar8 + 1;
      } while (iVar8 <= local_c);
    }
    local_14 = local_14 + 1;
  } while( true );
}

