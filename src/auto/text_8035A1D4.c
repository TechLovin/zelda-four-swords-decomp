// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkClass_8035A1D4 {
public:
    typedef void (UnkClass_8035A1D4::*StateFunc)();

    /* 0x00 */ u8 unk_0x00[0x90];
    /* 0x90 */ u32 mFlags; /* bits 7-11: state */

    u32 getState() const { return (mFlags >> 7) & 0x1F; }
};

extern "C" {
extern UnkClass_8035A1D4::StateFunc lbl_804AD30C[5];
}

extern "C" void fn_8035A1D4(UnkClass_8035A1D4* self) {
    (self->*lbl_804AD30C[self->getState()])();
}

#pragma exceptions reset
#pragma cplusplus reset
