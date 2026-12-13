longlong * FUN_1800adc10(longlong param_1,longlong *param_2,int param_3,undefined1 param_4)

{
  ulonglong uVar1;
  longlong *plVar2;
  undefined8 *puVar3;
  undefined1 auStackY_a8 [32];
  uint local_74;
  longlong *local_70;
  undefined8 *local_60;
  undefined8 uStack_58;
  undefined8 local_50;
  ulonglong uStack_48;
  undefined8 *local_40;
  undefined8 uStack_38;
  undefined8 local_30;
  ulonglong uStack_28;
  ulonglong local_20;
  
  local_20 = DAT_180115540 ^ (ulonglong)auStackY_a8;
  uStack_58 = 0;
  local_50 = 0;
  uStack_48 = 0xf;
  local_60 = (undefined8 *)0x0;
  uStack_38 = 0;
  local_30 = 0;
  uStack_28 = 0xf;
  local_40 = (undefined8 *)0x0;
  local_70 = param_2;
  FUN_180099fe0(*(longlong *)(param_1 + 0x30),param_4);
  uVar1 = FUN_180094b10(*(longlong *)(param_1 + 0x40),param_3,'\0',(longlong *)&local_60);
  FUN_1800414d0(&local_60,&local_40);
  *param_2 = 0;
  param_2[1] = 0;
  param_2[3] = 0xf;
  param_2[2] = 1;
  *(undefined2 *)param_2 = 0x7b;
  local_74 = (uint)uVar1;
  FUN_180049990(param_2,&DAT_180114728,&local_74,'\x01');
  FUN_180049e10(param_2,(undefined8 *)s_ExtraMsg_180114748,&local_60,'\x01');
  FUN_180049e10(param_2,&DAT_180114768,&local_40,'\0');
  uVar1 = param_2[2];
  if (param_2[3] == uVar1) {
    FUN_18001c7c0(param_2,1,0,&DAT_1800e8b80,1);
  }
  else {
    param_2[2] = uVar1 + 1;
    plVar2 = param_2;
    if (0xf < (ulonglong)param_2[3]) {
      plVar2 = (longlong *)*param_2;
    }
    *(undefined2 *)((longlong)plVar2 + uVar1) = 0x7d;
  }
  if (0xf < uStack_28) {
    puVar3 = local_40;
    if ((0xfff < uStack_28 + 1) &&
       (puVar3 = (undefined8 *)local_40[-1],
       0x1f < (ulonglong)((longlong)local_40 + (-8 - (longlong)puVar3)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(puVar3);
  }
  local_30 = 0;
  uStack_28 = 0xf;
  local_40 = (undefined8 *)((ulonglong)local_40 & 0xffffffffffffff00);
  if (0xf < uStack_48) {
    puVar3 = local_60;
    if ((0xfff < uStack_48 + 1) &&
       (puVar3 = (undefined8 *)local_60[-1],
       0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)puVar3)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(puVar3);
  }
  return param_2;
}



void FUN_180099fe0(longlong param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x210) = param_2;
  return;
}

ulonglong FUN_180094b10(longlong param_1,int param_2,char param_3,longlong *param_4)

{
  int *piVar1;
  longlong *plVar2;
  uint uVar3;
  longlong lVar4;
  char cVar5;
  longlong lVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  undefined8 *******pppppppuVar9;
  longlong *plVar10;
  ulonglong uVar11;
  longlong *plVar12;
  int iVar13;
  longlong *plVar14;
  ulonglong uVar15;
  undefined8 ******local_res8;
  undefined8 *******local_68;
  longlong *plStack_60;
  undefined8 *******local_58;
  longlong *plStack_50;
  
  uVar15 = (ulonglong)param_2;
  *(int *)(param_1 + 0x58) = param_2;
  lVar4 = *(longlong *)(param_1 + 0x10);
  if ((lVar4 != 0) && (*(longlong *)(lVar4 + 0xd0) != *(longlong *)(lVar4 + 0xd8))) {
    plVar14 = *(longlong **)(lVar4 + 0x100);
    for (plVar12 = *(longlong **)(lVar4 + 0xf8); plVar12 != plVar14; plVar12 = plVar12 + 2) {
      lVar4 = *plVar12;
      uVar3 = *(uint *)(lVar4 + 200);
      if (uVar3 != 0xffffffff) {
        lVar6 = FUN_180015f80(*(longlong *)(*(longlong *)(param_1 + 0x10) + 8),uVar3);
        *(int *)(lVar4 + 0xcc) = (int)lVar6;
      }
      lVar4 = *plVar12;
      uVar11 = 0;
      lVar6 = *(longlong *)(lVar4 + 0x40);
      if (*(longlong *)(lVar4 + 0x48) - lVar6 >> 2 != 0) {
        do {
          lVar6 = FUN_180015f80(*(longlong *)(*(longlong *)(param_1 + 0x10) + 8),
                                *(uint *)(lVar6 + uVar11 * 4));
          *(int *)(*(longlong *)(lVar4 + 0x28) + uVar11 * 4) = (int)lVar6;
          uVar11 = uVar11 + 1;
          lVar6 = *(longlong *)(lVar4 + 0x40);
        } while (uVar11 < (ulonglong)(*(longlong *)(lVar4 + 0x48) - lVar6 >> 2));
      }
    }
    lVar4 = *(longlong *)(param_1 + 0x10);
    if (param_3 == '\0') {
      cVar5 = FUN_180099600(lVar4);
      if (cVar5 != '\0') {
        FUN_180099e60(*(longlong *)(param_1 + 0x10));
        FUN_18009a000(*(longlong *)(param_1 + 0x10),0);
      }
      lVar4 = *(longlong *)(param_1 + 0x10);
      uVar11 = FUN_180016460(*(longlong *)(lVar4 + 8));
      plVar14 = *(longlong **)(lVar4 + 0xd8);
      plVar12 = *(longlong **)(lVar4 + 0xd0);
      if (plVar12 != plVar14) {
        plVar10 = plVar12;
        do {
          if (*(char *)*plVar10 != '\0') {
            do {
              uVar8 = 0;
              if (*(char *)*plVar12 == '\0') {
                uVar8 = uVar15;
              }
              if (uVar8 < uVar11) {
                local_58 = &local_68;
                do {
                  local_res8 = (undefined8 ******)0x0;
                  if (plVar12[1] != 0) {
                    LOCK();
                    piVar1 = (int *)(plVar12[1] + 8);
                    *piVar1 = *piVar1 + 1;
                    UNLOCK();
                  }
                  local_68 = (undefined8 *******)*plVar12;
                  plStack_60 = (longlong *)plVar12[1];
                  iVar13 = (int)uVar8;
                  if (*(char *)(local_68 + 4) == '\x03') {
                    local_res8 = local_68[3];
                    if (*(int *)(local_68 + 0x19) != -1) {
                      FUN_180016480(*(longlong *)(*(longlong *)(param_1 + 0x10) + 8),
                                    (longlong)iVar13,(longlong)*(int *)((longlong)local_68 + 0xcc),
                                    local_res8);
                    }
                    plVar10 = plStack_60;
                    if (plStack_60 != (longlong *)0x0) {
                      LOCK();
                      plVar2 = plStack_60 + 1;
                      lVar4 = *plVar2;
                      *(int *)plVar2 = (int)*plVar2 + -1;
                      UNLOCK();
                      if ((int)lVar4 == 1) {
                        (**(code **)*plStack_60)(plStack_60);
                        LOCK();
                        piVar1 = (int *)((longlong)plVar10 + 0xc);
                        iVar13 = *piVar1;
                        *piVar1 = *piVar1 + -1;
                        UNLOCK();
                        if (iVar13 == 1) {
                          (**(code **)(*plVar10 + 8))(plVar10);
                        }
                      }
                    }
                  }
                  else {
                    uVar7 = FUN_18008eae0(param_1,(longlong *)(local_68 + 0xb),iVar13,0,
                                          (ulonglong *)&local_res8,param_4,
                                          *(uint *)((longlong)local_68 + 0x11c));
                    if ((int)uVar7 != 0) {
                      pppppppuVar9 = &local_68;
                      goto LAB_180094f94;
                    }
                    if ((*(char *)(local_68 + 4) == '\x01') && (*(int *)(local_68 + 0x19) != -1)) {
                      FUN_180016480(*(longlong *)(*(longlong *)(param_1 + 0x10) + 8),
                                    (longlong)iVar13,(longlong)*(int *)((longlong)local_68 + 0xcc),
                                    local_res8);
                    }
                    FUN_180017590((longlong)&local_68);
                  }
                  uVar8 = uVar8 + 1;
                } while (uVar8 < uVar11);
              }
              plVar12 = plVar12 + 2;
              if (plVar12 == plVar14) {
                return 0;
              }
            } while( true );
          }
          plVar10 = plVar10 + 2;
        } while (plVar10 != plVar14);
      }
      for (; uVar15 < uVar11; uVar15 = uVar15 + 1) {
        plVar14 = *(longlong **)(lVar4 + 0xd0);
        plVar12 = *(longlong **)(lVar4 + 0xd8);
        if (plVar14 != plVar12) {
          local_58 = &local_68;
          do {
            local_res8 = (undefined8 ******)0x0;
            if (plVar14[1] != 0) {
              LOCK();
              piVar1 = (int *)(plVar14[1] + 8);
              *piVar1 = *piVar1 + 1;
              UNLOCK();
            }
            local_68 = (undefined8 *******)*plVar14;
            plStack_60 = (longlong *)plVar14[1];
            iVar13 = (int)uVar15;
            if (*(char *)(local_68 + 4) == '\x03') {
              local_res8 = local_68[3];
              if (*(int *)(local_68 + 0x19) != -1) {
                FUN_180016480(*(longlong *)(*(longlong *)(param_1 + 0x10) + 8),(longlong)iVar13,
                              (longlong)*(int *)((longlong)local_68 + 0xcc),local_res8);
              }
              plVar10 = plStack_60;
              if (plStack_60 != (longlong *)0x0) {
                LOCK();
                plVar2 = plStack_60 + 1;
                lVar6 = *plVar2;
                *(int *)plVar2 = (int)*plVar2 + -1;
                UNLOCK();
                if ((int)lVar6 == 1) {
                  (**(code **)*plStack_60)(plStack_60);
                  LOCK();
                  piVar1 = (int *)((longlong)plVar10 + 0xc);
                  iVar13 = *piVar1;
                  *piVar1 = *piVar1 + -1;
                  UNLOCK();
                  if (iVar13 == 1) {
                    (**(code **)(*plVar10 + 8))(plVar10);
                  }
                }
              }
            }
            else {
              uVar8 = FUN_18008eae0(param_1,(longlong *)(local_68 + 0xb),iVar13,0,
                                    (ulonglong *)&local_res8,param_4,
                                    *(uint *)((longlong)local_68 + 0x11c));
              if ((int)uVar8 != 0) {
                FUN_180017590((longlong)&local_68);
                return uVar8 & 0xffffffff;
              }
              if ((*(char *)(local_68 + 4) == '\x01') && (*(int *)(local_68 + 0x19) != -1)) {
                FUN_180016480(*(longlong *)(*(longlong *)(param_1 + 0x10) + 8),(longlong)iVar13,
                              (longlong)*(int *)((longlong)local_68 + 0xcc),local_res8);
              }
              FUN_180017590((longlong)&local_68);
            }
            plVar14 = plVar14 + 2;
          } while (plVar14 != plVar12);
        }
      }
    }
    else {
      plVar14 = *(longlong **)(lVar4 + 0xd0);
      plVar12 = *(longlong **)(lVar4 + 0xd8);
      if (plVar14 != plVar12) {
        local_68 = &local_58;
        do {
          local_res8 = (undefined8 ******)0x0;
          if (plVar14[1] != 0) {
            LOCK();
            piVar1 = (int *)(plVar14[1] + 8);
            *piVar1 = *piVar1 + 1;
            UNLOCK();
          }
          local_58 = (undefined8 *******)*plVar14;
          plVar10 = (longlong *)plVar14[1];
          plStack_50 = plVar10;
          if (*(char *)(local_58 + 4) == '\x03') {
            local_res8 = local_58[3];
            if (plVar10 != (longlong *)0x0) {
              LOCK();
              plVar2 = plVar10 + 1;
              lVar4 = *plVar2;
              *(int *)plVar2 = (int)*plVar2 + -1;
              UNLOCK();
              if ((int)lVar4 == 1) {
                (**(code **)*plVar10)(plVar10);
                LOCK();
                piVar1 = (int *)((longlong)plVar10 + 0xc);
                iVar13 = *piVar1;
                *piVar1 = *piVar1 + -1;
                UNLOCK();
                if (iVar13 == 1) {
                  (**(code **)(*plVar10 + 8))(plVar10);
                }
              }
            }
          }
          else {
            uVar7 = FUN_18008eae0(param_1,(longlong *)(local_58 + 0xb),0,1,(ulonglong *)&local_res8,
                                  param_4,*(uint *)((longlong)local_58 + 0x11c));
            pppppppuVar9 = &local_58;
            if ((int)uVar7 != 0) {
LAB_180094f94:
              FUN_180017590((longlong)pppppppuVar9);
              return uVar7 & 0xffffffff;
            }
            FUN_180017590((longlong)pppppppuVar9);
          }
          plVar14 = plVar14 + 2;
          if (plVar14 == plVar12) {
            return 0;
          }
        } while( true );
      }
    }
  }
  return 0;
}

ulonglong FUN_18008eae0(undefined8 *param_1,longlong *param_2,int param_3,char param_4,
                       ulonglong *param_5,longlong *param_6,uint param_7)

{
  int *piVar1;
  char *pcVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  longlong lVar6;
  bool bVar7;
  undefined4 uVar8;
  int iVar9;
  uint uVar10;
  longlong *plVar11;
  undefined4 extraout_var;
  longlong *plVar12;
  longlong *plVar13;
  ulonglong *puVar14;
  char *pcVar15;
  ulonglong uVar16;
  longlong lVar17;
  undefined8 *puVar18;
  int iVar19;
  longlong lVar20;
  ulonglong uVar21;
  longlong lVar22;
  undefined4 uVar23;
  double dVar24;
  int local_148;
  int local_144;
  longlong local_140;
  double local_138;
  longlong *local_130;
  longlong *plStack_128;
  longlong *local_120;
  longlong *local_118;
  undefined8 *local_110;
  undefined8 *puStack_108;
  undefined8 *local_100;
  longlong *local_f8;
  char *local_f0;
  longlong *plStack_e8;
  longlong *local_e0;
  longlong *local_d8;
  longlong *local_d0;
  longlong *local_c8;
  longlong local_c0;
  longlong *local_b8;
  ulonglong local_b0;
  longlong local_a8;
  longlong *local_a0;
  longlong local_98;
  longlong *local_90;
  
  puVar18 = (undefined8 *)*param_2;
  if (puVar18 == (undefined8 *)param_2[1]) {
    return 0;
  }
  lVar17 = param_2[1] - (longlong)puVar18 >> 4;
  if ((lVar17 == 2) && (*(char *)*puVar18 == '\x02')) {
    plVar11 = FUN_180094a50((longlong)*puVar18,(longlong *)&local_d0);
    uVar8 = FUN_1800946e0(param_1,plVar11,param_3,param_4,param_6,(double *)param_5);
    return CONCAT44(extraout_var,uVar8);
  }
  iVar9 = (int)lVar17;
  uVar21 = (ulonglong)iVar9;
  local_110 = (undefined8 *)0x0;
  puStack_108 = (undefined8 *)0x0;
  local_100 = (undefined8 *)0x0;
  local_b0 = uVar21;
  if (iVar9 != 0) {
    if (0xfffffffffffffff < uVar21) {
                    /* WARNING: Subroutine does not return */
      FUN_180015b70();
    }
    uVar16 = uVar21 * 0x10;
    if (uVar16 == 0) {
      local_110 = (undefined8 *)0x0;
      local_100 = (undefined8 *)0x0;
    }
    else {
      if (uVar16 < 0x1000) {
        local_110 = (undefined8 *)FUN_1800c775c(uVar16);
      }
      else {
        if (uVar16 + 0x27 <= uVar16) {
                    /* WARNING: Subroutine does not return */
          FUN_1800158e0();
        }
        lVar17 = FUN_1800c775c(uVar16 + 0x27);
        if (lVar17 == 0) goto LAB_18008fcd5;
        local_110 = (undefined8 *)(lVar17 + 0x27U & 0xffffffffffffffe0);
        local_110[-1] = lVar17;
      }
      local_100 = local_110 + uVar21 * 2;
    }
    puStack_108 = local_110;
    uVar16 = uVar21;
    do {
      *puStack_108 = 0;
      puStack_108[1] = 0;
      puStack_108 = puStack_108 + 2;
      uVar16 = uVar16 - 1;
    } while (uVar16 != 0);
  }
  local_118 = (longlong *)FUN_1800c775c(0x30);
  if (local_118 == (longlong *)0x0) {
    local_c8 = (longlong *)0x0;
  }
  else {
    *local_118 = 0;
    local_118[1] = 0;
    *(undefined4 *)(local_118 + 1) = 1;
    *(undefined4 *)((longlong)local_118 + 0xc) = 1;
    *local_118 = (longlong)std::_Ref_count_obj2<>::vftable;
    local_118[4] = 0;
    local_118[5] = 0;
    *(undefined1 *)(local_118 + 2) = 3;
    local_118[3] = 0;
    local_c8 = local_118;
  }
  bVar5 = false;
  bVar4 = false;
  bVar3 = false;
  local_d0 = local_c8 + 2;
  *(undefined1 *)local_d0 = 3;
  local_c8[3] = 0x4069000000000000;
  if (local_c8 != (longlong *)0x0) {
    LOCK();
    *(int *)(local_c8 + 1) = (int)local_c8[1] + 1;
    UNLOCK();
  }
  *local_110 = local_d0;
  plVar11 = (longlong *)local_110[1];
  local_110[1] = local_c8;
  if (plVar11 != (longlong *)0x0) {
    LOCK();
    plVar13 = plVar11 + 1;
    lVar17 = *plVar13;
    *(int *)plVar13 = (int)*plVar13 + -1;
    UNLOCK();
    if ((int)lVar17 == 1) {
      (**(code **)*plVar11)(plVar11);
      LOCK();
      piVar1 = (int *)((longlong)plVar11 + 0xc);
      iVar19 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar19 == 1) {
        (**(code **)(*plVar11 + 8))(plVar11);
      }
    }
  }
  local_130 = (longlong *)0x0;
  plStack_128 = (longlong *)0x0;
  local_120 = (longlong *)0x0;
  if (iVar9 != 0) {
    if (0xfffffffffffffff < uVar21) {
                    /* WARNING: Subroutine does not return */
      FUN_180015b70();
    }
    uVar16 = uVar21 * 0x10;
    if (uVar16 == 0) {
      local_130 = (longlong *)0x0;
      local_120 = (longlong *)0x0;
    }
    else {
      if (uVar16 < 0x1000) {
        local_130 = (longlong *)FUN_1800c775c(uVar16);
      }
      else {
        if (uVar16 + 0x27 <= uVar16) {
                    /* WARNING: Subroutine does not return */
          FUN_1800158e0();
        }
        lVar17 = FUN_1800c775c(uVar16 + 0x27);
        if (lVar17 == 0) goto LAB_18008fc05;
        local_130 = (longlong *)(lVar17 + 0x27U & 0xffffffffffffffe0);
        local_130[-1] = lVar17;
      }
      local_120 = local_130 + uVar21 * 2;
    }
    plStack_128 = local_130;
    do {
      *plStack_128 = 0;
      plStack_128[1] = 0;
      plStack_128 = plStack_128 + 2;
      uVar21 = uVar21 - 1;
    } while (uVar21 != 0);
  }
  iVar19 = 0;
  local_144 = 0;
  local_148 = 1;
  local_f0 = (char *)0x0;
  plStack_e8 = (longlong *)0x0;
  if (0 < iVar9) {
    lVar22 = 0;
    lVar17 = 1;
    local_140 = 1;
    lVar20 = 0;
    do {
      puVar18 = (undefined8 *)(lVar22 * 0x10 + *param_2);
      pcVar15 = (char *)*puVar18;
      if (*pcVar15 == '\x03') {
        if (*(char *)local_110[lVar17 * 2 + -2] != '\x03') {
          plVar11 = local_110 + (lVar17 + -1) * 2;
          iVar9 = 0x19;
          if (*(char *)*plVar11 != '\x03') {
            iVar9 = 0x32;
          }
          goto LAB_18008ef40;
        }
        break;
      }
      if (*pcVar15 == '\0') {
        if (*(double *)(pcVar15 + 8) == 89.0) {
          lVar22 = lVar22 + 1;
          goto LAB_18008f732;
        }
        plVar11 = local_110 + (lVar17 + -1) * 2;
        iVar9 = -1;
        pcVar2 = (char *)*plVar11;
        uVar10 = (uint)*(double *)(pcVar2 + 8);
        switch((int)*(double *)(pcVar15 + 8)) {
        case 0xf:
        case 0x14:
        case 0x19:
        case 0x1e:
        case 0x23:
        case 0x28:
        case 0x2d:
        case 0x32:
        case 0x3c:
        case 0x41:
        case 0x46:
        case 0x4b:
        case 0x50:
          if ((*pcVar2 == '\x03') ||
             ((*pcVar2 == '\0' &&
              ((bVar7 = FUN_180090880(param_1,(int)*(double *)(pcVar15 + 8),uVar10), bVar7 ||
               (uVar10 == 100)))))) {
            iVar9 = 0x28;
          }
          else {
            iVar9 = 0x32;
          }
          break;
        default:
          goto switchD_18008eee3_caseD_10;
        case 0x5a:
          iVar9 = 0x5a;
          if (**(char **)(*param_2 + (lVar22 + 1) * 0x10) != '\0') {
            iVar9 = 0x55;
          }
          break;
        case 0x5f:
          if ((*pcVar2 == '\0') && (uVar10 == 100)) goto LAB_18008eff9;
          goto LAB_18008f292;
        case 100:
          goto switchD_18008eee3_caseD_64;
        }
LAB_18008ef40:
        if (iVar9 == 0x19) {
LAB_18008eff9:
          local_148 = local_148 + -1;
          local_140 = local_140 + -1;
          lVar22 = lVar22 + 1;
          lVar17 = local_140;
          iVar19 = local_144;
        }
        else {
switchD_18008eee3_caseD_10:
          if (iVar9 == 0x28) {
switchD_18008eee3_caseD_64:
            FUN_18008a850(local_110 + (longlong)local_148 * 2,puVar18);
            local_148 = local_148 + 1;
            local_140 = local_140 + 1;
            lVar22 = lVar22 + 1;
            lVar17 = local_140;
            iVar19 = local_144;
          }
          else if (iVar9 == 0x32) {
LAB_18008f292:
            if (local_144 == 0) goto LAB_18008fb2e;
            dVar24 = *(double *)(*plVar11 + 8);
            local_148 = local_148 + -1;
            local_140 = local_140 + -1;
            local_118 = (longlong *)0x0;
            local_138 = 0.0;
            pcVar15 = (char *)local_130[lVar20 * 2 + -2];
            if (*pcVar15 == '\x02') {
              plVar11 = FUN_180094a50((longlong)pcVar15,&local_98);
              uVar10 = FUN_1800946e0(param_1,plVar11,param_3,param_4,param_6,&local_138);
              uVar21 = (ulonglong)uVar10;
              if (uVar10 != 0) goto LAB_18008fb3e;
            }
            else {
              local_138 = *(double *)(pcVar15 + 8);
            }
            plVar11 = plStack_e8;
            if (local_144 < 2) {
              FUN_18003f990(param_6,&DAT_180114608,param_7);
              uVar21 = 4;
              goto LAB_18008fb3e;
            }
            plVar13 = local_130 + (lVar20 + -2) * 2;
            if (plVar13[1] != 0) {
              LOCK();
              piVar1 = (int *)(plVar13[1] + 8);
              *piVar1 = *piVar1 + 1;
              UNLOCK();
            }
            pcVar15 = (char *)*plVar13;
            plVar13 = (longlong *)plVar13[1];
            local_f0 = pcVar15;
            if (plStack_e8 != (longlong *)0x0) {
              LOCK();
              plVar12 = plStack_e8 + 1;
              lVar17 = *plVar12;
              *(int *)plVar12 = (int)*plVar12 + -1;
              UNLOCK();
              if ((int)lVar17 == 1) {
                puVar18 = (undefined8 *)*plStack_e8;
                plStack_e8 = plVar13;
                (*(code *)*puVar18)(plVar11);
                LOCK();
                piVar1 = (int *)((longlong)plVar11 + 0xc);
                iVar9 = *piVar1;
                *piVar1 = *piVar1 + -1;
                UNLOCK();
                plVar13 = plStack_e8;
                if (iVar9 == 1) {
                  (**(code **)(*plVar11 + 8))(plVar11);
                  plVar13 = plStack_e8;
                }
              }
              plStack_e8 = plVar13;
              plVar13 = plStack_e8;
            }
            plStack_e8 = plVar13;
            if (*local_f0 == '\x02') {
              plVar11 = FUN_180094a50((longlong)local_f0,&local_c0);
              uVar10 = FUN_1800946e0(param_1,plVar11,param_3,param_4,param_6,(double *)&local_118);
              uVar21 = (ulonglong)uVar10;
              if (uVar10 != 0) goto LAB_18008fb3e;
              uVar8 = SUB84(local_118,0);
              uVar23 = (undefined4)((ulonglong)local_118 >> 0x20);
            }
            else {
              local_118 = *(longlong **)(pcVar15 + 8);
              uVar8 = SUB84(local_118,0);
              uVar23 = (undefined4)((ulonglong)local_118 >> 0x20);
            }
            switch((int)dVar24) {
            case 0xf:
              if ((double)CONCAT44(uVar23,uVar8) == 0.0) {
LAB_18008f577:
                if (local_138 == 0.0) goto LAB_18008f57f;
              }
              dVar24 = 1.0;
              break;
            default:
switchD_18008f442_caseD_10:
              dVar24 = 0.0;
              break;
            case 0x14:
              if ((double)CONCAT44(uVar23,uVar8) != 0.0) goto LAB_18008f577;
LAB_18008f57f:
              dVar24 = 0.0;
              break;
            case 0x19:
              bVar7 = FUN_18001eaf0((double)CONCAT44(uVar23,uVar8),local_138);
              dVar24 = (double)bVar7;
              break;
            case 0x1e:
              bVar7 = FUN_18001eaf0((double)CONCAT44(uVar23,uVar8),local_138);
              dVar24 = (double)!bVar7;
              break;
            case 0x23:
              dVar24 = (double)((double)CONCAT44(uVar23,uVar8) <= local_138);
              break;
            case 0x28:
              bVar7 = FUN_18001eaf0((double)CONCAT44(uVar23,uVar8),local_138);
              dVar24 = (double)(!bVar7 && (double)local_118 < local_138);
              break;
            case 0x2d:
              dVar24 = (double)(local_138 <= (double)CONCAT44(uVar23,uVar8));
              break;
            case 0x32:
              bVar7 = FUN_18001eaf0((double)CONCAT44(uVar23,uVar8),local_138);
              dVar24 = (double)(!bVar7 && local_138 < (double)local_118);
              break;
            case 0x3c:
            case 0x5a:
              dVar24 = (double)CONCAT44(uVar23,uVar8) - local_138;
              break;
            case 0x41:
              dVar24 = local_138 + (double)CONCAT44(uVar23,uVar8);
              break;
            case 0x46:
              bVar7 = FUN_18001eaf0(local_138,0.0);
              if (bVar7) goto switchD_18008f442_caseD_10;
              dVar24 = (double)((int)(double)local_118 % (int)local_138);
              break;
            case 0x4b:
              dVar24 = local_138 * (double)CONCAT44(uVar23,uVar8);
              break;
            case 0x50:
              bVar7 = FUN_18001eaf0(local_138,0.0);
              if (bVar7) {
                dVar24 = 0.0;
              }
              else {
                dVar24 = (double)local_118 / local_138;
              }
            }
            local_f8 = (longlong *)FUN_1800c775c(0x30);
            if (local_f8 == (longlong *)0x0) {
              plVar13 = (longlong *)0x0;
              DAT_00000010 = 1;
              plVar11 = (longlong *)&DAT_00000010;
              plVar12 = local_130 + (lVar20 + -2) * 2;
              _DAT_00000018 = dVar24;
            }
            else {
              *local_f8 = 0;
              local_f8[1] = 0;
              *(undefined4 *)(local_f8 + 1) = 1;
              *(undefined4 *)((longlong)local_f8 + 0xc) = 1;
              *local_f8 = (longlong)std::_Ref_count_obj2<>::vftable;
              local_f8[4] = 0;
              local_f8[5] = 0;
              *(undefined1 *)(local_f8 + 2) = 3;
              local_f8[3] = 0;
              plVar11 = local_f8 + 2;
              *(undefined1 *)plVar11 = 1;
              local_f8[3] = (longlong)dVar24;
              plVar12 = local_130 + (lVar20 + -2) * 2;
              plVar13 = local_f8;
              if (local_f8 != (longlong *)0x0) {
                LOCK();
                *(int *)(local_f8 + 1) = (int)local_f8[1] + 1;
                UNLOCK();
              }
            }
            *plVar12 = (longlong)plVar11;
            plVar11 = (longlong *)plVar12[1];
            plVar12[1] = (longlong)plVar13;
            if (plVar11 != (longlong *)0x0) {
              LOCK();
              plVar12 = plVar11 + 1;
              lVar17 = *plVar12;
              *(int *)plVar12 = (int)*plVar12 + -1;
              UNLOCK();
              if ((int)lVar17 == 1) {
                (**(code **)*plVar11)(plVar11);
                LOCK();
                piVar1 = (int *)((longlong)plVar11 + 0xc);
                iVar9 = *piVar1;
                *piVar1 = *piVar1 + -1;
                UNLOCK();
                if (iVar9 == 1) {
                  (**(code **)(*plVar11 + 8))(plVar11);
                }
              }
            }
            local_144 = local_144 + -1;
            lVar20 = lVar20 + -1;
            lVar17 = local_140;
            iVar19 = local_144;
            if (plVar13 != (longlong *)0x0) {
              LOCK();
              plVar11 = plVar13 + 1;
              lVar6 = *plVar11;
              *(int *)plVar11 = (int)*plVar11 + -1;
              UNLOCK();
              if ((int)lVar6 == 1) {
                (**(code **)*plVar13)(plVar13);
                LOCK();
                piVar1 = (int *)((longlong)plVar13 + 0xc);
                iVar9 = *piVar1;
                *piVar1 = *piVar1 + -1;
                UNLOCK();
                if (iVar9 == 1) {
                  (**(code **)(*plVar13 + 8))(plVar13);
                }
              }
            }
          }
          else if (iVar9 == 0x55) {
            local_f8 = (longlong *)FUN_1800c775c(0x30);
            if (local_f8 == (longlong *)0x0) {
              plVar11 = (longlong *)0x0;
            }
            else {
              *local_f8 = 0;
              local_f8[1] = 0;
              *(undefined4 *)(local_f8 + 1) = 1;
              *(undefined4 *)((longlong)local_f8 + 0xc) = 1;
              *local_f8 = (longlong)std::_Ref_count_obj2<>::vftable;
              local_f8[4] = 0;
              local_f8[5] = 0;
              *(undefined1 *)(local_f8 + 2) = 3;
              local_f8[3] = 0;
              plVar11 = local_f8;
            }
            plVar13 = plVar11 + 2;
            *(undefined1 *)plVar13 = 1;
            pcVar15 = *(char **)(*param_2 + (lVar22 + 1) * 0x10);
            local_e0 = plVar13;
            local_d8 = plVar11;
            if (*pcVar15 == '\x01') {
              puVar14 = (ulonglong *)(pcVar15 + 8);
            }
            else {
              plVar12 = FUN_180094a50((longlong)pcVar15,&local_a8);
              uVar10 = FUN_1800946e0(param_1,plVar12,param_3,param_4,param_6,(double *)param_5);
              uVar21 = (ulonglong)uVar10;
              if (uVar10 != 0) {
                if (plVar11 != (longlong *)0x0) {
                  LOCK();
                  plVar13 = plVar11 + 1;
                  lVar17 = *plVar13;
                  *(int *)plVar13 = (int)*plVar13 + -1;
                  UNLOCK();
                  if ((int)lVar17 == 1) {
                    (**(code **)*plVar11)(plVar11);
                    LOCK();
                    piVar1 = (int *)((longlong)plVar11 + 0xc);
                    iVar9 = *piVar1;
                    *piVar1 = *piVar1 + -1;
                    UNLOCK();
                    if (iVar9 == 1) {
                      (**(code **)(*plVar11 + 8))(plVar11);
                    }
                  }
                }
                goto LAB_18008fb3e;
              }
              puVar14 = param_5;
            }
            plVar11[3] = *puVar14 ^ 0x8000000000000000;
            plVar12 = local_130 + lVar20 * 2;
            if (plVar11 != (longlong *)0x0) {
              LOCK();
              *(int *)(plVar11 + 1) = (int)plVar11[1] + 1;
              UNLOCK();
              plVar11 = local_d8;
              plVar13 = local_e0;
            }
            *plVar12 = (longlong)plVar13;
            plVar13 = (longlong *)plVar12[1];
            plVar12[1] = (longlong)plVar11;
            if (plVar13 != (longlong *)0x0) {
              LOCK();
              plVar11 = plVar13 + 1;
              lVar17 = *plVar11;
              *(int *)plVar11 = (int)*plVar11 + -1;
              UNLOCK();
              if ((int)lVar17 == 1) {
                (**(code **)*plVar13)(plVar13);
                LOCK();
                piVar1 = (int *)((longlong)plVar13 + 0xc);
                iVar9 = *piVar1;
                *piVar1 = *piVar1 + -1;
                UNLOCK();
                if (iVar9 == 1) {
                  (**(code **)(*plVar13 + 8))(plVar13);
                }
              }
              plVar11 = local_d8;
            }
            plVar13 = local_d8;
            local_144 = local_144 + 1;
            lVar20 = lVar20 + 1;
            lVar22 = lVar22 + 2;
            lVar17 = local_140;
            iVar19 = local_144;
            if (plVar11 != (longlong *)0x0) {
              LOCK();
              plVar11 = plVar11 + 1;
              lVar6 = *plVar11;
              *(int *)plVar11 = (int)*plVar11 + -1;
              UNLOCK();
              if ((int)lVar6 == 1) {
                (**(code **)*local_d8)(local_d8);
                LOCK();
                piVar1 = (int *)((longlong)plVar13 + 0xc);
                iVar9 = *piVar1;
                *piVar1 = *piVar1 + -1;
                UNLOCK();
                if (iVar9 == 1) {
                  (**(code **)(*local_d8 + 8))();
                }
              }
            }
          }
          else {
            lVar17 = local_140;
            iVar19 = local_144;
            if (iVar9 == 0x5a) {
              local_f8 = (longlong *)FUN_1800c775c(0x30);
              if (local_f8 == (longlong *)0x0) {
                plVar13 = (longlong *)0x0;
                DAT_00000010 = 1;
                _DAT_00000018 = 0.0;
                plVar11 = (longlong *)&DAT_00000010;
                plVar12 = local_130 + lVar20 * 2;
              }
              else {
                *local_f8 = 0;
                local_f8[1] = 0;
                *(undefined4 *)(local_f8 + 1) = 1;
                *(undefined4 *)((longlong)local_f8 + 0xc) = 1;
                *local_f8 = (longlong)std::_Ref_count_obj2<>::vftable;
                local_f8[4] = 0;
                local_f8[5] = 0;
                *(undefined1 *)(local_f8 + 2) = 3;
                local_f8[3] = 0;
                plVar11 = local_f8 + 2;
                *(undefined1 *)plVar11 = 1;
                local_f8[3] = 0;
                plVar12 = local_130 + lVar20 * 2;
                plVar13 = local_f8;
                if (local_f8 != (longlong *)0x0) {
                  LOCK();
                  *(int *)(local_f8 + 1) = (int)local_f8[1] + 1;
                  UNLOCK();
                }
              }
              *plVar12 = (longlong)plVar11;
              plVar11 = (longlong *)plVar12[1];
              plVar12[1] = (longlong)plVar13;
              if (plVar11 != (longlong *)0x0) {
                LOCK();
                plVar12 = plVar11 + 1;
                lVar17 = *plVar12;
                *(int *)plVar12 = (int)*plVar12 + -1;
                UNLOCK();
                if ((int)lVar17 == 1) {
                  (**(code **)*plVar11)(plVar11);
                  LOCK();
                  piVar1 = (int *)((longlong)plVar11 + 0xc);
                  iVar9 = *piVar1;
                  *piVar1 = *piVar1 + -1;
                  UNLOCK();
                  if (iVar9 == 1) {
                    (**(code **)(*plVar11 + 8))(plVar11);
                  }
                }
              }
              local_144 = local_144 + 1;
              lVar20 = lVar20 + 1;
              lVar22 = lVar22 + 1;
              FUN_18008a850(local_110 + (longlong)local_148 * 2,puVar18);
              local_148 = local_148 + 1;
              local_140 = local_140 + 1;
              lVar17 = local_140;
              iVar19 = local_144;
              if (plVar13 != (longlong *)0x0) {
                LOCK();
                plVar11 = plVar13 + 1;
                lVar6 = *plVar11;
                *(int *)plVar11 = (int)*plVar11 + -1;
                UNLOCK();
                if ((int)lVar6 == 1) {
                  (**(code **)*plVar13)(plVar13);
                  LOCK();
                  piVar1 = (int *)((longlong)plVar13 + 0xc);
                  iVar9 = *piVar1;
                  *piVar1 = *piVar1 + -1;
                  UNLOCK();
                  if (iVar9 == 1) {
                    (**(code **)(*plVar13 + 8))(plVar13);
                  }
                }
              }
            }
          }
        }
      }
      else {
        FUN_18008a850(local_130 + (longlong)iVar19 * 2,puVar18);
        local_144 = iVar19 + 1;
        lVar20 = lVar20 + 1;
        lVar22 = lVar22 + 1;
        lVar17 = local_140;
        iVar19 = local_144;
      }
LAB_18008f732:
    } while (lVar22 < (longlong)local_b0);
  }
  puVar18 = local_110;
  if (local_110 != puStack_108) {
    do {
      plVar11 = (longlong *)puVar18[1];
      if (plVar11 != (longlong *)0x0) {
        LOCK();
        plVar13 = plVar11 + 1;
        lVar17 = *plVar13;
        *(int *)plVar13 = (int)*plVar13 + -1;
        UNLOCK();
        if ((int)lVar17 == 1) {
          (**(code **)*plVar11)(plVar11);
          LOCK();
          piVar1 = (int *)((longlong)plVar11 + 0xc);
          iVar9 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar9 == 1) {
            (**(code **)(*plVar11 + 8))(plVar11);
          }
        }
      }
      puVar18 = puVar18 + 2;
    } while (puVar18 != puStack_108);
    puStack_108 = local_110;
  }
  plVar11 = local_130;
  if (iVar19 < 1) {
    if (local_130 != plStack_128) {
      do {
        plVar13 = (longlong *)plVar11[1];
        if (plVar13 != (longlong *)0x0) {
          LOCK();
          plVar12 = plVar13 + 1;
          lVar17 = *plVar12;
          *(int *)plVar12 = (int)*plVar12 + -1;
          UNLOCK();
          if ((int)lVar17 == 1) {
            (**(code **)*plVar13)(plVar13);
            LOCK();
            piVar1 = (int *)((longlong)plVar13 + 0xc);
            iVar9 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar9 == 1) {
              (**(code **)(*plVar13 + 8))(plVar13);
            }
          }
        }
        plVar11 = plVar11 + 2;
      } while (plVar11 != plStack_128);
      plStack_128 = local_130;
    }
LAB_18008fb2e:
    *param_5 = 0;
LAB_18008fb3c:
    uVar21 = 0;
  }
  else {
    if ((iVar19 == 1) && (*(char *)*local_130 == '\x02')) {
      plVar13 = FUN_180094a50(*local_130,&local_a8);
      bVar5 = true;
      bVar4 = false;
      bVar3 = false;
      if (*plVar13 == 0) goto LAB_18008f8d2;
      plVar13 = FUN_180094a50(*plVar11,&local_98);
      bVar5 = true;
      bVar4 = true;
      bVar3 = false;
      if (*(char *)(*plVar13 + 0x20) != '\x01') goto LAB_18008f8d2;
      plVar13 = FUN_180094a50(*plVar11,&local_c0);
      bVar5 = true;
      bVar4 = true;
      bVar3 = true;
      lVar17 = *plVar13;
      puVar18 = (undefined8 *)(lVar17 + 0xa8);
      pcVar15 = s_DRAWNULL_180112168;
      if (0xf < DAT_180112180) {
        pcVar15 = (char *)s_DRAWNULL_180112168._0_8_;
      }
      if (0xf < *(ulonglong *)(lVar17 + 0xc0)) {
        puVar18 = (undefined8 *)*puVar18;
      }
      if ((*(size_t *)(lVar17 + 0xb8) == DAT_180112178) &&
         (iVar9 = memcmp(puVar18,pcVar15,*(size_t *)(lVar17 + 0xb8)), iVar9 == 0))
      goto LAB_18008f8d2;
      bVar7 = true;
    }
    else {
LAB_18008f8d2:
      bVar7 = false;
    }
    plVar13 = local_b8;
    if ((bVar3) && (local_b8 != (longlong *)0x0)) {
      LOCK();
      plVar12 = local_b8 + 1;
      lVar17 = *plVar12;
      *(int *)plVar12 = (int)*plVar12 + -1;
      UNLOCK();
      if ((int)lVar17 == 1) {
        (**(code **)*local_b8)(local_b8);
        LOCK();
        piVar1 = (int *)((longlong)plVar13 + 0xc);
        iVar9 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar9 == 1) {
          (**(code **)(*plVar13 + 8))(plVar13);
        }
      }
    }
    if ((bVar4) && (local_90 != (longlong *)0x0)) {
      LOCK();
      plVar13 = local_90 + 1;
      lVar17 = *plVar13;
      *(int *)plVar13 = (int)*plVar13 + -1;
      UNLOCK();
      if ((int)lVar17 == 1) {
        (**(code **)*local_90)(local_90);
        LOCK();
        piVar1 = (int *)((longlong)local_90 + 0xc);
        iVar9 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar9 == 1) {
          (**(code **)(*local_90 + 8))(local_90);
        }
      }
    }
    if ((bVar5) && (local_a0 != (longlong *)0x0)) {
      LOCK();
      plVar13 = local_a0 + 1;
      lVar17 = *plVar13;
      *(int *)plVar13 = (int)*plVar13 + -1;
      UNLOCK();
      if ((int)lVar17 == 1) {
        (**(code **)*local_a0)(local_a0);
        LOCK();
        piVar1 = (int *)((longlong)local_a0 + 0xc);
        iVar9 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar9 == 1) {
          (**(code **)(*local_a0 + 8))(local_a0);
        }
      }
    }
    pcVar15 = (char *)plVar11[(longlong)iVar19 * 2 + -2];
    if (!bVar7) {
      if (*pcVar15 == '\x02') {
        plVar11 = FUN_180094a50((longlong)pcVar15,&local_c0);
        uVar10 = FUN_1800946e0(param_1,plVar11,param_3,param_4,param_6,(double *)param_5);
        uVar21 = (ulonglong)uVar10;
        if (uVar10 != 0) goto LAB_18008fb3e;
      }
      else {
        *param_5 = *(ulonglong *)(pcVar15 + 8);
      }
      plVar11 = local_130;
      if (local_130 != plStack_128) {
        do {
          plVar13 = (longlong *)plVar11[1];
          if (plVar13 != (longlong *)0x0) {
            LOCK();
            plVar12 = plVar13 + 1;
            lVar17 = *plVar12;
            *(int *)plVar12 = (int)*plVar12 + -1;
            UNLOCK();
            if ((int)lVar17 == 1) {
              (**(code **)*plVar13)(plVar13);
              LOCK();
              piVar1 = (int *)((longlong)plVar13 + 0xc);
              iVar9 = *piVar1;
              *piVar1 = *piVar1 + -1;
              UNLOCK();
              if (iVar9 == 1) {
                (**(code **)(*plVar13 + 8))(plVar13);
              }
            }
          }
          plVar11 = plVar11 + 2;
        } while (plVar11 != plStack_128);
        plStack_128 = local_130;
      }
      goto LAB_18008fb3c;
    }
    plVar11 = FUN_180094a50((longlong)pcVar15,&local_c0);
    FUN_18003f990(param_6,&DAT_180114608,*(uint *)(*plVar11 + 0x11c));
    if (local_b8 != (longlong *)0x0) {
      LOCK();
      plVar11 = local_b8 + 1;
      lVar17 = *plVar11;
      *(int *)plVar11 = (int)*plVar11 + -1;
      UNLOCK();
      if ((int)lVar17 == 1) {
        (**(code **)*local_b8)(local_b8);
        LOCK();
        piVar1 = (int *)((longlong)local_b8 + 0xc);
        iVar9 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar9 == 1) {
          (**(code **)(*local_b8 + 8))(local_b8);
        }
      }
    }
    uVar21 = 0x7d1;
  }
