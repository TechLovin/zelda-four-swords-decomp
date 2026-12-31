// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkActor_802EC7A0 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0x11C - 0x4];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mDuration;
    /* 0x238 */ s32 mTimer;
};

struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;

    u8 requestUnk7F5() {
        u8 accepted = FALSE;
        if (unk_0x7F4 == 0) {
            accepted = TRUE;
            unk_0x7F5 = TRUE;
        }
        return accepted;
    }
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
}

extern "C" void fn_802EC7A0(UnkActor_802EC7A0* self) {
    switch (self->mState) {
    case 0:
        if (self->unkVirtual_0x34()) {
            lbl_8053AB10->unk_0x24->requestUnk7F5();
            if (lbl_8053AB10->unk_0x24->requestUnk7F5() == TRUE) {
                self->mState = 1;
                self->mTimer = self->mDuration;
            }
        }
        break;
    case 1:
        lbl_8053AB10->unk_0x24->requestUnk7F5();
        self->mTimer--;
        if (self->mTimer == 0) {
            self->unk_0x11C = 0;
        }
        break;
    }
}
