// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_8020FE50 {
    u8 pad_0x0[0x54];
    Vec3f unk_0x54;
    u8 pad_0x60[0x248 - 0x60];
    s32 unk_0x248;
    u8 pad_0x24C[0x2A8 - 0x24C];
    f32 unk_0x2A8;
} UnkActor_8020FE50;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053FAA0;

void fn_80210630(UnkActor_8020FE50* self, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

static inline f32 Vec3f_LengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline BOOL Vec3f_IsZero(const Vec3f* v) {
    return Vec3f_LengthSq(v) <= lbl_8053FAA0 * lbl_80539D44[0];
}
