// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor {
    u8 unk_0x000[0x23C];
    s32 unk_0x23C;
    s32 mDirection; // 0x240, 0: up, 1: down, 2: left, 3: right
} UnkActor;

u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
