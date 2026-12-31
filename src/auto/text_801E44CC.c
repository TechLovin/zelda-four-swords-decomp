// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Rectf {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rectf; // size 0x10

typedef struct UnkStruct_801E44CC {
    /* 0x00 */ u8 unk_0x00[0x80];
    /* 0x80 */ Rectf mBox; /* relative to the position */
} UnkStruct_801E44CC;

extern s32 lbl_80539D44[]; // __float_epsilon
#define FLT_EPSILON (*(f32*)lbl_80539D44)

extern const f32 lbl_8053F530; /* 0.0f */
extern const f32 lbl_8053F534;
extern const f32 lbl_8053F538;
extern const f32 lbl_8053F53C;

BOOL fn_801CC29C(const Rectf* bounds, const Rectf* inner, Vec2f* offset);

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F530) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053F538 * guess * (lbl_8053F53C - x * (guess * guess));
}

static inline void Vec2f_Scale(Vec2f* v, f32 scale) {
    v->x *= scale;
    v->y *= scale;
}

static inline f32 Vec2f_LengthSq(const Vec2f* v) {
    return v->x * v->x + v->y * v->y;
}

static inline void Vec2f_Normalize(Vec2f* v) {
    f32 lengthSq = Vec2f_LengthSq(v);

    if (lengthSq <= lbl_8053F534 * FLT_EPSILON) {
        return;
    }
    Vec2f_Scale(v, invSqrt(lengthSq));
}

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Rectf_Set(Rectf* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}
