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

s16 fn_80217374(UnkStruct_80217484* self, s16 angle) {
    s16 result = angle;

    self->mTimer++;
    if (self->mTimer >= self->mDuration) {
        switch (self->mState) {
            case 0:
                if (fn_801CD664(2) == 0) {
                    self->mDuration = fn_801CD664(61) + 60;
                    self->mState = 1;
                    self->mTimer = 0;
                    result = angle - 0x4000;
                } else {
                    self->mDuration = fn_801CD664(61) + 60;
                    self->mState = 2;
                    self->mTimer = 0;
                    result = angle + 0x4000;
                }
                break;
            case 1:
            case 2: {
                s16 turned = angle;
                self->mDuration = fn_801CD664(1) + 180;
                if (self->mState == 1) {
                    turned = angle + 0x4000;
                } else {
                    turned -= 0x4000;
                }
                self->mState = 0;
                self->mTimer = 0;
                result = turned;
                break;
            }
        }
    }
    return result;
}
