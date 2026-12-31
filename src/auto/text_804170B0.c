// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkClass_8053AE00 {
public:
    typedef void (UnkClass_8053AE00::*StateFunc)();
};

typedef struct UnkStruct_804170B0 {
    /* 0x000 */ u8 unk_0x000[0x109];
    /* 0x109 */ u8 mState;
} UnkStruct_804170B0;

extern "C" {
extern UnkClass_8053AE00* lbl_8053AE00;
extern UnkClass_8053AE00::StateFunc lbl_804B1354[3];
}

#pragma exceptions reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma exceptions on
extern "C" void fn_804170B0(UnkStruct_804170B0* self) {
    (lbl_8053AE00->*lbl_804B1354[self->mState])();
}
#pragma exceptions reset
#pragma cplusplus reset
