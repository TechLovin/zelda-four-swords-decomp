// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_8028447C {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2C - 0x14];
    /* 0x002C */ Vec3f unk_0x2C;
    /* 0x0038 */ u8 unk_0x38[0x318 - 0x38];
    /* 0x0318 */ Vec3f unk_0x318;
    /* 0x0324 */ u8 unk_0x324[0x3B4 - 0x324];
    /* 0x03B4 */ s32 unk_0x3B4;
    /* 0x03B8 */ u8 unk_0x3B8[0x3BC - 0x3B8];
    /* 0x03BC */ s32 unk_0x3BC;
    /* 0x03C0 */ u8 unk_0x3C0[0x3FE - 0x3C0];
    /* 0x03FE */ u8 unk_0x3FE;
    /* 0x03FF */ u8 unk_0x3FF[0x43E - 0x3FF];
    /* 0x043E */ u8 unk_0x43E;
    /* 0x043F */ u8 unk_0x43F[0x1220 - 0x43F];
    /* 0x1220 */ s32 unk_0x1220;
} UnkActor_8028447C;

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

void fn_80248604(UnkActor_8028447C* self);
void fn_8024D134(UnkActor_8028447C* self);
