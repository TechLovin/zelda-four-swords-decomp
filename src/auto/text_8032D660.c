// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

class UnkActor_8032D660 {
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

    /* 0x004 */ u8 unk_0x4[0x90];
    /* 0x094 */ u16 unk_0x94;
    /* 0x096 */ u8 unk_0x96[0x1EA];
    /* 0x280 */ u8 unk_0x280;
};

extern "C" void fn_8032D660(UnkActor_8032D660* self) {
    if ((self->unk_0x94 == 0x19 || self->unk_0x94 == 0x1A) && self->unkVirtual_0x34()) {
        self->unk_0x280 = 0;
    }
}

#pragma cplusplus reset
