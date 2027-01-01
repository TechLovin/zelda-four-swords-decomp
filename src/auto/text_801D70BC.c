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
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x3C - 0x18];
    /* 0x3C */ Vec3f mVelocity;
} UnkActor;

typedef struct UnkStruct_801D70BC {
    /* 0x00 */ s32 mActorId; /* the actor to throw, -1 if none */
    /* 0x04 */ u8 unk_0x04[0x40 - 0x4];
    /* 0x40 */ s32 mLayer;
    /* 0x44 */ s32 mState;
    /* 0x48 */ Vec3f mPos;
} UnkStruct_801D70BC;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         // __float_epsilon
extern const f32 lbl_8053F150;     /* 0.0f */
extern const f32 lbl_8053F158;
extern const f32 lbl_8053F160;
extern const f32 lbl_8053F164;
extern const f32 lbl_8053F16C;
extern const f32 lbl_8053F170;
extern const f32 lbl_8053F174;
extern const f32 lbl_8053F188;

#define FLT_TOLERANCE (32.0f * lbl_80539D44[0])

u8 fn_801CD2F8(s32 layer);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);        /* actor manager */
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline f32 sinS(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosS(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= 0.0f) {
        return x;
    }
    guess = __frsqrte(x);
    x = 0.5f * guess * (3.0f - x * (guess * guess));
    return x;
}

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = z;
}

#pragma cplusplus on
extern "C" void fn_801D70BC(UnkStruct_801D70BC* __restrict self, const Vec3f* __restrict pos, s32 player) {
    s32 id;

    self->mPos.x = pos->x;
    self->mPos.y = -22.0f + pos->y;
    self->mPos.z = pos->z;
    if (fn_801CD2F8(self->mLayer)) {
        self->mPos.y = -25.0f + pos->y;
    }

    id = self->mActorId;
    if (id >= 0) {
        UnkActor* actor = fn_801F666C(fn_801F856C(), id);

        if (actor != 0) {
            Vec3f velocity;
            f32 x;
            f32 y;

            if (player >= 0 && player < 4) {
                f32 dirX;
                f32 dirY;

                dirY = fn_8023E724(player)->y - actor->mPos.y;
                dirX = fn_8023E724(player)->x - actor->mPos.x;
                if (dirX * dirX + dirY * dirY <= FLT_TOLERANCE) {
                    dirX = 1.0f;
                    dirY = 0.0f;
                } else {
                    f32 lengthSq = dirX * dirX + dirY * dirY;

                    if (!(lengthSq <= FLT_TOLERANCE)) {
                        lengthSq = invSqrt(lengthSq);
                        dirX *= lengthSq;
                        dirY *= lengthSq;
                    }
                }

                s16 angle = fn_801CD664(0xE39) - 0x71C;
                f32 cos = cosS(-angle);
                f32 sin = sinS(-angle);
                x = dirX * cos - dirY * sin;
                y = dirX * sin + dirY * cos;
            } else {
                s16 angle = fn_801CD664(0x10000);

                y = cosS(angle);
                x = sinS(angle);
            }
            x *= 5.0f;
            y *= 5.0f;
            Vec3f_Set(&velocity, x, y, 0.0f);
            Vec3f_copy(&actor->mVelocity, &velocity);
        }
    }
    self->mState = 4;
}
#pragma cplusplus reset
