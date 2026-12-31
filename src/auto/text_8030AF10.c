// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

s32 fn_8030AF10(void *arg0, s32 arg1, void *arg2, u8 arg3) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r6;
    s32 temp_r6_2;

    if ((arg1 < 8) || (arg1 != (s32) M2C_FIELD(arg0, s32 *, 0x28C))) {
        return 0;
    }
    if (arg3 != 0) {
        temp_r4 = M2C_FIELD(arg0, s32 *, 0x290);
        if ((s32) M2C_FIELD(arg2, f32 *, 8) < temp_r4) {
            return 0;
        }
        if ((s32) M2C_FIELD(arg2, f32 *, 0) > (s32) (temp_r4 + 0xF0)) {
            return 0;
        }
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x294);
        if ((s32) M2C_FIELD(arg2, f32 *, 0xC) < temp_r3) {
            return 0;
        }
        if ((s32) M2C_FIELD(arg2, f32 *, 4) > (s32) (temp_r3 + 0xA0)) {
            return 0;
        }
        goto block_24;
    }
    temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x290);
    temp_r6 = (s32) M2C_FIELD(arg2, f32 *, 0);
    if ((temp_r6 < temp_r4_2) || (temp_r0 = temp_r4_2 + 0xF0, ((temp_r6 > temp_r0) != 0))) {
        return 0;
    }
    temp_r6_2 = (s32) M2C_FIELD(arg2, f32 *, 8);
    if ((temp_r6_2 < temp_r4_2) || (temp_r6_2 > temp_r0)) {
        return 0;
    }
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x294);
    temp_r4_3 = (s32) M2C_FIELD(arg2, f32 *, 4);
    if ((temp_r4_3 < temp_r3_2) || (temp_r0_2 = temp_r3_2 + 0xA0, ((temp_r4_3 > temp_r0_2) != 0))) {
        return 0;
    }
    temp_r4_4 = (s32) M2C_FIELD(arg2, f32 *, 0xC);
    if ((temp_r4_4 < temp_r3_2) || (temp_r4_4 > temp_r0_2)) {
        return 0;
    }
block_24:
    return 1;
}
