// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x014[0x32C - 0x14];
    /* 0x32C */ Vec3f unk_0x32C;
    /* 0x338 */ u8 unk_0x338[0x450 - 0x338];
    /* 0x450 */ u16 unk_0x450;
    /* 0x452 */ u8 unk_0x452[0xCA2 - 0x452];
    /* 0xCA2 */ s8 unk_0xCA2;
    /* 0xCA3 */ s8 unk_0xCA3;
    /* 0xCA4 */ s8 unk_0xCA4;
    /* 0xCA5 */ u8 unk_0xCA5[0xCFE - 0xCA5];
    /* 0xCFE */ u8 unk_0xCFE;
} UnkPlayer;

extern const f32 lbl_80540074;

f32 fn_80047090(const Vec3f* v); // PSVECMag
void fn_8024B2E0(UnkPlayer* player);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}
