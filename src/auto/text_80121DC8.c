// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
} UnkActor;

extern const f32 lbl_8053C9B4;

Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 sqrtf(f32 x) {
    if (x > lbl_8053C9B4) {
        x = (f32)__frsqrte(x) * x;
    }
    return x;
}

f32 fn_80121DC8(UnkActor* self, s32 player) {
    Vec3f pos;
    f32 dx;
    f32 dy;

    Vec3f_copy(&pos, fn_8023E724(player));
    dx = pos.x - self->mPos.x;
    dy = pos.y - self->mPos.y;
    return sqrtf(square(dx) + square(dy));
}
