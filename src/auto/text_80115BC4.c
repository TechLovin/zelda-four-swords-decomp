// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

// Same actor as in text_80115A7C.c
typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
} UnkActor;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053C6D0; /* 0.0f */
extern const f32 lbl_8053C6D8; /* 1.0f */
extern const f32 lbl_8053C6DC; /* 90.0f */
extern const f32 lbl_8053C6E4; /* 100.0f */
extern const f32 lbl_8053C6E8; /* -1.0f / 70.0f */
extern const f32 lbl_8053C6EC; /* 0.2f */
extern const f32 lbl_8053C6F0; /* 0.5f */
extern const f32 lbl_8053C6F4; /* 32.0f */
extern const f32 lbl_8053C6F8; /* 3.0f */

void fn_80115D8C(UnkActor* self, const Vec3f* pos, Vec3f* offset);

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 fastSqrt(f32 x) {
    if (x > lbl_8053C6D0) {
        f32 guess = __frsqrte(x);
        x = guess * x;
    }
    return x;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053C6D0) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053C6F0 * guess * (lbl_8053C6F8 - x * (guess * guess));
}

static inline f32 minf(f32 a, f32 b) {
    return __fsel(a - b, b, a);
}

static inline f32 clamp01(f32 x) {
    if (x > lbl_8053C6D8) {
        x = lbl_8053C6D8;
    } else if (x < lbl_8053C6D0) {
        x = lbl_8053C6D0;
    }
    return x;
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

    if (!(lengthSq <= lbl_8053C6F4 * lbl_80539D44[0])) {
        Vec3f_Scale(v, invSqrt(lengthSq));
    }
}

void fn_80115BC4(UnkActor* self, const Vec3f* pos, Vec3f* offset) {
    Vec3f pull;
    Vec3f push;

    Vec3f_Set(&pull, lbl_8053C6D0, lbl_8053C6D0, lbl_8053C6D0);
    if (pos->z <= lbl_8053C6E4) {
        f32 distance = fastSqrt(square(pos->x - self->mPos.x) + square(pos->y - self->mPos.y));

        if (distance <= lbl_8053C6DC) {
            /* stronger the closer it is */
            f32 t = distance - lbl_8053C6DC;
            f32 strength;

            t *= lbl_8053C6E8;
            strength = clamp01(t) * lbl_8053C6F0 + lbl_8053C6EC;

            Vec3f_Sub(&pull, &self->mPos, pos);
            pull.z = lbl_8053C6D0;
            Vec3f_Normalize(&pull);
            Vec3f_Scale(&pull, minf(distance, strength));
        }
    }

    fn_80115D8C(self, pos, &push);
    Vec3f_Set(offset, pull.x, pull.y, pull.z);
    Vec3f_Add(offset, &push);
}
