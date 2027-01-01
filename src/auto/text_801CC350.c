// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053EF78; /* 32.0f */
extern const f32 lbl_8053EF7C; /* 0.0f */
extern const f32 lbl_8053EF8C; /* 0.5f */
extern const f32 lbl_8053EF90; /* 3.0f */
extern const f32 lbl_8053EF94; /* 0.05f */

f32 fn_80047090(const Vec3f* vec); /* PSVECMag */
void fn_80047130(const Vec3f* src, const Vec3f* normal, Vec3f* dst); /* C_VECReflect */

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline f32 Vec3f_lengthSq(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline BOOL Vec3f_isZero(const Vec3f* self) {
    return Vec3f_lengthSq(self) <= lbl_8053EF78 * lbl_80539D44[0];
}

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053EF7C) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053EF8C * guess * (lbl_8053EF90 - x * (guess * guess));
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 lengthSq = Vec3f_lengthSq(self);

    if (!(lengthSq <= lbl_8053EF78 * lbl_80539D44[0])) {
        Vec3f_scale(self, invSqrt(lengthSq));
    }
}
