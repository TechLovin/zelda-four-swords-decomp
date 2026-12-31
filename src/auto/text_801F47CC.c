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
    /* 0x3C */ virtual int unkVirtual_0x3C();
};

extern "C" void* fn_802D6A9C(void);
extern "C" void fn_802D8050(void* self, s32 index, u8 set, u8 value);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801F47CC(UnkActor* self, u8 value, u8 set) {
    if (self->unkVirtual_0x3C() != 0) {
        int index = self->unkVirtual_0x3C();
        fn_802D8050(fn_802D6A9C(), index, set, value);
    }
}
#pragma cplusplus reset
