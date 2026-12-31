// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_80292198(void *arg0) {
    u8 fn_80240670(void *);
    M2C_UNK fn_80241454(void *, M2C_UNK);
    u8 fn_80251AEC(void *, M2C_UNK);
    u8 fn_80303750(s32);
    M2C_UNK fn_803037D4(s32, M2C_UNK);
    u8 temp_r3;
    u8 temp_r3_2;

    M2C_FIELD(arg0, u8 *, 0x3F8) = (u8) (M2C_FIELD(arg0, u8 *, 0x3F8) + 1);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x3F8) >= 0x18U) {
        M2C_FIELD(arg0, u8 *, 0x3F8) = 0U;
    }
    M2C_FIELD(arg0, u8 *, 0x3F9) = (u8) (M2C_FIELD(arg0, u8 *, 0x3F8) / 6);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x3FC) == 2) {
        fn_80241454(arg0, 1);
    }
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x3FC);
    if (temp_r3 < 0x3CU) {
        M2C_FIELD(arg0, u8 *, 0x3FC) = (u8) (temp_r3 + 1);
    }
    if ((((s32) M2C_FIELD(arg0, s32 *, 0xCE4) == (s32) M2C_FIELD(arg0, s32 *, 0xCE0)) || (fn_80240670(arg0) != 0) || (fn_80303750(M2C_FIELD(arg0, s32 *, 4)) == 0)) && ((u8) M2C_FIELD(arg0, u8 *, 0x3FC) >= 0x3CU)) {
        if ((u8) M2C_FIELD(arg0, u8 *, 0x3FB) == 0) {
            temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x400);
            if (temp_r3_2 != 0) {
                M2C_FIELD(arg0, u8 *, 0x400) = (u8) (temp_r3_2 - 1);
                return;
            }
            M2C_FIELD(arg0, s8 *, 0x124D) = 0;
            if ((fn_80251AEC(arg0, 0x4A) != 0) && ((s32) M2C_FIELD(arg0, s32 *, 0xCE4) >= 8)) {
                fn_803037D4(M2C_FIELD(arg0, s32 *, 4), 0xD);
            }
        } else {
            M2C_FIELD(arg0, u8 *, 0x3FB) = 0U;
            M2C_FIELD(arg0, u8 *, 0x400) = 8U;
        }
    }
}
