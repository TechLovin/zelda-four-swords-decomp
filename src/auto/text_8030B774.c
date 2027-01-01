// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct UnkCamera {
    /* 0x000 */ u8 unk_0x000[0x288];
    /* 0x288 */ s32 mPlayer;
    /* 0x28C */ s32 mLayer;
    /* 0x290 */ s32 mX;
    /* 0x294 */ s32 mY;
    /* 0x298 */ s32 mOffsetX;
    /* 0x29C */ s32 mOffsetY;
    /* 0x2A0 */ s32 mRight;
    /* 0x2A4 */ s32 mLeft;
    /* 0x2A8 */ s32 mBottom;
    /* 0x2AC */ s32 mTop;
    /* 0x2B0 */ s32 unk_0x2B0; // player
    /* 0x2B4 */ s32 unk_0x2B4; // player
} UnkCamera;

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_805416A8; // 0.0f
extern const f32 lbl_805416AC; // 0.5f
extern const f32 lbl_805416B0; // 3.0f
extern const f32 lbl_805416B4; // 16.0f
extern const f32 lbl_805416B8; // 32.0f

s32 fn_8023DE58(s32 player); /* the player's layer */
u8 fn_8023F264(s32 player);
s32 fn_8030B570(UnkCamera* self, s32* outX, s32* outY);
void fn_8030B97C(UnkCamera* self);

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 fastSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_805416A8) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_805416AC * guess * (lbl_805416B0 - x * (guess * guess)));
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_805416A8) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_805416AC * guess * (lbl_805416B0 - x * (guess * guess));
}

