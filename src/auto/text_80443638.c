// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class Manager8044368C {
public:
    typedef void (Manager8044368C::*StateFunc)();
};

class UnkClass_80443638 {
public:
    bool isActive() const { return mState != 3; }

    /* 0x00 */ u8 unk_0x00[0x15];
    /* 0x15 */ u8 mState;
};

extern "C" {
extern Manager8044368C::StateFunc lbl_804B1AC4[3];
extern Manager8044368C* lbl_8053AEF0; /* the only instance */
}

extern "C" void fn_80443638(UnkClass_80443638* self) {
    BOOL active = self->mState != 3;
    if (active) {
        (lbl_8053AEF0->*lbl_804B1AC4[self->mState])();
    }
}
