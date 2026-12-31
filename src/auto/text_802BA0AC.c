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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);
};

struct UnkStruct_802D6A9C {
    /* 0x00000 */ u8 unk_0x0[0x131DE];
    /* 0x131DE */ u8 unk_0x131DE;
};

extern "C" {
UnkStruct_802D6A9C* fn_802D6A9C(void);
void fn_801F3668(UnkActor* self);
}

extern "C" void fn_802BA0AC(UnkActor* self) {
    if (fn_802D6A9C()->unk_0x131DE != 0) {
        self->unkVirtual_0x30(0xFF, 1);
        fn_801F3668(self);
    }
}
#pragma cplusplus reset
