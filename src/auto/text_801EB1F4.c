// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size: 0x8

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size: 0x8

// Same object as in text_801EB00C.c
typedef struct UnkStruct_801EB950 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ f32 mMaxHeight;
    /* 0x18 */ f32 mInnerRadius;
    /* 0x1C */ f32 mOuterRadius;
    /* 0x20 */ f32 mInnerPull;
    /* 0x24 */ f32 mOuterPull;
    /* 0x28 */ f32 mPushSpeed;
    /* 0x2C */ f32 mPushHeight;
    /* 0x30 */ s16 mAngle;
} UnkStruct_801EB950;

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern f32 lbl_80539D44[];         // __float_epsilon
extern const f32 lbl_8053F678;     /* 0.0f */
extern const f32 lbl_8053F680;     /* 32.0f */
extern const f32 lbl_8053F684;     /* 0.5f */
extern const f32 lbl_8053F688;     /* 3.0f */
extern const f32 lbl_8053F68C;

s32 fn_801CD950(f32* value, f32 target, f32 step);

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 sinS(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosS(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec2f_set(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

static inline void Vec2f_rotate(Vec2f* vec, s16 angle) {
    f32 x = vec->x;
    vec->x = x * cosS(angle) - vec->y * sinS(angle);
    vec->y = x * sinS(angle) + vec->y * cosS(angle);
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F678) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053F684 * guess * (lbl_8053F688 - x * (guess * guess));
}

static inline f32 sqrtf(f32 x) {
    f32 guess;

    if (x <= lbl_8053F678) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_8053F684 * guess * (lbl_8053F688 - x * (guess * guess)));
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
