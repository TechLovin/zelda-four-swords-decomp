// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

s32 fn_80251BFC(void *arg0, s32 arg1) {
    u8 fn_80236890();
    extern void *lbl_8053AAF8;
    s32 temp_r5;
    s32 temp_r5_2;
    u8 temp_r6;

    if ((u8) M2C_FIELD(arg0, u8 *, 0x124D) == 1) {
        return 0;
    }
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x124C);
    if (temp_r6 == 1) {
        temp_r5 = M2C_FIELD(arg0, s32 *, 0x1244);
        if ((temp_r5 != 0) && ((u32) (temp_r5 - 2) > 1U)) {
            return 0;
        }
    }
    if ((temp_r6 == 1) && ((s32) M2C_FIELD(arg0, s32 *, 0x1244) == 2) && ((arg1 == 0) || (arg1 == 3))) {
        return 0;
    }
    temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x1244);
    if ((temp_r5_2 == 1) && (arg1 != 0)) {
        return 0;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0xCEE) == 1) {
        return 0;
    }
    if (((s32) M2C_FIELD(arg0, s32 *, 0xD60) >= 0) && ((u8) M2C_FIELD(arg0, u8 *, 0xCE8) == 0) && ((u8) M2C_FIELD(arg0, u8 *, 0x1214) != 0) && (arg1 != 3)) {
        return 0;
    }
    if (((u8) M2C_FIELD(arg0, u8 *, 0x1215) != 0) && (arg1 != 3)) {
        return 0;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1240) == arg1) {
        return 0;
    }
    if (temp_r5_2 == arg1) {
        return 0;
    }
    if (((u8) M2C_FIELD(lbl_8053AAF8, u8 *, 0x7E) != 0) && (fn_80236890() != 0)) {
        return 0;
    }
    return 1;
}
