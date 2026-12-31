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
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C(s32 arg0);

    /* 0x004 */ u8 unk_0x4[0x8C];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x2B0];
    /* 0x344 */ s32 unk_0x344;
};

// List of actors' unk_0x198 values, filled by fn_80131EC0.
struct UnkObject_804BE514 {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ void* mEntries[2];
}; // size 0xC

extern "C" void fn_80124448(UnkActor* self);
extern "C" UnkObject_804BE514* fn_80131F0C(void);
extern "C" void fn_80131EC0(UnkObject_804BE514* self, UnkActor* actor);

extern "C" void fn_801210A0(UnkActor* self) {
    fn_80124448(self);
    if ((self->unk_0x90 >> 2) & 1) {
        self->unk_0x344 = (self->unk_0x90 >> 3) & 0xF;
        fn_80131EC0(fn_80131F0C(), self);
        self->unkVirtual_0x6C(7);
    }
}
#pragma cplusplus reset
