/* Functions from 0x802D2F18 to 0x802D2F60, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802D2F18 {
    /* 0x000 */ u8 unk_0x00[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x10];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 unk_0x90[0x1A4 - 0x90];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8[0x230 - 0x1A8];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
} UnkStruct_802D2F18;

extern const f32 lbl_80540F24; /* -16.0f */
extern const f32 lbl_80540F28;
extern const f32 lbl_80540F2C;
extern const f32 lbl_80540F30;

void fn_802D2F18(UnkStruct_802D2F18* self) {
    self->unk_0x60 = lbl_80540F24;
    self->unk_0x64 = lbl_80540F24;
    self->unk_0x68 = lbl_80540F28;
    self->unk_0x6C = lbl_80540F28;
    self->unk_0x1A4 = 1;
    self->unk_0x230 = 0;
    self->unk_0x80 = lbl_80540F2C;
    self->unk_0x84 = lbl_80540F2C;
    self->unk_0x88 = lbl_80540F30;
    self->unk_0x8C = lbl_80540F30;
    self->unk_0x234 = 0;
}
