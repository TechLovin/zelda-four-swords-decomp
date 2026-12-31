// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct UnkScene {
    /* 0x00000 */ u8 pad_0x00000[0x131F9];
    /* 0x131F9 */ u8 unk_0x131F9;
};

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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg1, s32 arg2);
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ u8 pad_0x004[0x8C];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 pad_0x094[0x1A0];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245;
    /* 0x246 */ u8 unk_0x246;
};

extern "C" {
extern const f32 lbl_8053C1F8; /* 0.0f */

UnkScene* fn_802D6A9C(void);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80104934(UnkActor* self) {
    self->unk_0x238 = self->unk_0x090 & 0xF;
    self->unk_0x234 = (self->unk_0x090 >> 8) & 0xF;
    self->unk_0x240 = lbl_8053C1F8;
    self->unk_0x23C = 0;
    self->unk_0x244 = 0;
    self->unk_0x245 = 0;
    self->unk_0x246 = 0;
    if (self->unk_0x234 == 2) {
        self->unk_0x244 = 1;
    }
    if (fn_802D6A9C()->unk_0x131F9 != 0) {
        self->unkVirtual_0x30(0xFF, 1);
    }
    if (self->unk_0x234 == 2) {
        if (self->unkVirtual_0x34()) {
            self->unk_0x245 = 2;
            self->unk_0x246 = 1;
        } else {
            self->unk_0x246 = 2;
        }
    }
}
#pragma cplusplus reset
