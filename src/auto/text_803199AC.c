// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkClass_803199AC {
public:
    virtual void vfunc_0x08();
    virtual void vfunc_0x0C();
    virtual void vfunc_0x10();
    virtual void vfunc_0x14();
    virtual void vfunc_0x18();
    virtual void vfunc_0x1C();
    virtual void vfunc_0x20();
    virtual void vfunc_0x24();
    virtual void vfunc_0x28();
    virtual void vfunc_0x2C();
    virtual void vfunc_0x30();
    virtual u8 vfunc_0x34();

    /* 0x004 */ u8 unk_0x004[0x238 - 0x004];
    /* 0x238 */ u32 mState;
    /* 0x23C */ u8 unk_0x23C[0x240 - 0x23C];
    /* 0x240 */ u32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x270 - 0x244];
    /* 0x270 */ u8 unk_0x270;
};

typedef void (UnkClass_803199AC::*StateFunc)();

extern "C" StateFunc lbl_804AAED4[9];

extern "C" void fn_803199AC(UnkClass_803199AC* self) {
    if (self->unk_0x240 != 0) {
        u8 result = self->vfunc_0x34();
        if ((self->unk_0x240 == 1 && result == 1) || (self->unk_0x240 == 2 && result == 0)) {
            self->unk_0x270 = 0;
        } else {
            self->unk_0x270 = 1;
        }
    }
    if (self->unk_0x270 == 1) {
        (self->*lbl_804AAED4[self->mState])();
    }
}
