/* Functions from 0x801ED968 to 0x801ED980, found by decomp-toolkit. */
#include "common.h"
typedef struct JASDspTChannel {
    /* 0x000 */ u16 mIsActive;
    /* 0x002 */ u16 mIsFinished;
    /* 0x004 */ u8 unk_0x4[0x10A - 0x4];
    /* 0x10A */ u16 mForcedStop;
    /* 0x10C */ u8 unk_0x10C[0x180 - 0x10C];
} JASDspTChannel;


void fn_801ED968(s16* timer) {
    *timer = 180;
}

void fn_801ED974(JASDspTChannel* self) {
    self->mIsActive = 0;
}
