// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkActor {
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
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0x60 - 0x4];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 unk_0x235;
    /* 0x236 */ u8 unk_0x236;
    /* 0x237 */ u8 unk_0x237[0x239 - 0x237];
    /* 0x239 */ u8 unk_0x239;
    /* 0x23A */ u8 unk_0x23A[0x23C - 0x23A];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x248 - 0x244];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x260 - 0x24C];
    /* 0x260 */ s32 unk_0x260;
};

extern "C" {
extern const f32 lbl_8053C134; /* -8.0f */
extern const f32 lbl_8053C138; /* 8.0f */

void fn_801005C4(UnkActor* self);
}

static inline void setState(UnkActor* self, s32 state) {
    self->unk_0x230 = state;
    self->unk_0x248 = 0;
}

void fn_801005C4(UnkActor* self) {
    self->unk_0x060 = lbl_8053C134;
    self->unk_0x064 = lbl_8053C134;
    self->unk_0x068 = lbl_8053C138;
    self->unk_0x06C = lbl_8053C138;
    self->unk_0x235 = 2;
    self->unk_0x23C = 0;
    self->unk_0x234 = 0;
    self->unk_0x240 = -1;
    self->unk_0x236 = 0;
    self->unk_0x239 = (self->unk_0x090 >> 22) & 0x1F;
    setState(self, 0);
    self->unk_0x260 = 600;

    if (self->unkVirtual_0x34()) {
        setState(self, 8);
    } else {
        setState(self, 0);
    }
}
