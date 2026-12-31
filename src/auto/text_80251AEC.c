// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

s32 fn_80251AEC(void *arg0, s32 arg1) {
    u8 fn_80251BFC();
    extern void *lbl_8053AAF8;
    if (fn_80251BFC() == 0) {
        return 0;
    }
    if (!(M2C_FIELD(lbl_8053AAF8, u8 *, 0x82) & (u8) (1 << M2C_FIELD(arg0, s32 *, 4))) && ((s32) M2C_FIELD(arg0, s32 *, 0xD60) < 0) && (arg1 == 0)) {
        M2C_FIELD(arg0, s32 *, 0x1244) = 1;
        goto block_12;
    }
    if (((u8) M2C_FIELD(arg0, u8 *, 0x434) != 0) && (arg1 == 0)) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x1240) == 2) {
            return 0;
        }
        M2C_FIELD(arg0, s32 *, 0x1244) = 2;
        goto block_12;
    }
    M2C_FIELD(arg0, s32 *, 0x1244) = arg1;
block_12:
    M2C_FIELD(arg0, s8 *, 0x124C) = 1;
    if ((arg1 != 0) && (arg1 != 2) && (arg1 != 3)) {
        M2C_FIELD(arg0, s8 *, 0x124D) = 1;
    }
    if (((s32) M2C_FIELD(arg0, s32 *, 0xD60) < 0) && ((u8) M2C_FIELD(arg0, u8 *, 0xCFE) == 1) && ((s32) M2C_FIELD(arg0, s32 *, 0x1244) != 0)) {
        M2C_FIELD(arg0, u8 *, 0xCFE) = 0U;
    }
    return 1;
}
