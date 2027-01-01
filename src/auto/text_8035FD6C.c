// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

typedef struct SequenceStep {
    /* 0x0 */ s32 value; /* negative = end of the sequence */
    /* 0x4 */ s32 timer;
} SequenceStep; // size 0x8

typedef struct UnkClass_8035FD6C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x234 - 0x48];
    /* 0x234 */ s32 mStepTimer;
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ s32 mStepValue;
    /* 0x240 */ s32 mStepIndex;
    /* 0x244 */ s32 mSequence;
    /* 0x248 */ u8 unk_0x248[0x254 - 0x248];
    /* 0x254 */ s16 mAngle;
    /* 0x256 */ u8 unk_0x256[0x268 - 0x256];
    /* 0x268 */ f32 mSpeed;
    /* 0x26C */ u8 unk_0x26C[0x274 - 0x26C];
    /* 0x274 */ s32 mDirection;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ u8 unk_0x280[0x288 - 0x280];
    /* 0x288 */ Vec3f mTargetPos;
} UnkClass_8035FD6C;

extern const SequenceStep* lbl_804ADA98[];
extern const s32 lbl_80474020[4]; /* sequence for each direction: { 0, 2, 4, 6 } */
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern f32 lbl_80534C00[];         // atan table
extern const f32 lbl_80542A14;     /* 32768.0f / 3.1415927f */

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians

static inline s16 atan2s(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return radians * lbl_80542A14;
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

/* same code as in fn_8035FCD8; returns TRUE at the end of the sequence */
static inline u8 updateSequence(UnkClass_8035FD6C* self, s32 sequence) {
    if (self->mStepTimer == 0) {
        const SequenceStep* steps = lbl_804ADA98[sequence];

        if (steps[self->mStepIndex].value < 0) {
            return TRUE;
        }
        self->mStepTimer = steps[self->mStepIndex].timer;
        self->mStepValue = steps[self->mStepIndex].value;
        self->mStepIndex++;
    }
    return FALSE;
}

static inline void startSequence(UnkClass_8035FD6C* self, s32 sequence) {
    self->mStepTimer = 0;
    self->mStepIndex = 0;
    updateSequence(self, sequence);
}

static inline void updateDirection(UnkClass_8035FD6C* self) {
    u16 angle = self->mAngle;

    if (angle >= 0x2000 && angle < 0x6000) {
        self->mDirection = 3;
    } else if (angle >= 0x6000 && angle < 0xA000) {
        self->mDirection = 1;
    } else if (angle >= 0xA000 && angle < 0xE000) {
        self->mDirection = 2;
    } else {
        self->mDirection = 0;
    }
}

void fn_8035FD6C(UnkClass_8035FD6C* self) {
    if (updateSequence(self, self->mSequence) == TRUE) {
        self->unk_0x278 = 0;
        self->unk_0x27C = 0;
        self->mAngle = atan2s(self->mTargetPos.y - self->mPos.y, self->mTargetPos.x - self->mPos.x);
        self->mVelocity.x = self->mSpeed * cosShort(self->mAngle);
        self->mVelocity.y = self->mSpeed * sinShort(self->mAngle);
        updateDirection(self);
        self->mSequence = lbl_80474020[self->mDirection];
        self->mStepTimer = 0;
        self->mStepIndex = 0;
        updateSequence(self, self->mSequence);
    }
}
