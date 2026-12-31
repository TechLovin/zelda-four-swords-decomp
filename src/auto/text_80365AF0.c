// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkClass_80365AF0 {
public:
    typedef void (UnkClass_80365AF0::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s8 unk_0x230;
    /* 0x231 */ u8 unk_0x231[0x3];
    /* 0x234 */ s32 mState;
    /* 0x238 */ u8 unk_0x238[0x10];
    /* 0x248 */ s32 mTimer0;
    /* 0x24C */ u8 unk_0x24C[0x10];
    /* 0x25C */ s32 mTimer1;
};

extern "C" {
extern UnkClass_80365AF0::StateFunc lbl_804ADC38[];
}

extern "C" void fn_80365AF0(UnkClass_80365AF0* self) {
    if (self->unk_0x230 == 0) {
        if (self->mTimer0 != 0) {
            self->mTimer0--;
        }
        if (self->mTimer1 != 0) {
            self->mTimer1--;
        }
        (self->*lbl_804ADC38[self->mState])();
    }
}
