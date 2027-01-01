// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8035E394 {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mSubState;
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ s32 mStepTimer;
    /* 0x248 */ s32 mStepValue;
    /* 0x24C */ s32 mStepIndex;
} UnkClass_8035E394;

extern const s32 lbl_80472718[];
extern const s32 lbl_80472780[];

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
u8 fn_8035C15C(UnkClass_8035E394* self, s32 sequence);
void fn_8035C1C4(UnkClass_8035E394* self, s32 sequence, s32 arg2);

/* steps through the values 0x14, 0x18, 0x19, then back to 8; returns TRUE at the end */
static inline BOOL updateSteps(UnkClass_8035E394* self) {
    if (self->mStepValue < 0x14) {
        self->mStepValue = 0x14;
        self->mStepTimer = 9;
    } else if (self->mStepTimer == 0) {
        if (self->mStepValue == 0x14) {
            self->mStepValue = 0x18;
            self->mStepTimer = 60;
        } else if (self->mStepValue == 0x18) {
            self->mStepValue = 0x19;
            self->mStepTimer = 3;
        } else {
            self->mStepValue = 8;
            return TRUE;
        }
    }
    return FALSE;
}
