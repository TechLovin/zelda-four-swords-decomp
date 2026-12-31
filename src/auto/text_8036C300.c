// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkClass_8036C300 {
public:
    typedef void (UnkClass_8036C300::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x23C];
    /* 0x23C */ s32 mState;
    /* 0x240 */ u8 unk_0x240[0xB0];
    /* 0x2F0 */ s32 mTimer;
};

extern "C" {
extern UnkClass_8036C300::StateFunc lbl_804AE070[2];
void fn_801F0E34(void* actor, u32 soundId, s32 arg2);
}

extern "C" void fn_8036C300(UnkClass_8036C300* self) {
    if (self->mTimer != 0) {
        self->mTimer--;
        if (self->mTimer == 225) {
            fn_801F0E34(self, 0x30082, 0);
        } else if (self->mTimer == 180) {
            fn_801F0E34(self, 0x30082, 0);
            fn_801F0E34(self, 0x30083, 0);
        }
    }
    // The table starts at state 4.
    (self->*lbl_804AE070[self->mState - 4])();
}

#pragma exceptions reset
#pragma cplusplus reset
