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

    /* 0x004 */ u8 unk_0x004[0x90 - 0x4];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C;
};

extern "C" void* fn_802D6A9C(void);
extern "C" u8 fn_802D800C(void* self, s32 arg1);

extern "C" void fn_802E1DCC(UnkActor* self) {
    self->unk_0x234 = self->unk_0x090 & 0x1F;
    self->unk_0x238 = (self->unk_0x090 >> 22) & 0x1F;
    if (fn_802D800C(fn_802D6A9C(), self->unk_0x238)) {
        self->unk_0x23C = 1;
    } else {
        self->unk_0x23C = 0;
    }
    self->unk_0x230 = 0;
    self->unkVirtual_0x14();
}
#pragma cplusplus reset
