// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_80364340 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ s32 mTimer; /* until the next rupee */
} UnkActor_80364340;

extern const f32 lbl_80542B0C;
extern const f32 lbl_80542B20;
extern const f32 lbl_80542B24;
extern const f32 lbl_80542B28;
extern const f32 lbl_80542B2C;
extern const f32 lbl_80542B30;
extern const f32 lbl_80542B34;
extern const f32 lbl_80542B38;
extern const f32 lbl_80542B3C;
extern const f32 lbl_80542B40;
extern const f32 lbl_80542B44;
extern const f32 lbl_80542B48;
extern const f32 lbl_80542B4C;
extern const f32 lbl_80542BB4;
extern const f32 lbl_80542BB8;

f32 fn_80047204(const Vec3f* a, const Vec3f* b); /* distance */
s32 fn_801CD664(s32 max);                        /* random integer in [0, max) */
void* fn_801F856C(void);                         /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(const __vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_sum(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    Vec3f sum;

    Vec3f_copy(&sum, a);
    Vec3f_add(&sum, b);
    Vec3f_copy(dst, &sum);
}

/* whether nothing may be dropped at pos: off the field, or too close to one of two points */
static inline u8 isOutside(const Vec3f* pos) {
    Vec3f center;

    if (pos->x < lbl_80542B20 || pos->x > lbl_80542B24) {
        return TRUE;
    }
    if (pos->y < lbl_80542B28 || pos->y > lbl_80542B2C) {
        return TRUE;
    }
    if (pos->x + pos->y < lbl_80542B30) {
        return TRUE;
    }
    if (pos->x > lbl_80542B34 && pos->y < lbl_80542B38) {
        return TRUE;
    }
    Vec3f_set(&center, lbl_80542B3C, lbl_80542B38, lbl_80542B0C);
    if (fn_80047204(pos, &center) < lbl_80542B40) {
        return TRUE;
    }
    Vec3f_set(&center, lbl_80542B44, lbl_80542B48, lbl_80542B0C);
    if (fn_80047204(pos, &center) < lbl_80542B40) {
        return TRUE;
    }
    return FALSE;
}
