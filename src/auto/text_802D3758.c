/* Functions from 0x802D3758 to 0x802D3794, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802D3758 {
    u8 pad_0x0[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    u8 pad_0x70[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    u8 pad_0x90[0x230 - 0x90];
    /* 0x230 */ s32 unk_0x230;
} UnkStruct_802D3758;

extern const f32 lbl_80540F44;
extern const f32 lbl_80540F48;
extern const f32 lbl_80540F4C;
extern const f32 lbl_80540F50;

void fn_802D3758(UnkStruct_802D3758* self) {
    self->unk_0x60 = lbl_80540F44;
    self->unk_0x64 = lbl_80540F44;
    self->unk_0x68 = lbl_80540F48;
    self->unk_0x6C = lbl_80540F48;
    self->unk_0x80 = lbl_80540F4C;
    self->unk_0x84 = lbl_80540F4C;
    self->unk_0x88 = lbl_80540F50;
    self->unk_0x8C = lbl_80540F50;
    self->unk_0x230 = 0;
}
