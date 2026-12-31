// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053C550; // 1.0f
extern const f32 lbl_8053C55C;
extern const f32 lbl_8053C58C;
extern const f32 lbl_8053C5B4;
extern const f32 lbl_8053C5D4;

f64 fn_8006FCD4(f64 x); // cos
f64 fn_8007023C(f64 x); // sin

static inline f32 cosf(f32 x) {
    return (f32)fn_8006FCD4(x);
}

static inline f32 sinf(f32 x) {
    return (f32)fn_8007023C(x);
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053C55C) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053C58C * guess * (lbl_8053C5D4 - x * (guess * guess));
}

static inline f32 Vec3f_LengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Vec3f_SetScaled(Vec3f* dst, const Vec3f* src, f32 scale) {
    dst->x = src->x * scale;
    dst->y = src->y * scale;
    dst->z = src->z * scale;
}

static inline void Vec3f_Normalize(Vec3f* dst, const Vec3f* src) {
    f32 lengthSq = Vec3f_LengthSq(src);

    if (lengthSq <= lbl_8053C5B4 * lbl_80539D44[0]) {
        dst->x = dst->y = dst->z = lbl_8053C55C;
    } else {
        Vec3f_SetScaled(dst, src, invSqrt(lengthSq));
    }
}
