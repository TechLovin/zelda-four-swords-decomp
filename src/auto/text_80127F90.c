// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_80127F90 {
    /* 0x000 */ u8 pad_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x188];
    /* 0x1A0 */ u32 mType;
} UnkActor_80127F90;

typedef struct UnkActorList_80127F90 {
    /* 0x00 */ s32 mCount;
    /* 0x04 */ s32 mIds[2]; // actor ids, real length unknown
} UnkActorList_80127F90;

extern const f32 lbl_8053CAD8; /* 0.0f */
extern const f32 lbl_8053CADC;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline Vec3f* Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
    return self;
}
