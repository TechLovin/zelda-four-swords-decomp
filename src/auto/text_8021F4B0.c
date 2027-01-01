// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x98];
    /* 0x98 */ Vec3f mGlobalScl;
    /* 0xA4 */ u8 unk_0xA4[0xB0 - 0xA4];
    /* 0xB0 */ Vec2f mGlobalPScl;
} JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkStruct_8021F924 {
    /* 0x00 */ s32 mState;
    /* 0x04 */ s32 mTimer;
    /* 0x08 */ Vec3f mPos;
    /* 0x14 */ Vec3f unk_0x14; /* target in state 1 */
    /* 0x20 */ Vec3f unk_0x20; /* target in state 3 */
    /* 0x2C */ f32 unk_0x2C;   /* target z in state 5 */
    /* 0x30 */ f32 mScale;
    /* 0x34 */ JPABaseEmitter* unk_0x34[3];
} UnkStruct_8021F924;

extern s32 lbl_80539D44[]; /* __float_epsilon */
#define FLT_EPSILON (*(f32*)lbl_80539D44)
extern const f32 lbl_8053FDD8; /* 1.0f */
extern const f32 lbl_8053FDDC;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
void fn_8013CB44(void* self, void* arg1, s32 arg2, s32 arg3, s32 arg4);

/* moves value 1 / steps of the way to target */
static inline void stepToward(f32* value, f32 target, f32 steps) {
    if (steps < FLT_EPSILON) {
        *value = target;
    } else {
        *value += lbl_8053FDD8 / steps * (target - *value);
    }
}

static inline void JPABaseEmitter_setGlobalScale(JPABaseEmitter* self, f32 scale) {
    self->mGlobalScl.x = scale;
    self->mGlobalScl.y = scale;
    self->mGlobalScl.z = scale;
    self->mGlobalPScl.x = scale;
    self->mGlobalPScl.y = scale;
}

static inline void placeEmitters(UnkStruct_8021F924* self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (self->unk_0x34[i] != NULL) {
            fn_8013CB44(self->unk_0x34[i], &self->mPos, 0, 0, 1);
        }
    }
}

static inline void scaleEmitters(UnkStruct_8021F924* self, f32 scale) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (self->unk_0x34[i] != NULL) {
            JPABaseEmitter_setGlobalScale(self->unk_0x34[i], scale);
        }
    }
}

/* same body as fn_8021F924 */
static inline void releaseEmitters(UnkStruct_8021F924* self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (self->unk_0x34[i] != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
            fn_800EC240(manager, self->unk_0x34[i]);
            self->unk_0x34[i] = NULL;
        }
    }
    self->mTimer = 0;
    self->mState = 0;
}

BOOL fn_8021F4B0(UnkStruct_8021F924* self) {
    BOOL result = FALSE;

    self->mTimer++;
    if (self->mTimer < 0) {
        self->mTimer = 0;
    }
    switch (self->mState) {
        case 1:
            if (self->mTimer >= 240) {
                self->mTimer = 0;
                self->mState = 2;
            } else {
                f32 steps = 240 - self->mTimer;
                stepToward(&self->mPos.x, self->unk_0x14.x, steps);
                stepToward(&self->mPos.y, self->unk_0x14.y, steps);
                stepToward(&self->mPos.z, self->unk_0x14.z, steps);
                placeEmitters(self);
            }
            break;
        case 2:
            if (self->mTimer >= 60) {
                self->mTimer = 0;
                self->mState = 3;
            }
            break;
        case 3:
            if (self->mTimer >= 120) {
                self->mTimer = 0;
                self->mState = 4;
                result = TRUE;
            } else {
                f32 steps = 120 - self->mTimer;
                stepToward(&self->mPos.x, self->unk_0x20.x, steps);
                stepToward(&self->mPos.y, self->unk_0x20.y, steps);
                stepToward(&self->mPos.z, self->unk_0x20.z, steps);
                placeEmitters(self);
            }
            break;
        case 4:
            result = TRUE;
            break;
        case 5:
            result = TRUE;
            if (self->mTimer >= 60) {
                releaseEmitters(self);
            } else {
                f32 steps = 60 - self->mTimer;
                stepToward(&self->mPos.z, self->unk_0x2C, steps);
                stepToward(&self->mScale, lbl_8053FDDC, steps);
                placeEmitters(self);
                scaleEmitters(self, self->mScale);
            }
            break;
    }
    return result;
}
