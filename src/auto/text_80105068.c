// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkClass_80105068 {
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
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ u8 pad_0x004[0x8C];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 pad_0x094[0x19C];
    /* 0x230 */ s32 unk_0x230[4];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s16 unk_0x248;
    /* 0x24A */ s16 unk_0x24A;
    /* 0x24C */ u8 unk_0x24C;
    /* 0x24D */ u8 unk_0x24D;
    /* 0x24E */ u8 unk_0x24E;
    /* 0x24F */ u8 unk_0x24F;
};

extern "C" {
extern const s32 lbl_80463EE0[4];
}

extern "C" void fn_80105068(UnkClass_80105068* self) {
    for (int i = 0; i < 4; i++) {
        self->unk_0x230[i] = (self->unk_0x090 >> lbl_80463EE0[i]) & 0x1F;
    }
    self->unk_0x240 = self->unk_0x090 & 0xF;
    self->unk_0x244 = self->unk_0x090 & 0x10;
    self->unk_0x24C = 0;
    self->unk_0x24D = 0;
    self->unk_0x24F = 0;
    self->unk_0x24A = 0;
    self->unk_0x248 = 0;
    if (self->unk_0x244 != 0 && self->unkVirtual_0x34()) {
        self->unk_0x24E = 1;
    }
}
