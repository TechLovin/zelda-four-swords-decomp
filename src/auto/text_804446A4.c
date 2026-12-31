// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkClass_804446A4 {
public:
    typedef void (UnkClass_804446A4::*StateFunc)();

    /* 0x00 */ u8 unk_0x00[0x4D];
    /* 0x4D */ u8 mState;
};

extern "C" {
extern UnkClass_804446A4::StateFunc lbl_804B1B30[4];
}

extern "C" BOOL fn_804446A4(UnkClass_804446A4* self) {
    if (self->mState != 4) {
        (self->*lbl_804B1B30[self->mState])();
        return FALSE;
    }
    return TRUE;
}
