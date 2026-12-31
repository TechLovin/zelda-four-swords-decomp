// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* See text_801DA504.c */
typedef struct UnkClass_801DA504 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x248 - 0x48];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x254 - 0x24C];
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ u8 unk_0x258[0x2D4 - 0x258];
    /* 0x2D4 */ Vec2f unk_0x2D4[12]; /* points to move to */
    /* 0x334 */ u8 unk_0x334;        /* index of the current one */
} UnkClass_801DA504;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053EFB8; /* -0.2f */
extern const f32 lbl_8053F1CC; /* 0.0f */
extern const f32 lbl_8053F1D8; /* 1.0f */
extern const f32 lbl_8053F1E4;
extern const f32 lbl_8053F1E8;
extern const f32 lbl_8053F1EC;
extern const f32 lbl_8053F1F0;

void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F1CC) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053F1E8 * guess * (lbl_8053F1EC - x * (guess * guess));
}

static inline void Vec2f_Set(Vec2f* v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

static inline void Vec2f_Scale(Vec2f* v, f32 scale) {
    v->x *= scale;
    v->y *= scale;
}

static inline void Vec2f_Sub(Vec2f* dst, const Vec2f* a, const Vec2f* b) {
    Vec2f_Set(dst, a->x - b->x, a->y - b->y);
}

static inline f32 Vec2f_LengthSq(const Vec2f* v) {
    return v->x * v->x + v->y * v->y;
}

static inline void Vec2f_Normalize(Vec2f* v) {
    f32 lengthSq = Vec2f_LengthSq(v);

    if (lengthSq <= lbl_8053F1E4 * lbl_80539D44[0]) {
        return;
    }
    Vec2f_Scale(v, invSqrt(lengthSq));
}

void fn_801D882C(UnkClass_801DA504* self) {
    switch (self->mState) {
    case 11:
    case 12:
    case 13:
    case 14: {
        f32 x = self->unk_0x2D4[self->unk_0x334].x - self->mPos.x;
        f32 y = self->unk_0x2D4[self->unk_0x334].y - self->mPos.y;
        f32 length = x * x + y * y;

        if (!(length <= lbl_8053F1E4 * lbl_80539D44[0])) {
            length = invSqrt(length);
            x *= length;
            y *= length;
        }
        x *= self->mSpeed;
        y *= self->mSpeed;
        fn_801F71A4(&self->mVelocity.x, x, lbl_8053F1F0, lbl_8053F1D8);
        fn_801F71A4(&self->mVelocity.y, y, lbl_8053F1F0, lbl_8053F1D8);
        break;
    }
    default:
        self->mVelocity.x = lbl_8053F1CC;
        switch (self->mState) {
        case 8:
        case 16:
            self->mVelocity.y += fabsf(lbl_8053EFB8);
            break;
        default:
            self->mVelocity.y = lbl_8053F1CC;
            break;
        }
        break;
    }
    self->mVelocity.z = lbl_8053F1CC;
}
