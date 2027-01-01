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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ f32 mSpeedX;
    /* 0x040 */ f32 mSpeedY;
    /* 0x044 */ u8 unk_0x044[0x230 - 0x44];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState; /* set by fn_801B91A8 */
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254; /* speed */
} UnkActor;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053EB20; /* 0.0f */
extern const f32 lbl_8053EB30; /* 32.0f */
extern const f32 lbl_8053EB34; /* 0.5f */
extern const f32 lbl_8053EB38; /* 3.0f */

void fn_801B91A8(UnkActor* self, s32 state);
u8 fn_801CEBD0(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_801F285C(UnkActor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
u8 fn_801F2FAC(UnkActor* self);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline u8 isMovingState(s32 state) {
    u8 result = FALSE;

    switch (state) {
        case 1:
        case 2:
        case 3:
        case 5:
            result = TRUE;
            break;
        case 4:
            break;
    }
    return result;
}

static inline u8 canTouchPlayer(UnkActor* self, s32 state) {
    u8 result = TRUE;

    if (isMovingState(state)) {
        result = FALSE;
        if (self->unk_0x24C < 10) {
            switch (state) {
                case 1:
                case 5:
                    result = TRUE;
                    break;
            }
        }
    }
    return result;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053EB20) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053EB34 * guess * (lbl_8053EB38 - x * (guess * guess));
    return x;
}

u8 fn_801B8518(UnkActor* self) {
    u8 result = 0;
    s32 state = self->mState;

    if (canTouchPlayer(self, state)) {
        if (self->unk_0x230 & 0x2000) {
            fn_801CEBD0(self);
        } else if (state == 0) {
            s32 player = fn_801F285C(self, NULL, NULL, 1, -1);

            if (player >= 0) {
                Vec2f delta;

                fn_801B91A8(self, 5);
                delta.y = self->mPos.y - fn_8023E724(player)->y;
                delta.x = self->mPos.x - fn_8023E724(player)->x;
                if (delta.x * delta.x + delta.y * delta.y <= lbl_8053EB30 * lbl_80539D44[0]) {
                    self->mSpeedX = lbl_8053EB20;
                    self->mSpeedY = self->unk_0x254;
                } else {
                    f32 lengthSq = lengthSquared(delta.x, delta.y);

                    if (!(lengthSq <= lbl_8053EB30 * lbl_80539D44[0])) {
                        lengthSq = invSqrt(lengthSq);
                        delta.x *= lengthSq;
                        delta.y *= lengthSq;
                    }
                    delta.x *= self->unk_0x254;
                    delta.y *= self->unk_0x254;
                    self->mSpeedX = delta.x;
                    self->mSpeedY = delta.y;
                }
                fn_801F0E34(self, 0x4003B, 0);
            }
        }
    } else {
        result = fn_801F2FAC(self);
    }
    return result;
}
