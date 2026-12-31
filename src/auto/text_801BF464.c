// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801BF464 {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 unk_0x090[0x8];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x09C[0x14];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x54];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x8];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x7C];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x9B];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x10];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x4];
    /* 0x24C */ s32 unk_0x24C;
} UnkActor_801BF464;

extern const f32 lbl_8053ED00;
extern const f32 lbl_8053ED18;
extern const f32 lbl_8053ED1C;
extern const f32 lbl_8053ED20;

void fn_801D0ED0(UnkActor_801BF464* self);

void fn_801BF464(UnkActor_801BF464* self) {
    fn_801D0ED0(self);
    self->unk_0x60 = lbl_8053ED18;
    self->unk_0x64 = lbl_8053ED18;
    self->unk_0x68 = lbl_8053ED1C;
    self->unk_0x6C = lbl_8053ED1C;
    self->unk_0x70 = lbl_8053ED00;
    self->unk_0x74 = lbl_8053ED00;
    self->unk_0x78 = lbl_8053ED20;
    self->unk_0x7C = lbl_8053ED20;
    self->unk_0x80 = lbl_8053ED20;
    self->unk_0x84 = lbl_8053ED20;
    self->unk_0x88 = lbl_8053ED00;
    self->unk_0x8C = lbl_8053ED00;
    self->unk_0xB0 = 0;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x280;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x194 = 1;
    self->unk_0x114 = 2;
    self->unk_0x24C = 0;
}
