// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_80248E94(void *arg0, u8 arg1) {
    u8 fn_8022AF5C();
    u8 fn_8022E438(s32, s32);
    u8 fn_8023EA28(s32);
    u8 fn_8023EFEC(s32);
    u8 fn_80251BFC(void *, M2C_UNK);
    s32 var_r30;
    s32 var_r30_2;

    if ((arg1 != 1) && ((u8) M2C_FIELD(arg0, u8 *, 0x121E) != 1) && ((s32) M2C_FIELD(arg0, s32 *, 0xBAC) <= 0) && ((arg1 != 0) || (fn_8022AF5C() == 0))) {
        if (arg1 == 1) {
            var_r30 = 0;
loop_7:
            if ((fn_8022E438(M2C_FIELD(arg0, s32 *, 4), var_r30) == 0) || (fn_8023EFEC(var_r30) == 0)) {
                var_r30 += 1;
                if (var_r30 >= 4) {
                    goto block_10;
                }
                goto loop_7;
            }
        } else {
block_10:
            var_r30_2 = 0;
loop_11:
            if ((fn_8022E438(M2C_FIELD(arg0, s32 *, 4), var_r30_2) == 0) || (fn_8023EA28(var_r30_2) == 0)) {
                var_r30_2 += 1;
                if (var_r30_2 >= 4) {
                    M2C_FIELD(arg0, u8 *, 0x1214) = arg1;
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x1214) == 0) {
                        M2C_FIELD(arg0, s8 *, 0x1215) = 0;
                    } else if (fn_80251BFC(arg0, 3) != 0) {
                        M2C_FIELD(arg0, s32 *, 0x1244) = 3;
                        M2C_FIELD(arg0, s8 *, 0x124C) = 1;
                        if (((s32) M2C_FIELD(arg0, s32 *, 0xD60) < 0) && ((u8) M2C_FIELD(arg0, u8 *, 0xCFE) == 1) && ((s32) M2C_FIELD(arg0, s32 *, 0x1244) != 0)) {
                            M2C_FIELD(arg0, u8 *, 0xCFE) = 0U;
                        }
                    }
                    M2C_FIELD(arg0, s8 *, 0x1217) = 0;
                } else {
                    goto loop_11;
                }
            }
        }
    }
}
