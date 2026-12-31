/* Functions from 0x80364F00 to 0x80364F60, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80364F00 {
    /* 0x000 */ u8 pad_0x0[0x25C];
    /* 0x25C */ s32 mTimer;
    /* 0x260 */ u8 pad_0x260[0x4];
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mIndex;
    /* 0x26C */ u8 pad_0x26C[0x4];
    /* 0x270 */ s8* mDurations; // a negative duration ends the list
    /* 0x274 */ s8* mFrames;
} UnkStruct_80364F00;

void fn_80364F00(UnkStruct_80364F00* self) {
    if (self->mTimer == 0) {
        self->mIndex++;
        if (self->mDurations[self->mIndex] < 0) {
            self->mIndex = 0;
        }
        self->mTimer = self->mDurations[self->mIndex];
        self->mFrame = self->mFrames[self->mIndex];
    }
}
