// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801D0ED0 {
    /* 0x000 */ u8 pad_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 pad_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 pad_0x090[0x98 - 0x90];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 pad_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 pad_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 pad_0x10C[0x244 - 0x10C];
    /* 0x244 */ s32 unk_0x244;
} UnkActor_801D0ED0;

extern const f32 lbl_8053EFDC; /* 8.0f */
extern const f32 lbl_8053F010; /* -8.0f */

s32 fn_801CD664(s32 max); /* random integer in [0, max) */

void fn_801D0ED0(UnkActor_801D0ED0* self) {
    self->unk_0x60 = lbl_8053F010;
    self->unk_0x64 = lbl_8053F010;
    self->unk_0x68 = lbl_8053EFDC;
    self->unk_0x6C = lbl_8053EFDC;
    self->unk_0x80 = lbl_8053F010;
    self->unk_0x84 = lbl_8053F010;
    self->unk_0x88 = lbl_8053EFDC;
    self->unk_0x8C = lbl_8053EFDC;
    self->unk_0xB0 = 0x11101;
    self->unk_0x98 = fn_801CD664(4);
    self->unk_0x244 = self->unk_0x108;
}
