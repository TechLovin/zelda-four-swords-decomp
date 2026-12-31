// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkClass_8043D644 {
public:
    typedef void (UnkClass_8043D644::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x10B];
    /* 0x10B */ u8 mState;
};

extern "C" {
extern UnkClass_8043D644::StateFunc lbl_804B18D0[4];
}

extern "C" void fn_8043D644(UnkClass_8043D644* self) {
    (self->*lbl_804B18D0[self->mState])();
}

#pragma exceptions reset
#pragma cplusplus reset
