// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkActor {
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

    /* 0x004 */ u8 unk_0x4[0x22C];
    /* 0x230 */ s32 mState;
};

extern "C" {
void* fn_802D6A9C(void);
u8 fn_802DCD0C(void* scene);
void fn_8022ADE4(void);
void fn_8022ADCC(void);
void fn_801F3668(UnkActor* self);
void fn_80347EF4(UnkActor* self);
}

void fn_80347EF4(UnkActor* self) {
    switch (self->mState) {
    case 0:
        if (!fn_802DCD0C(fn_802D6A9C())) {
            fn_8022ADE4();
            self->mState = 1;
        }
        break;
    case 1:
        fn_8022ADE4();
        if (self->unkVirtual_0x34() == 1) {
            fn_8022ADCC();
            fn_801F3668(self);
        }
        break;
    }
}
