// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SequenceStep {
    /* 0x0 */ s32 value; /* negative = end of the sequence */
    /* 0x4 */ s32 timer;
} SequenceStep; // size 0x8

typedef struct UnkClass_8035FF70 {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 mStepTimer;
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ s32 mStepValue;
    /* 0x240 */ s32 mStepIndex;
    /* 0x244 */ u8 unk_0x244[0x270 - 0x244];
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ u8 unk_0x274[0x280 - 0x274];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 unk_0x284[0x2A0 - 0x284];
    /* 0x2A0 */ u8 unk_0x2A0[0x2B0 - 0x2A0];
    /* 0x2B0 */ u8 unk_0x2B0;
} UnkClass_8035FF70;

extern const SequenceStep lbl_804742A8[];

void fn_8021A570(void* self, s32 arg1);
void fn_80360914(UnkClass_8035FF70* self);

void fn_8035FF70(UnkClass_8035FF70* self) {
    if (self->unk_0x2B0 == 1) {
        if (self->unk_0x270 == 0) {
            fn_8021A570(self->unk_0x2A0, 1);
        } else if (self->mStepTimer == 0) {
            if (lbl_804742A8[self->mStepIndex].value < 0) {
                self->mStepIndex = 0;
            }
            self->mStepTimer = lbl_804742A8[self->mStepIndex].timer;
            self->mStepValue = lbl_804742A8[self->mStepIndex].value;
            self->mStepIndex++;
        }
    }
    if (self->unk_0x280 == 0) {
        fn_80360914(self);
    }
}
