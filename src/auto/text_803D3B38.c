// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_803D3B38(void *arg0) {
    u32 fn_80309C4C(s32, M2C_UNK, M2C_UNK);
    M2C_UNK fn_80458880(s32, M2C_UNK, M2C_UNK);
    extern s32 lbl_8053AD30;
    extern s32 lbl_8053AF80;
    u8 temp_r3;
    u8 temp_r3_2;

    if (fn_80309C4C(lbl_8053AD30, 1, -1) != 0U) {
        temp_r3 = M2C_FIELD(arg0, u8 *, 0x2170);
        if (temp_r3 != 0) {
            M2C_FIELD(arg0, u8 *, 0x2170) = (u8) (temp_r3 - 1);
            M2C_FIELD(arg0, u8 *, 0x2171) = (u8) M2C_FIELD(arg0, u8 *, 0x2170);
            M2C_FIELD(arg0, s16 *, 0x82) = 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 2, -1) != 0U) {
        temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x2170);
        if (temp_r3_2 < 1U) {
            M2C_FIELD(arg0, u8 *, 0x2170) = (u8) (temp_r3_2 + 1);
            M2C_FIELD(arg0, u8 *, 0x2171) = (u8) M2C_FIELD(arg0, u8 *, 0x2170);
            M2C_FIELD(arg0, s16 *, 0x82) = 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 0x100, -1) != 0U) {
        M2C_FIELD(arg0, u8 *, 0x2171) = (u8) M2C_FIELD(arg0, u8 *, 0x2170);
        if ((u8) M2C_FIELD(arg0, u8 *, 0x2170) == 0) {
            M2C_FIELD(arg0, u8 *, 0x2170) = 1U;
            M2C_FIELD(arg0, s32 *, 0x54) = 0x72;
            M2C_FIELD(arg0, s8 *, 0x2177) = 0;
            M2C_FIELD(arg0, s8 *, 0x216D) = 8;
            fn_80458880(lbl_8053AF80, 0xB, -1);
        } else {
            M2C_FIELD(arg0, s32 *, 0x54) = 0x71;
            M2C_FIELD(arg0, s8 *, 0x2177) = 0;
            M2C_FIELD(arg0, s8 *, 0x216D) = 6;
            fn_80458880(lbl_8053AF80, 0xC, -1);
        }
        M2C_FIELD(arg0, s16 *, 0x82) = 1;
    }
}
