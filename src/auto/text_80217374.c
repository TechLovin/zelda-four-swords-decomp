// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* same object as UnkStruct_80217484 (text_80217484.c) */
typedef struct UnkStruct_80217484 {
    /* 0x0 */ s32 mState; /* 0: centered, 1: turned by -0x4000, 2: turned by +0x4000 */
    /* 0x4 */ s32 mTimer;
    /* 0x8 */ s32 mDuration;
} UnkStruct_80217484;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
