// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

// Same object as in text_801EB950.c
typedef struct UnkStruct_801EB950 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ f32 mMaxHeight;
    /* 0x18 */ f32 mInnerRadius;
    /* 0x1C */ f32 mOuterRadius;
    /* 0x20 */ f32 mInnerPull;
    /* 0x24 */ f32 mOuterPull;
} UnkStruct_801EB950;

extern f32 lbl_80539D44[];      // __float_epsilon
extern const f32 lbl_8053F678; /* 0.0f */
extern const f32 lbl_8053F67C; /* 1.0f */
extern const f32 lbl_8053F680; /* 32.0f */
extern const f32 lbl_8053F684; /* 0.5f */
extern const f32 lbl_8053F688; /* 3.0f */

void fn_801EB1F4(UnkStruct_801EB950* self, const Vec3f* pos, Vec3f* offset);

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 fastSqrt(f32 x) {
    if (x > lbl_8053F678) {
        f32 guess = __frsqrte(x);
        x = guess * x;
    }
    return x;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F678) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053F684 * guess * (lbl_8053F688 - x * (guess * guess));
}

static inline f32 minf(f32 a, f32 b) {
    return __fsel(a - b, b, a);
}

static inline f32 clamp01(f32 x) {
    if (x > lbl_8053F67C) {
        x = lbl_8053F67C;
    } else if (x < lbl_8053F678) {
        x = lbl_8053F678;
    }
    return x;
}

/* where x lies between from (0) and to (1) */
static inline f32 getRatio(f32 x, f32 from, f32 to) {
    if (from == to) {
        return 0.0f;
    }
    return (x - from) * (1.0f / (to - from));
}

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Vec3f_Sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&a->x - *(const __vec2x32float__*)&b->x;
    f32 z = a->z - b->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_Add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_Scale(Vec3f* v, f32 scale) {
    *(__vec2x32float__*)&v->x = *(__vec2x32float__*)&v->x * scale;
    v->z *= scale;
}

static inline f32 Vec3f_LengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Vec3f_Normalize(Vec3f* v) {
    f32 lengthSq = Vec3f_LengthSq(v);

    if (!(lengthSq <= lbl_8053F680 * lbl_80539D44[0])) {
        Vec3f_Scale(v, invSqrt(lengthSq));
    }
}

void fn_801EB00C(UnkStruct_801EB950* self, const Vec3f* pos, Vec3f* offset) {
    Vec3f pull;
    Vec3f push;

    Vec3f_Set(&pull, lbl_8053F678, lbl_8053F678, lbl_8053F678);
    if (pos->z <= self->mMaxHeight) {
        f32 distance = fastSqrt(square(pos->x - self->mPos.x) + square(pos->y - self->mPos.y));

        if (distance <= self->mInnerRadius) {
            f32 ratio = clamp01(getRatio(distance, self->mInnerRadius, self->mOuterRadius));
            f32 strength = ratio * (self->mOuterPull - self->mInnerPull) + self->mInnerPull;

            Vec3f_Sub(&pull, &self->mPos, pos);
            pull.z = lbl_8053F678;
            Vec3f_Normalize(&pull);
            Vec3f_Scale(&pull, minf(distance, strength));
        }
    }

    fn_801EB1F4(self, pos, &push);
    Vec3f_Set(offset, pull.x, pull.y, pull.z);
    Vec3f_Add(offset, &push);
}
