// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 mAnimation;
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mFrameTimer;
    /* 0x238 */ u8 unk_0x238[0x240 - 0x238];
    /* 0x240 */ s32 mFrameIndex;
    /* 0x244 */ u8 unk_0x244[0x24C - 0x244];
    /* 0x24C */ s32 mFrame;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ f32 mTargetZ;
    /* 0x25C */ f32 mMaxStep;
    /* 0x260 */ u16 mRotationY;
    /* 0x264 */ Vec3f mPlayerPos[4];
} UnkActor;

typedef struct UnkActorData {
    /* 0x00 */ u16 unk_0x00[20];
    /* 0x28 */ s32 unk_0x28[24];
    /* 0x88 */ s32 mFrames[3 * 4];     /* by animation and frame index */
    /* 0xB8 */ s32 mFrameTimes[3 * 4]; /* by animation and frame index */
    /* 0xE8 */ s32 mAnimations[3];
} UnkActorData; // size 0xF4

extern UnkActorData lbl_804A37E0;
extern f32 lbl_80539D38[]; /* __float_nan */
extern s32 lbl_8053A118;
extern const f32 lbl_8053EA10; /* 1.0f */
extern const f32 lbl_8053EA28; /* 0.3f */
extern const f32 lbl_8053EA2C; /* 0.1f */
extern const f32 lbl_8053EA30; /* 3.0f */
extern const f32 lbl_8053EA34; /* 14.0f */
extern const f32 lbl_8053EA38; /* 10.0f */
extern const f32 lbl_8053EA3C; /* 8.0f */
extern const f32 lbl_8053EA58; /* 200.0f */
extern const f32 lbl_8053EA5C; /* 2.25f */
extern const f32 lbl_8053EA60; /* 2.0f */

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline BOOL isPlayerOnLayer(s32 player, s32 layer) {
    return layer == fn_8023DE58(player);
}

static inline f32 fabsf(f32 x) {
    return (f32)__fabs(x);
}

static inline int fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7F800000) {
    case 0x7F800000:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_NAN;
        } else {
            return FP_INFINITE;
        }
        break;
    case 0:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_SUBNORMAL;
        } else {
            return FP_ZERO;
        }
        break;
    }
    return FP_NORMAL;
}

static inline f32 sqrtf(f32 x) {
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x < 0.0) {
        return lbl_80539D38[0];
    } else if (fpclassifyf(x) == FP_NAN) {
        return lbl_80539D38[0];
    }
    return x;
}

static inline f32 getLength(f32 x, f32 y) {
    f32 length = x * x + y * y;
    return sqrtf(length);
}

void fn_801B5228(UnkActor* self) {
    const UnkActorData* data = &lbl_804A37E0;
    int i;

    fn_801F71A4(&self->mPos.z, self->mTargetZ, lbl_8053EA28, self->mMaxStep);

    switch (self->mState) {
    case 8:
        self->mAnimation = data->mAnimations[self->unk_0x250 - 1];
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i) && isPlayerOnLayer(i, self->mLayer)) {
                Vec3f* pos = fn_8023E724(i);

                self->mPlayerPos[i].x = pos->x;
                self->mPlayerPos[i].y = pos->y;
                self->mPlayerPos[i].z = pos->z;
                if (i == 0) {
                    self->mPlayerPos[i].y += lbl_8053EA2C;
                }
            }
        }
        self->mMaxStep = lbl_8053EA30;
        self->mState = 9;
        /* fallthrough */
    case 9: {
        Vec3f* pos = fn_8023E724(0);
        f32 x = pos->x;
        f32 y = pos->y;
        f32 dx;
        f32 dz;

        self->mTargetZ = lbl_8053EA34;
        if (self->unk_0x250 == 1) {
            self->mRotationY = 3000;
            x -= lbl_8053EA38;
            self->mTargetZ = lbl_8053EA3C;
        }
        if (self->unk_0x250 == 3) {
            self->mRotationY = -3000;
            x += lbl_8053EA38;
            self->mTargetZ = lbl_8053EA3C;
        }
        fn_801F71A4(&self->mPos.x, x, lbl_8053EA28, self->mMaxStep);
        self->mPos.y = y;
        dz = fabsf(self->mPos.z - self->mTargetZ);
        dx = fabsf(self->mPos.x - x);
        if (getLength(dx, dz) < lbl_8053EA10) {
            if (--lbl_8053A118 == 0) {
                for (i = 0; i < 4; i++) {
                    if (fn_8023F264(i) && isPlayerOnLayer(i, self->mLayer)) {
                        fn_80230498(i, &self->mPlayerPos[i], 0x3E, 0xFF, -0x80, -0x80, 1);
                    }
                }
                fn_801F0E34(self, 0x50052, 0);
            }
            self->mState = 10;
        }
        break;
    }
    case 10:
        if (lbl_8053A118 <= 0) {
            if (lbl_8053EA58 != self->mTargetZ) {
                self->mTargetZ = lbl_8053EA58;
                self->mMaxStep = lbl_8053EA5C;
            } else if (self->unk_0x250 == 2) {
                f32 z = self->mPos.z;

                for (i = 0; i < 4; i++) {
                    if (fn_8023F264(i) && isPlayerOnLayer(i, self->mLayer)) {
                        fn_801F71A4(&self->mPlayerPos[i].z, z, lbl_8053EA28, self->mMaxStep);
                        fn_80230498(i, &self->mPlayerPos[i], 0xB0, 0xFF, -0x80, -0x80, 1);
                    }
                }
                if (fabsf(self->mPos.z - self->mTargetZ) < lbl_8053EA60) {
                    lbl_8053A118 = 777;
                }
            }
        }
        break;
    }

    if (self->mFrameTimer == 0) {
        self->mFrame = data->mFrames[self->mAnimation * 4 + self->mFrameIndex];
        self->mFrameTimer = data->mFrameTimes[self->mAnimation * 4 + self->mFrameIndex];
        self->mFrameIndex++;
        self->mFrameIndex &= 3;
    }
}
