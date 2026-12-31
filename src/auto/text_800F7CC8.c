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

    /* 0x004 */ u8 pad_0x004[0x10];
    /* 0x014 */ f32 unk_0x014;
    /* 0x018 */ u8 pad_0x018[0x48];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 pad_0x070[0x10];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 pad_0x094[0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 unk_0x235;
    /* 0x236 */ u8 pad_0x236[0x2];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C;
    /* 0x23D */ u8 pad_0x23D[0x3];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 pad_0x248[0x4];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 pad_0x250[0x10];
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
};

extern "C" {
extern const f32 lbl_8053BF48;
extern const f32 lbl_8053BF68;
extern const f32 lbl_8053BF98;
extern const f32 lbl_8053BF9C;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800F7CC8(UnkActor* self) {
    self->unk_0x060 = lbl_8053BF98;
    self->unk_0x064 = lbl_8053BF98;
    self->unk_0x068 = lbl_8053BF68;
    self->unk_0x06C = lbl_8053BF68;
    self->unk_0x080 = lbl_8053BF98;
    self->unk_0x084 = lbl_8053BF98;
    self->unk_0x088 = lbl_8053BF68;
    self->unk_0x08C = lbl_8053BF68;
    self->unk_0x235 = 0;
    self->unk_0x240 = 0;
    self->unk_0x230 = 0;
    self->unk_0x244 = 0;
    self->unk_0x234 = self->unk_0x090 & 0xF;
    self->unk_0x23C = 1;
    self->unk_0x238 = 0;
    self->unk_0x260 = self->unk_0x264 = lbl_8053BF48;
    if (self->unk_0x090 & 0x100) {
        self->unk_0x230 = 1;
    }
    if (self->unkVirtual_0x3C() != 0) {
        self->unk_0x230 = 4;
    }
    if (self->unk_0x090 & 0x400) {
        self->unk_0x23C = 0;
        self->unk_0x014 = lbl_8053BF9C;
    }
    self->unk_0x24C = 0;
}
#pragma cplusplus reset
