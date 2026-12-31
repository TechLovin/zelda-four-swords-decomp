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
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual s32 unkVirtual_0x3C();

    /* 0x04 */ u8 unk_0x04[0x90 - 0x04];
    /* 0x90 */ u32 unk_0x90;
};

extern "C" {
void* fn_802D6A9C(void);
void fn_802D7F84(void* self, s32 arg1, s32 arg2);
u8 fn_802D800C(void* self, s32 arg1);
}

extern "C" void fn_802E9170(UnkActor* self) {
    if (fn_802D800C(fn_802D6A9C(), (self->unk_0x90 >> 22) & 0x1F)) {
        s32 value = self->unkVirtual_0x3C();
        fn_802D7F84(fn_802D6A9C(), value, 1);
    }
}
#pragma cplusplus reset
