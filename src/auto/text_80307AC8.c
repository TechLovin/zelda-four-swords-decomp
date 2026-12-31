// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
s32 fn_80307830(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7);
void fn_80307AC8(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    if (arg5 == 2) {
        arg5 = 0;
        arg3 += 0x200;
    }
    if (arg3 < 0x45) {
        fn_80307830(arg0, arg1, pos, arg3, arg4 != 0, 0, arg5 != 0, 4);
    } else {
        fn_803075AC(arg0, arg1, pos, arg3 + 0x400, arg4 != 0, 2, arg6, 0, arg5 != 0, 0);
    }
}
