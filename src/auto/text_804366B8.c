// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkClass_804366B8 {
public:
    typedef void (UnkClass_804366B8::*StateFunc)();

    bool isFinished() const { return mState == 2; }

    /* 0x00 */ u8 unk_0x00[0x6B];
    /* 0x6B */ u8 mState;
};

extern "C" {
extern UnkClass_804366B8::StateFunc lbl_804B1690[2];
}

extern "C" bool fn_804366B8(UnkClass_804366B8* self) {
    (self->*lbl_804B1690[self->mState])();
    u8 state = self->mState;
    return state == 2;
}

#pragma exceptions reset
#pragma cplusplus reset
