// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

extern "C" {

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct JAUSoundObject {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ f32 unk_0x4C; // volume, 0 to 1
} JAUSoundObject;

/* Same object as in text_801BB618.c and text_801BC9DC.c */
typedef struct UnkActor_801BC244 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ u8 unk_0x250[0x2B8 - 0x250];
    /* 0x2B8 */ s32 mTarget; /* player */
    /* 0x2BC */ s32 mTargetTimer;
    /* 0x2C0 */ s32 mDrainTimer;
    /* 0x2C4 */ s32 unk_0x2C4; /* player, -1 if none */
} UnkActor_801BC244;

void fn_801BC554(UnkActor_801BC244* self, s32 state); /* sets the state */
s32 fn_801D05F8(UnkActor_801BC244* self, const Vec3f* pos, f32 range); /* closest player, -1 if none */
void fn_801F0E34(UnkActor_801BC244* self, u32 soundId, s32 arg2);
JAUSoundObject* fn_801F1184(void* self);
u8 fn_8022DCD8(s32 player);
u8 fn_8022DD74(s32 player);
void fn_80236074(s32 player, s32 arg1, u8 arg2);
s32 fn_80236228(s32 player);
void fn_8023DFF4(s32 player, const Vec3f* velocity);
Vec3f* fn_8023E724(s32 player); /* the player's position */

}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline f32 clamp01(f32 value) {
    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }
    return value;
}

/* 0 at start, 1 at end */
static inline f32 getRatio(f32 value, f32 start, f32 end) {
    return clamp01((value - start) * (1.0f / (end - start)));
}

/* opacity of the sprite: fades out with the height above the ground */
static inline u8 UnkActor_getAlpha(UnkActor_801BC244* self) {
    switch (self->mState) {
        case 0:
        case 9:
            return 0;
        case 7:
        case 8:
            return 255;
        default:
            return 255.0f * getRatio(self->mPos.z, 100.0f, 48.0f);
    }
}

static inline void UnkActor_updateSound(UnkActor_801BC244* self) {
    switch (self->mState) {
        case 1:
        case 2: {
            u8 alpha = UnkActor_getAlpha(self);

            JAUSoundObject* sound = fn_801F1184(self);

            sound->unk_0x4C = alpha / 255.0f;
            fn_801F0E34(self, 0x400A3, 0);
            break;
        }
    }
}

/* Follows the closest player, once it has been the closest for a while */
static inline void UnkActor_updateTarget(UnkActor_801BC244* self) {
    switch (self->mState) {
        case 1:
        case 2: {
            s32 player;

            self->mTargetTimer++;
            player = fn_801D05F8(self, &self->mPos, 0.0f);
            if (player != self->mTarget) {
                if (player < 0) {
                    if (self->mState != 1 || self->mStateTimer >= 60) {
                        fn_801BC554(self, 5);
                    }
                } else if (self->mTargetTimer >= 45) {
                    self->mTarget = player;
                    self->mTargetTimer = 0;
                }
            }
            break;
        }
    }
}

static inline u8 UnkActor_isHolding(const UnkActor_801BC244* self) {
    u8 result = FALSE;

    switch (self->mState) {
        case 4:
        case 6:
        case 7:
        case 8:
            result = TRUE;
            break;
        case 5:
            break;
    }
    return result;
}

static inline u8 UnkActor_isDraining(const UnkActor_801BC244* self) {
    u8 result = FALSE;

    switch (self->mState) {
        case 6:
        case 7:
        case 8:
            result = TRUE;
            break;
    }
    return result;
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801BC244(UnkActor_801BC244* self) {
    UnkActor_updateSound(self);
    UnkActor_updateTarget(self);

    if (UnkActor_isHolding(self)) {
        if (!fn_8022DCD8(self->mTarget)) {
            fn_801BC554(self, 5);
        } else {
            Vec3f velocity;

            /* pulls the player towards the actor */
            Vec3f_set(&velocity, self->mPos.x - fn_8023E724(self->mTarget)->x,
                      self->mPos.y - fn_8023E724(self->mTarget)->y,
                      self->mPos.z - fn_8023E724(self->mTarget)->z - 10.0f);
            velocity.x *= 0.2f;
            velocity.y *= 0.2f;
            fn_8023DFF4(self->mTarget, &velocity);
        }
    }

    if (UnkActor_isDraining(self)) {
        self->mDrainTimer++;
        if (self->mDrainTimer >= 120) {
            if (fn_80236228(self->mTarget) >= 20) {
                fn_80236074(self->mTarget, 20, 1);
            }
            self->mDrainTimer = 0;
        }
    }

    if ((self->unk_0x230 & 0x8000) && fn_8022DD74(self->unk_0x2C4)) {
        self->unk_0x230 &= ~0x8000;
        self->unk_0x2C4 = -1;
    }
}
#pragma cplusplus reset
