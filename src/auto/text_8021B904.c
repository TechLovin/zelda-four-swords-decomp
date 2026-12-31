// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Wandering direction: two timers, each with a random duration (set up by fn_8021BA30). */
typedef struct UnkStruct_8021BA30 {
    /* 0x00 */ s32 mTurnTimer;
    /* 0x04 */ s32 mTurnDuration; /* random, 30 to 120 */
    /* 0x08 */ s32 mDriftTimer;
    /* 0x0C */ s32 mDriftDuration; /* random, 10 to 30 */
    /* 0x10 */ s16 mAngle;
} UnkStruct_8021BA30; // size 0x14

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
s32 fn_801CD930(s16* value, s32 target, s32 step);

/* Random integer in [min, max]. */
static inline s32 randomRange(s32 min, s32 max) {
    s32 value = fn_801CD664(max - min + 1) + min;
    return value;
}

s16 fn_8021B904(UnkStruct_8021BA30* self, s16 angle, u8 blocked) {
    if (blocked) {
        self->mDriftTimer = 0;
        self->mDriftDuration = fn_801CD664(21) + 10;
        self->mTurnTimer++;
        if (self->mTurnTimer >= self->mTurnDuration) {
            angle += -0x8000;
            angle += fn_801CD664(0x4001) - 0x2000;
            self->mTurnTimer = 0;
            self->mTurnDuration = fn_801CD664(91) + 30;
        }
        self->mAngle = angle;
    } else {
        self->mTurnTimer = 0;
        self->mTurnDuration = fn_801CD664(91) + 30;
        self->mDriftTimer++;
        if (self->mDriftTimer >= self->mDriftDuration) {
            self->mAngle += fn_801CD664(0x8001) - 0x4000;
            self->mDriftTimer = 0;
            self->mDriftDuration = fn_801CD664(21) + 10;
        }
        fn_801CD930(&angle, self->mAngle, 0x200);
    }
    return angle;
}
