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

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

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

static inline f32 Vec2f_length(const Vec2f* self) {
    return fastSqrt(lengthSquared(self->x, self->y));
}

static inline void Vec2f_normalize(Vec2f* self) {
    f32 lengthSq = lengthSquared(self->x, self->y);

    if (!(lengthSq <= lbl_805416B8 * lbl_80539D44[0])) {
        f32 scale = invSqrt(lengthSq);

        self->x *= scale;
        self->y *= scale;
    }
}

void fn_8030B774(UnkCamera* self) {
    s32 x;
    s32 y;

    if (fn_8023F264(self->mPlayer)) {
        if (self->mLayer != fn_8023DE58(self->mPlayer)) {
            self->mLayer = fn_8023DE58(self->mPlayer);
            fn_8030B97C(self);
        }
        self->unk_0x2B4 = fn_8030B570(self, &x, &y);
        if (self->unk_0x2B4 != self->unk_0x2B0) {
            Vec2f delta;
            f32 lengthSq;

            delta.x = x - self->mX;
            delta.y = y - self->mY;
            lengthSq = lengthSquared(delta.x, delta.y);
            if (fastSqrt(lengthSq) > lbl_805416B4) {
                if (!(lengthSq <= lbl_805416B8 * lbl_80539D44[0])) {
                    lengthSq = invSqrt(lengthSq);
                    delta.x *= lengthSq;
                    delta.y *= lengthSq;
                }
                self->mX += lbl_805416B4 * delta.x;
                self->mY += lbl_805416B4 * delta.y;
            } else {
                self->mX = x;
                self->mY = y;
                self->unk_0x2B0 = self->unk_0x2B4;
            }
        } else {
            self->mX = x;
            self->mY = y;
        }
    }
}
