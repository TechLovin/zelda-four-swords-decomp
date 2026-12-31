// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkClass_8035E57C {
public:
    typedef void (UnkClass_8035E57C::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimer0;
    /* 0x238 */ u8 unk_0x238[0xC];
    /* 0x244 */ s32 mTimer1;
};

extern "C" {
extern UnkClass_8035E57C::StateFunc lbl_804AD6A8[6];
}

extern "C" void fn_8035E57C(UnkClass_8035E57C* self) {
    if (self->mTimer0 != 0) {
        self->mTimer0--;
    }
    if (self->mTimer1 != 0) {
        self->mTimer1--;
    }
    (self->*lbl_804AD6A8[self->mState])();
}

#pragma exceptions reset
#pragma cplusplus reset
