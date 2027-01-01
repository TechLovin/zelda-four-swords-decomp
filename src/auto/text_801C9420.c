// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec2f mPos;
    /* 0x014 */ u8 unk_0x014[0x230 - 0x14];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x32C - 0x234];
    /* 0x32C */ Vec2f unk_0x32C; /* target position */
} UnkActor;

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8053EED8; // 0.5f
extern const f32 lbl_8053EEF4; // 0.0f
extern const f32 lbl_8053EF08; // 32.0f
extern const f32 lbl_8053EF0C; // 3.0f
extern const f32 lbl_8053EF10; // 8.0f
extern const f32 lbl_8053EF14; // 14.0f

#define FLT_TOLERANCE (lbl_8053EF08 * lbl_80539D44[0])

u8 fn_801CF888(UnkActor* self, const Vec2f* from, const Vec2f* to, s32 layer); /* is the way blocked? */

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053EEF4) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053EED8 * guess * (lbl_8053EF0C - x * (guess * guess));
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec2f_scale(Vec2f* self, f32 scale) {
    self->x *= scale;
    self->y *= scale;
}

static inline void Vec2f_negate(Vec2f* self) {
    self->x = -self->x;
    self->y = -self->y;
}

static inline void Vec2f_normalize(Vec2f* self) {
    f32 lengthSq = square(self->x) + square(self->y);

    if (!(lengthSq <= FLT_TOLERANCE)) {
        Vec2f_scale(self, invSqrt(lengthSq));
    }
}
