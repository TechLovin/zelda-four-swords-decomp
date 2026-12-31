// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

class UnkClass_802E0864 {
public:
    /* 0x08 */ virtual void unk_0x08();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void unk_0x10();
    /* 0x14 */ virtual void unk_0x14();
};

extern "C" void fn_802E0864(UnkClass_802E0864* obj) {
    obj->unk_0x14();
}
