// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

class UnkObject {
public:
    /* 0x00 */ u8 unk_0x00[0x8];

    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();

    /* 0x0C */ u8 unk_0x0C[0x25];
    /* 0x31 */ u8 unk_0x31;
};

extern "C" void fn_80456120(UnkObject* self) {
    self->unk_0x31 = 0;
    self->unkVirtual_0x0C();
}

#pragma cplusplus reset
