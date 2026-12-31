// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801E3320 {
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
    /* 0x090 */ u8 unk_0x090[0x20];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x54];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x124];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x10];
    /* 0x244 */ s32 unk_0x244;
} UnkActor_801E3320;

extern const f32 lbl_8053F508;
extern const f32 lbl_8053F50C;

void fn_801D0ED0(UnkActor_801E3320* self);

void fn_801E3320(UnkActor_801E3320* self) {
    fn_801D0ED0(self);
    self->unk_0x60 = lbl_8053F508;
    self->unk_0x64 = lbl_8053F508;
    self->unk_0x68 = lbl_8053F50C;
    self->unk_0x6C = lbl_8053F50C;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
    self->unk_0x80 = lbl_8053F508;
    self->unk_0x84 = lbl_8053F508;
    self->unk_0x88 = lbl_8053F50C;
    self->unk_0x8C = lbl_8053F50C;
    self->unk_0xB0 = 0;
    self->unk_0x230 |= 0x380;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
}
