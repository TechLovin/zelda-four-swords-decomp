// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_801CC538 {
    /* 0x000 */ u8 pad_0x000[0x3C];
    /* 0x03C */ Vec3f mPos;
    /* 0x048 */ u8 pad_0x048[0x11C - 0x48];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 pad_0x11D[0x1A0 - 0x11D];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 pad_0x1A4[0x254 - 0x1A4];
    /* 0x254 */ s32 unk_0x254;
} UnkActor_801CC538;

extern const f32 lbl_8053EF7C; /* 0.0f */
extern const f32 lbl_8053EF90;

s32 fn_8023B22C(s32 index);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    dst->z = src->z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline void Vec3f_sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&a->x - *(const __vec2x32float__*)&b->x;
    dst->z = a->z - b->z;
}

