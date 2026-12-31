// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

struct UnkVec3_803261B0 {
    f32 x, y, z;
};

class UnkActor_803261B0 {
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
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();

    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ UnkVec3_803261B0 mPos;
    /* 0x018 */ u8 unk_0x18[0x218];
    /* 0x230 */ s32 unk_0x230;
};

extern "C" {
extern void* lbl_8053AC98;
s32 fn_8029EDB8(void* arg0, UnkVec3_803261B0* pos, s32 arg2, s32 arg3, UnkVec3_803261B0* outPos);
}

extern "C" void fn_803261B0(UnkActor_803261B0* self) {
    UnkVec3_803261B0 outPos;

    self->unkVirtual_0x54();
    fn_8029EDB8(lbl_8053AC98, &self->mPos, 0, self->unk_0x4, &outPos);
    self->unk_0x230 = 3;
}

#pragma cplusplus reset
