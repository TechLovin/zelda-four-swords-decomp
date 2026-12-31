// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_80242BC0(void *arg0) {
    M2C_UNK fn_8028FBA0(void *);
    M2C_UNK fn_803037D4(s32, M2C_UNK);
    u8 fn_8030381C(s32);
    s32 temp_r3;

    if ((u8) M2C_FIELD(arg0, u8 *, 0x454) == 0) {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0xBD8);
        if (temp_r3 > 0) {
            M2C_FIELD(arg0, s32 *, 0xBD8) = (s32) (temp_r3 - 1);
            if (((s32) M2C_FIELD(arg0, s32 *, 0xBD8) > 0) && ((M2C_FIELD(arg0, s32 *, 0xBD8) % 60) == 0) && (fn_8030381C(M2C_FIELD(arg0, s32 *, 4)) != 0)) {
                fn_803037D4(M2C_FIELD(arg0, s32 *, 4), 2);
            }
        }
        if (((s32) M2C_FIELD(arg0, s32 *, 0xD60) < 0) && ((u8) M2C_FIELD(arg0, u8 *, 0xBDC) != 0) && ((s32) M2C_FIELD(arg0, s32 *, 0xBD8) <= 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x3B4) >= 8)) {
            fn_8028FBA0(arg0);
        }
        if (((s32) M2C_FIELD(arg0, s32 *, 0x3B4) < 8) && ((s32) M2C_FIELD(arg0, s32 *, 0xBD8) > 0)) {
            M2C_FIELD(arg0, s32 *, 0xBD8) = 0;
        }
    }
}
