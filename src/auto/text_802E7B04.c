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
    /* 0x094 */ u8 unk_0x094[0x16C - 0x94];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x230 - 0x170];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
};

extern "C" void* fn_802D6A9C(void);
extern "C" u8 fn_802D7544(void* self, s32 index);

extern "C" void fn_802E7B04(UnkActor* self) {
    self->unk_0x230 = self->unk_0x090 & 0xFFF;
    self->unk_0x234 = (self->unk_0x090 >> 12) & 0xFFF;
    self->unk_0x238 = (self->unk_0x090 >> 24) & 1;
    self->unk_0x23C = (self->unk_0x090 >> 25) & 1;
    if (fn_802D7544(fn_802D6A9C(), self->unk_0x16C)) {
        self->unk_0x238 = self->unk_0x23C = 0;
    }
    self->unkVirtual_0x14();
}
#pragma cplusplus reset
