// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801E96F8 {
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
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x4];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x09C[0x14];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x54];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x124];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x10];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x50];
    /* 0x2AC */ u8 unk_0x2AC;
} UnkActor_801E96F8;

extern const f32 lbl_8053F5FC;
extern const f32 lbl_8053F600;
extern const f32 lbl_8053F648;
extern const f32 lbl_8053F650;

void fn_801D0ED0(UnkActor_801E96F8* self);

void fn_801E96F8(UnkActor_801E96F8* self) {
    fn_801D0ED0(self);
    self->unk_0x2AC = self->unk_0x90;
    self->unk_0x60 = -lbl_8053F650;
    self->unk_0x64 = -lbl_8053F650;
    self->unk_0x68 = lbl_8053F650;
    self->unk_0x6C = lbl_8053F650;
    self->unk_0x70 = lbl_8053F600;
    self->unk_0x74 = lbl_8053F600;
    self->unk_0x78 = lbl_8053F648;
    self->unk_0x7C = lbl_8053F648;
    self->unk_0x80 = lbl_8053F600;
    self->unk_0x84 = lbl_8053F600;
    self->unk_0x88 = lbl_8053F648;
    self->unk_0x8C = lbl_8053F648;
    self->unk_0xB0 = 0;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x280;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053F5FC;
    self->unk_0x258 = lbl_8053F5FC;
}
