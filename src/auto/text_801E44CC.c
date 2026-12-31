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

static inline void Rectf_Copy(Rectf* dst, const Rectf* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

static inline void Rectf_AddPos(Rectf* rect, f32 x, f32 y) {
    rect->left += x;
    rect->right += x;
    rect->top += y;
    rect->bottom += y;
}

u8 fn_801E44CC(UnkStruct_801E44CC* self, const Rectf* bounds, Vec2f* pos, Vec3f* direction) {
    Rectf box;
    Vec2f offset;
    BOOL isOutside;

    Rectf_Set(&box, self->mBox.left, self->mBox.top, self->mBox.right, self->mBox.bottom);
    box.left += pos->x;
    box.right += pos->x;
    box.top += pos->y;
    box.bottom += pos->y;
    isOutside = fn_801CC29C(bounds, &box, &offset);
    pos->x += offset.x;
    pos->y += offset.y;
    if (direction != NULL) {
        Vec2f_Normalize(&offset);
        Vec3f_Set(direction, offset.x, offset.y, lbl_8053F530);
    }
    return isOutside;
}
