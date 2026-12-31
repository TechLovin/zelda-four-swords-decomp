// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkPlayer UnkPlayer;

typedef struct UnkPlayerManager {
    s32 unk_0x0;
    UnkPlayer* unk_0x4[4];
    Vec3f unk_0x14[4];
    s32 unk_0x44[4];
    s32 unk_0x54[4];
    u8 unk_0x64[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;
void fn_80252F80(UnkPlayer* player, const Vec3f* pos, s32 arg2, s32 arg3, u8 arg4);

static inline void Vec3f_Copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

void fn_8023F1D4(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, u8 arg4) {
    fn_80252F80(lbl_8053AC90->unk_0x4[index], pos, arg2, arg3, arg4);
    Vec3f_Copy(&lbl_8053AC90->unk_0x14[index], pos);
    lbl_8053AC90->unk_0x44[index] = arg2;
    lbl_8053AC90->unk_0x54[index] = arg3;
    lbl_8053AC90->unk_0x64[index] = arg4;
}
