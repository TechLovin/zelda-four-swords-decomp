// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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
} UnkActor;

typedef struct UnkStruct_801D6E20 {
    /* 0x00 */ s32 mActorIds[16]; /* actors on the ring, -1 if none */
    /* 0x40 */ s32 mLayer;
    /* 0x44 */ s32 mState;
    /* 0x48 */ Vec3f mPos; /* center of the ring */
    /* 0x54 */ s16 mAngle;
    /* 0x56 */ s16 mAngleSpeed;
    /* 0x58 */ u8 unk_0x58; /* the ring slows down */
    /* 0x5C */ f32 mRadius;
    /* 0x60 */ f32 mScale;
    /* 0x64 */ s32 mTimer;
} UnkStruct_801D6E20;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         /* __float_epsilon */

u8 fn_801CD2F8(s32 layer);
s32 fn_801CD930(s16* value, s32 target, s32 step);
void fn_801D7DB4(UnkActor* self, f32 scale); /* set scale */
UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */

static inline f32 sinS(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosS(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

/* moves value towards target so that it gets there in the given number of frames */
static inline void approach(f32* value, f32 target, f32 frames) {
    if (frames < lbl_80539D44[0]) {
        *value = target;
    } else {
        *value += 1.0f / frames * (target - *value);
    }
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
extern "C" void fn_801D6E20(UnkStruct_801D6E20* __restrict self, const Vec3f* __restrict pos) {
    f32 posX = pos->x;
    f32 posY = -22.0f + pos->y;
    f32 posZ = pos->z;

    self->mPos.x = posX;
    self->mPos.y = posY;
    self->mPos.z = posZ;
    if (fn_801CD2F8(self->mLayer)) {
        self->mPos.y = -25.0f + pos->y;
    }

    switch (self->mState) {
    case 0:
        break;
    case 1: {
        s32 id = self->mActorIds[0];

        if (id >= 0) {
            UnkActor* actor = fn_801F666C(fn_801F856C(), id);

            if (actor != 0) {
                Vec3f_copy(&actor->mPos, &self->mPos);
            }
        }
        break;
    }
    case 2:
        self->mTimer++;
        if (self->mTimer >= 45) {
            self->mState = 3;
        } else {
            f32 frames = 45 - self->mTimer;

            approach(&self->mScale, 1.0f, frames);
            approach(&self->mRadius, 60.0f, frames);
        }
        break;
    case 3:
        if (self->unk_0x58) {
            fn_801CD930(&self->mAngleSpeed, 0, 0x20);
        } else {
            fn_801CD930(&self->mAngleSpeed, 0x100, 0x10);
        }
        self->mAngle += self->mAngleSpeed;
        break;
    case 4:
        break;
    }

    switch (self->mState) {
    case 2:
    case 3: {
        s32 id;

        for (s32 i = 0; i < 16; i++) {
            id = self->mActorIds[i];
            if (id >= 0) {
                UnkActor* actor = fn_801F666C(fn_801F856C(), id);

                if (actor != 0) {
                    Vec3f actorPos;
                    Vec2f offset;
                    Vec2f rotated;
                    s16 angle = self->mAngle + i * 0xFFF;

                    offset.x = 0.0f;
                    offset.y = self->mRadius;

                    f32 sin = sinS(-angle);
                    f32 cos = cosS(-angle);

                    rotated.x = offset.x * cos - offset.y * sin;
                    rotated.y = offset.x * sin + offset.y * cos;

                    Vec3f_Set(&actorPos, self->mPos.x + rotated.x, self->mPos.y + rotated.y, self->mPos.z);
                    Vec3f_copy(&actor->mPos, &actorPos);
                    if (self->mState == 2) {
                        fn_801D7DB4(actor, self->mScale);
                    }
                }
            }
        }
        break;
    }
    }
}
#pragma cplusplus reset
