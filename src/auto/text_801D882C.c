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
    x = lbl_8053F1E8 * guess * (lbl_8053F1EC - x * (guess * guess));
    return x;
}
