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

#define FLT_TOLERANCE (lbl_8053F158 * lbl_80539D44[0])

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
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

void fn_801D70BC(UnkStruct_801D70BC* self, const Vec3f* pos, s32 player) {
    f32 posX;
    f32 posY;
    f32 posZ;
    s32 id;

    posX = pos->x;
    posY = pos->y;
    posZ = pos->z;
    posY = lbl_8053F16C + posY;
    self->mPos.x = posX;
    self->mPos.y = posY;
    self->mPos.z = posZ;
    if (fn_801CD2F8(self->mLayer)) {
        self->mPos.y = lbl_8053F170 + pos->y;
    }

    id = self->mActorId;
    if (id >= 0) {
        UnkActor* actor = fn_801F666C(fn_801F856C(), id);

        if (actor != NULL) {
            Vec3f velocity;
            f32 x;
            f32 y;

            if (player >= 0 && player < 4) {
                f32 dirY = fn_8023E724(player)->y - actor->mPos.y;
                f32 dirX = fn_8023E724(player)->x - actor->mPos.x;
                f32 sin;
                f32 cos;
                s16 angle;

                if (dirX * dirX + dirY * dirY <= FLT_TOLERANCE) {
                    dirX = lbl_8053F174;
                    dirY = lbl_8053F150;
                } else {
                    f32 lengthSq = dirX * dirX + dirY * dirY;

                    if (!(lengthSq <= FLT_TOLERANCE)) {
                        lengthSq = invSqrt(lengthSq);
                        dirX *= lengthSq;
                        dirY *= lengthSq;
                    }
                }

                angle = fn_801CD664(0xE39) - 0x71C;
                sin = sinS(-angle);
                cos = cosS(-angle);
                x = dirX * cos - dirY * sin;
                y = dirX * sin + dirY * cos;
            } else {
                s16 angle = fn_801CD664(0x10000);

                x = sinS(angle);
                y = cosS(angle);
            }
            velocity.x = x * lbl_8053F188;
            velocity.y = y * lbl_8053F188;
            velocity.z = lbl_8053F150;
            Vec3f_copy(&actor->mVelocity, &velocity);
        }
    }
    self->mState = 4;
}
