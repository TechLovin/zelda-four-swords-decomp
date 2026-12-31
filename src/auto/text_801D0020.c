/* Functions from 0x801D0020 to 0x801D0280, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_801D0020 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x194];
    /* 0x1AC */ Vec3f mPlayerPos[4];
} UnkActor_801D0020;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053EFC4; // 0.0f
extern const f32 lbl_8053EFE0; // 32.0f
extern const f32 lbl_8053EFE4; // 0.5f
extern const f32 lbl_8053EFE8; // 3.0f

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 fastSqrt(f32 x) {
    if (x > lbl_8053EFC4) {
        x = (f32)__frsqrte(x) * x;
    }
    return x;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053EFC4) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053EFE4 * guess * (lbl_8053EFE8 - x * (guess * guess));
    return x;
}
