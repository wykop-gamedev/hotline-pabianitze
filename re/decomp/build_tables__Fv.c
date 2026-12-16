// _build_tables__Fv @ 00014a8c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _build_tables__Fv(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  
  uVar2 = 0;
  do {
    dVar6 = _DAT_00014a54 + _gcc2_compiled_ * (double)(int)uVar2;
    dVar4 = _tan(dVar6);
    iVar3 = _tan_table;
    *(double *)(iVar3 + uVar2 * 8) = dVar4;
    iVar1 = _inv_tan_table;
    *(double *)(iVar1 + uVar2 * 8) = _DAT_00014a5c / dVar4;
    if (uVar2 < 0x3c0) {
      dVar4 = _fabs(*(double *)(iVar3 + uVar2 * 8) * _DAT_00014a64);
      iVar3 = _y_step;
    }
    else {
      dVar4 = _fabs(*(double *)(iVar3 + uVar2 * 8) * _DAT_00014a64);
      iVar3 = _y_step;
      dVar4 = -dVar4;
    }
    *(double *)(iVar3 + uVar2 * 8) = dVar4;
    if (uVar2 - 0x1e0 < 0x3c0) {
      iVar3 = _inv_tan_table;
      dVar4 = _fabs(*(double *)(iVar3 + uVar2 * 8) * _DAT_00014a64);
      iVar3 = _x_step;
      dVar4 = -dVar4;
    }
    else {
      iVar3 = _inv_tan_table;
      dVar4 = _fabs(*(double *)(iVar3 + uVar2 * 8) * _DAT_00014a64);
      iVar3 = _x_step;
    }
    *(double *)(iVar3 + uVar2 * 8) = dVar4;
    iVar3 = _inv_cos_table;
    dVar4 = _cos(dVar6);
    *(double *)(iVar3 + uVar2 * 8) = _DAT_00014a5c / dVar4;
    iVar3 = _inv_sin_table;
    dVar4 = _sin(dVar6);
    *(double *)(iVar3 + uVar2 * 8) = _DAT_00014a5c / dVar4;
    iVar3 = _cost;
    dVar5 = _cos(dVar6);
    dVar4 = _DAT_00014a6c;
    *(int *)(iVar3 + uVar2 * 4) = (int)ROUND(dVar5 * _DAT_00014a64 * _DAT_00014a6c);
    iVar3 = _sint;
    dVar5 = _sin(dVar6);
    *(int *)(iVar3 + uVar2 * 4) = (int)ROUND(dVar4 * dVar5 * _DAT_00014a64);
    iVar3 = 1;
    do {
      iVar1 = _magict;
      dVar4 = _cos(dVar6);
      *(int *)(iVar1 + (iVar3 + uVar2 * 100) * 4) =
           (int)ROUND((_DAT_00014a74 / dVar4) / (double)iVar3);
      iVar3 = iVar3 + 1;
    } while (iVar3 < 100);
    uVar2 = uVar2 + 1;
  } while ((int)uVar2 < 0x780);
  iVar3 = -0xa0;
  do {
    dVar6 = _DAT_00014a54 + _gcc2_compiled_ * (double)iVar3;
    iVar1 = _cos_table;
    dVar4 = _cos(dVar6);
    *(double *)(iVar1 + 0x500 + iVar3 * 8) = (_DAT_00014a5c / dVar4) * _DAT_00014a7c;
    iVar1 = _sin_table;
    dVar6 = _sin(dVar6);
    *(double *)(iVar1 + 0x500 + iVar3 * 8) = (_DAT_00014a5c / dVar6) * _DAT_00014a7c;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0xa0);
  return;
}

