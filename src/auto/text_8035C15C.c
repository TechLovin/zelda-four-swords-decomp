/* Functions from 0x8035C15C to 0x8035C230, found by decomp-toolkit. */
#include "common.h"

// One step of a sequence; a negative value ends it.
typedef struct SequenceStep {
    /* 0x0 */ s32 value;
    /* 0x4 */ s32 timer;
} SequenceStep; // size 0x8

typedef struct UnkClass_8035E394 {
    /* 0x000 */ u8 unk_0x0[0x244];
    /* 0x244 */ s32 mStepTimer;
    /* 0x248 */ s32 mStepValue;
    /* 0x24C */ s32 mStepIndex;
    /* 0x250 */ s32 unk_0x250;
} UnkClass_8035E394;

extern const SequenceStep* lbl_804AD460[11];

BOOL fn_8035C15C(UnkClass_8035E394* self, s32 sequence) {
    if (self->mStepTimer == 0) {
        const SequenceStep* steps = lbl_804AD460[sequence];

        if (steps[self->mStepIndex].value < 0) {
            return TRUE;
        }
        self->mStepTimer = steps[self->mStepIndex].timer;
        self->mStepValue = steps[self->mStepIndex].value;
        self->mStepIndex++;
    }
    return FALSE;
}

void fn_8035C1C4(UnkClass_8035E394* self, s32 sequence, s32 arg2) {
    self->unk_0x250 = arg2;
    self->mStepTimer = 0;
    self->mStepIndex = 0;
    fn_8035C15C(self, sequence);
}

