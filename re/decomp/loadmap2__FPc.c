// _loadmap2__FPc @ 000105ec

void _loadmap2__FPc(char *name)

{
  void *f;
  int iVar1;
  int iVar2;
  int iVar3;
  int local_c;
  int local_8;
  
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
  iVar1 = 1;
  if (0 < local_8) {
    do {
      iVar3 = 1;
      if (0 < local_c) {
        do {
          _fscanf(f,"%i",&_world1 + iVar1 * 4 + iVar3 * 0x7c);
          iVar2 = iVar1 * 4 + iVar3 * 0x7c;
          if (*(int *)(&_world1 + iVar2) == -1) {
            *(undefined4 *)(&_world1 + iVar2) = 8;
          }
          else if (*(int *)(&_world1 + iVar2) < 0) {
            *(undefined4 *)(&_world1 + iVar2) = 0;
          }
          iVar3 = iVar3 + 1;
        } while (iVar3 <= local_c);
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 <= local_8);
  }
  _fclose(f);
  return;
}

