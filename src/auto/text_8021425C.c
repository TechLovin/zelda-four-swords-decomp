// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_800FE3EC {
    /* 0x00 */ u8 unk_0x00[0xC8];
} UnkStruct_800FE3EC; // size 0xC8

static inline Vec3f* Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
    return dst;
}

s32 fn_800FE3EC(UnkStruct_800FE3EC* self, s32 arg1, const Vec3f* pos, s32 arg3);

s32 fn_8021425C(UnkStruct_800FE3EC* entries, u8 index, s32 arg2, const Vec3f* pos, s32 arg4) {
    Vec3f copy;

    return fn_800FE3EC(&entries[index], arg2, Vec3f_copy(&copy, pos), arg4);
}