LAB_18008fb3e:
  plVar11 = plStack_e8;
  if (plStack_e8 != (longlong *)0x0) {
    LOCK();
    plVar13 = plStack_e8 + 1;
    lVar17 = *plVar13;
    *(int *)plVar13 = (int)*plVar13 + -1;
    UNLOCK();
    if ((int)lVar17 == 1) {
      (**(code **)*plStack_e8)(plStack_e8);
      LOCK();
      piVar1 = (int *)((longlong)plVar11 + 0xc);
      iVar9 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar9 == 1) {
        (**(code **)(*plStack_e8 + 8))();
      }
    }
  }
  if (local_130 != (longlong *)0x0) {
    plVar11 = local_130;
    if (local_130 != plStack_128) {
      do {
        plVar13 = (longlong *)plVar11[1];
        if (plVar13 != (longlong *)0x0) {
          LOCK();
          plVar12 = plVar13 + 1;
          lVar17 = *plVar12;
          *(int *)plVar12 = (int)*plVar12 + -1;
          UNLOCK();
          if ((int)lVar17 == 1) {
            (**(code **)*plVar13)(plVar13);
            LOCK();
            piVar1 = (int *)((longlong)plVar13 + 0xc);
            iVar9 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar9 == 1) {
              (**(code **)(*plVar13 + 8))(plVar13);
            }
          }
        }
        plVar11 = plVar11 + 2;
      } while (plVar11 != plStack_128);
    }
    plVar11 = local_130;
    if ((0xfff < ((longlong)local_120 - (longlong)local_130 & 0xfffffffffffffff0U)) &&
       (plVar11 = (longlong *)local_130[-1],
       0x1f < (ulonglong)((longlong)local_130 + (-8 - (longlong)plVar11)))) {
LAB_18008fc05:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar11);
  }
  plVar11 = local_c8;
  if (local_c8 != (longlong *)0x0) {
    LOCK();
    plVar13 = local_c8 + 1;
    lVar17 = *plVar13;
    *(int *)plVar13 = (int)*plVar13 + -1;
    UNLOCK();
    if ((int)lVar17 == 1) {
      (**(code **)*local_c8)(local_c8);
      LOCK();
      piVar1 = (int *)((longlong)plVar11 + 0xc);
      iVar9 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar9 == 1) {
        (**(code **)(*local_c8 + 8))();
      }
    }
  }
  if (local_110 != (undefined8 *)0x0) {
    puVar18 = local_110;
    if (local_110 != puStack_108) {
      do {
        plVar11 = (longlong *)puVar18[1];
        if (plVar11 != (longlong *)0x0) {
          LOCK();
          plVar13 = plVar11 + 1;
          lVar17 = *plVar13;
          *(int *)plVar13 = (int)*plVar13 + -1;
          UNLOCK();
          if ((int)lVar17 == 1) {
            (**(code **)*plVar11)(plVar11);
            LOCK();
            piVar1 = (int *)((longlong)plVar11 + 0xc);
            iVar9 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar9 == 1) {
              (**(code **)(*plVar11 + 8))(plVar11);
            }
          }
        }
        puVar18 = puVar18 + 2;
      } while (puVar18 != puStack_108);
    }
    puVar18 = local_110;
    if ((0xfff < ((longlong)local_100 - (longlong)local_110 & 0xfffffffffffffff0U)) &&
       (puVar18 = (undefined8 *)local_110[-1],
       0x1f < (ulonglong)((longlong)local_110 + (-8 - (longlong)puVar18)))) {
LAB_18008fcd5:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(puVar18);
  }
  return uVar21;
}

