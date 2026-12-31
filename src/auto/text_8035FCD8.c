// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SequenceStep {
    /* 0x0 */ s32 value; /* negative = end of the sequence */
    /* 0x4 */ s32 timer;
} SequenceStep; // size 0x8

typedef struct UnkClass_8035FCD8 {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 mStepTimer;
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ s32 mStepValue;
    /* 0x240 */ s32 mStepIndex;
    /* 0x244 */ s32 mSequence;
} UnkClass_8035FCD8;

extern const SequenceStep* lbl_804ADA98[];

void fn_80360914(UnkClass_8035FCD8* self);

/* same code as fn_8035C15C; returns TRUE at the end of the sequence */
static inline u8 updateSequence(UnkClass_8035FCD8* self, s32 sequence) {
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

void fn_8035FCD8(UnkClass_8035FCD8* self) {
    if (updateSequence(self, self->mSequence) == TRUE) {
        fn_80360914(self);
    }
}
