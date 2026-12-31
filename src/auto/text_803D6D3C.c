// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkClass_803D6D3C {
public:
    typedef void (UnkClass_803D6D3C::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mState;
};

extern "C" {
extern UnkClass_803D6D3C::StateFunc lbl_804B032C[7];
}

extern "C" void fn_803D6D3C(UnkClass_803D6D3C* self) {
    (self->*lbl_804B032C[self->mState])();
}

#pragma exceptions reset
#pragma cplusplus reset
