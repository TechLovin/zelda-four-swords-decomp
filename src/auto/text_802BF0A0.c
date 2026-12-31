// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkActor {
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

    /* 0x004 */ u8 unk_0x4[0x8C];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x88];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x113];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mType;
};

extern "C" {
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801F3668(UnkActor* actor);
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 arg1, u8 arg2, u8 arg3);

extern const s32 lbl_8046D460[4]; /* shifts of the four 5-bit flag ids in mParams */
}

extern "C" void fn_802BF0A0(UnkActor* self) {
    switch (self->mState) {
    case 0:
        if (self->mParams >> 27 == 0 || self->unkVirtual_0x34() == 1) {
            s32 index = fn_801CD664(100) & 3;
            s32 flag = (self->mParams >> lbl_8046D460[index]) & 0x1F;

            fn_802D8050(fn_802D6A9C(), flag, 1, 0xFF);
            if (self->mType == 0) {
                fn_801F3668(self);
            } else if (self->mType == 1) {
                self->mState = 1;
            } else if (self->mType == 2) {
                self->unk_0x11C = 0;
            }
        }
        break;
    case 1:
        if (self->unkVirtual_0x34() == 0) {
            self->mState = 0;
        }
        break;
    }
}
#pragma cplusplus reset
