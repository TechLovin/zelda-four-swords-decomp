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
