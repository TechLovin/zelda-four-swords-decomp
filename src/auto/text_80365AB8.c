// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkClass_80365AB8 {
public:
    typedef void (UnkClass_80365AB8::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 mState;
};

extern "C" {
extern UnkClass_80365AB8::StateFunc lbl_804ADDE8[26];
}

extern "C" void fn_80365AB8(UnkClass_80365AB8* self) {
    (self->*lbl_804ADDE8[self->mState])();
}
