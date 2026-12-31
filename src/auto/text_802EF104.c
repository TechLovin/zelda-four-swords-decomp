// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkActor_802EF104 {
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

    /* 0x004 */ u8 unk_0x004[0x230 - 0x4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mDuration;
    /* 0x23C */ s32 mTimer;
};

struct UnkStruct_8053AB10_20 {
    /* 0x000 */ u8 unk_0x000[0x216];
    /* 0x216 */ u8 unk_0x216;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
}

extern "C" void fn_802EF104(UnkActor_802EF104* self) {
    switch (self->mState) {
    case 0:
        if (self->unk_0x234 == 0x1F && self->unkVirtual_0x34()) {
            self->mState = 1;
            self->mTimer = self->mDuration;
        }
        break;
    case 1:
        if (self->mTimer != 0) {
            lbl_8053AB10->unk_0x20->unk_0x216 = 1;
            self->mTimer--;
        } else {
            self->mState = 0;
        }
        break;
    }
}
