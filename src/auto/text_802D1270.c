/* Functions from 0x802D1270 to 0x802D12B8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802D1270 {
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
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 unk_0x235;
} UnkStruct_802D1270;

extern const f32 lbl_80540EB8;
extern const f32 lbl_80540EBC;
extern const f32 lbl_80540EC0;
extern const f32 lbl_80540EC4;

void fn_802D1270(UnkStruct_802D1270* self) {
    self->unk_0x60 = lbl_80540EB8;
    self->unk_0x64 = lbl_80540EB8;
    self->unk_0x68 = lbl_80540EBC;
    self->unk_0x6C = lbl_80540EBC;
    self->unk_0x80 = lbl_80540EC0;
    self->unk_0x84 = lbl_80540EC0;
    self->unk_0x88 = lbl_80540EC4;
    self->unk_0x8C = lbl_80540EC4;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0xFF;
    self->unk_0x235 = 0;
}
