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

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* See text_801D686C.c */
typedef struct UnkActor_801D4C70 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x248 - 0x48];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x254 - 0x24C];
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ u8 unk_0x258[0x5B0 - 0x258];
    /* 0x5B0 */ s32 mPlayer; /* player to follow, negative: none */
    /* 0x5B4 */ u8 unk_0x5B4[0x5BC - 0x5B4];
    /* 0x5BC */ Vec2f unk_0x5BC;
    /* 0x5C4 */ Vec2f unk_0x5C4;
    /* 0x5CC */ u8 unk_0x5CC[0x5D1 - 0x5CC];
    /* 0x5D1 */ u8 unk_0x5D1;
    /* 0x5D2 */ s16 unk_0x5D2; /* angle */
    /* 0x5D4 */ u8 unk_0x5D4[0x5EC - 0x5D4];
    /* 0x5EC */ Vec2f unk_0x5EC;
    /* 0x5F4 */ Vec2f unk_0x5F4;
} UnkActor_801D4C70;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         /* __float_epsilon */
extern const f32 lbl_8053F0C8;     /* 0.0f */
extern const f32 lbl_8053F0D0;     /* 32.0f */
extern const f32 lbl_8053F0D8;     /* 1.0f */
extern const f32 lbl_8053F0E0;
extern const f32 lbl_8053F0E4;
extern const f32 lbl_8053F0F4;
extern const f32 lbl_8053F0F8; /* 0.5f */
extern const f32 lbl_8053F0FC; /* 3.0f */
extern const f32 lbl_8053F100;

void fn_801D01A0(UnkActor_801D4C70* self, const Vec2f* target, Vec2f* out, f32 maxSpeed);
void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec2f_scale(Vec2f* v, f32 scale) {
    v->x *= scale;
    v->y *= scale;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F0C8) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053F0F8 * guess * (lbl_8053F0FC - x * (guess * guess));
}

void fn_801D4C70(UnkActor_801D4C70* self) {
    switch (self->mState) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 17:
        self->mVelocity.x = lbl_8053F0C8;
        self->mVelocity.y = lbl_8053F0C8;
        break;
    case 21: {
        Vec2f velocity;

        fn_801D01A0(self, &self->unk_0x5EC, &velocity, lbl_8053F0F4);
        self->mVelocity.x = velocity.x;
        self->mVelocity.y = velocity.y;
        break;
    }
    case 22: {
        Vec2f velocity;

        fn_801D01A0(self, &self->unk_0x5F4, &velocity, lbl_8053F0F8);
        self->mVelocity.x = velocity.x;
        self->mVelocity.y = velocity.y;
        break;
    }
    default:
        if (self->unk_0x5D1 != 0) {
            f32 x = lbl_8053F0E4 * lbl_8052EBC0[(u16)self->unk_0x5D2 >> 5].sin;
            f32 y = lbl_8053F0E4 * lbl_8052EBC0[(u16)self->unk_0x5D2 >> 5].cos;

            self->mVelocity.x = x;
            self->mVelocity.y = y;
        } else {
            f32 x = lbl_8053F0C8;
            f32 y = lbl_8053F0C8;
            u8 moving = TRUE;
            f32 targetX;
            f32 targetY;

            switch (self->mState) {
            case 4:
            case 6:
            case 7:
            case 8:
            case 9:
                moving = FALSE;
                break;
            case 18:
            case 19:
            case 20:
                targetX = self->unk_0x5C4.x;
                targetY = self->unk_0x5C4.y;
                break;
            default:
                if (self->mPlayer >= 0) {
                    Vec3f* pos = fn_8023E724(self->mPlayer);

                    targetX = pos->x;
                    targetY = pos->y;
                } else {
                    targetX = self->unk_0x5BC.x;
                    targetY = self->unk_0x5BC.y;
                }
                break;
            }
            if (moving) {
                y = targetY - self->mPos.y;
                x = targetX - self->mPos.x;
                if (!(x * x + y * y <= lbl_8053F0D0 * lbl_80539D44[0])) {
                    f32 scale = invSqrt(x * x + y * y);

                    x *= scale;
                    y *= scale;
                }
                if (self->mState == 18) {
                    x *= lbl_8053F0E0;
                    y *= lbl_8053F0E0;
                } else {
                    x *= self->mSpeed;
                    y *= self->mSpeed;
                }
            }
            fn_801F71A4(&self->mVelocity.x, x, lbl_8053F100, lbl_8053F0D8);
            fn_801F71A4(&self->mVelocity.y, y, lbl_8053F100, lbl_8053F0D8);
        }
        break;
    }
}
