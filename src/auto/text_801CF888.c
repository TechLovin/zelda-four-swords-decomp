// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkActor UnkActor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         // __float_epsilon
extern const f32 lbl_8053EFC4;     // 0.0f
extern const f32 lbl_8053EFE0;     // 32.0f
extern const f32 lbl_8053EFE4;     // 0.5f
extern const f32 lbl_8053EFE8;     // 3.0f
extern const f32 lbl_8053EFF4;

u8 fn_801CFA70(UnkActor* self, const Vec2f* from, const Vec2f* to, s32 layer);

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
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
