// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8046A238 {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10; // subtracted from mPos.z by fn_8020F80C
} UnkStruct_8046A238; // size 0x14

typedef struct UnkActor_8020F798 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x280 - 0x18];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 unk_0x284[0x350 - 0x284];
    /* 0x350 */ s32 unk_0x350; // index into lbl_8046A238
} UnkActor_8020F798;

extern const UnkStruct_8046A238 lbl_8046A238[4];

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

void fn_8020F80C(UnkActor_8020F798* self, s32 arg1);
