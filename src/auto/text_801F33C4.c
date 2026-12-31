// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_801F349C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x30 - 0x18];
    /* 0x030 */ Vec3f unk_0x030;
    /* 0x03C */ u8 unk_0x03C[0x174 - 0x3C];
    /* 0x174 */ s32 unk_0x174;
    /* 0x178 */ s32 unk_0x178;
    /* 0x17C */ u8 unk_0x17C;
    /* 0x17D */ u8 unk_0x17D;
    /* 0x17E */ u8 unk_0x17E[0x2];
    /* 0x180 */ s32 unk_0x180;
    /* 0x184 */ f32 unk_0x184;
} UnkStruct_801F349C;

f32 fn_80047090(const Vec3f* v); // PSVECMag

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
