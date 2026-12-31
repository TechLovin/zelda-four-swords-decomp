/* Functions from 0x803F32E8 to 0x803F3324, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_803F32E8 {
    /* 0x000 */ u8 pad_0x0[0x1C4];
    /* 0x1C4 */ s32 unk_0x1C4;
    /* 0x1C8 */ s32 unk_0x1C8;
    /* 0x1CC */ u8 pad_0x1CC[0x4];
    /* 0x1D0 */ s32 unk_0x1D0;
    /* 0x1D4 */ u8 pad_0x1D4[0x3C];
    /* 0x210 */ s32 unk_0x210;
    /* 0x214 */ u8 pad_0x214[0x2C];
    /* 0x240 */ s16 unk_0x240;
} UnkStruct_803F32E8;

void fn_803F32E8(UnkStruct_803F32E8* self) {
    self->unk_0x210 = 0;
    self->unk_0x240 = 0;
    self->unk_0x1D0 = 5;
    self->unk_0x1C8 = self->unk_0x1C4;
    self->unk_0x1C4 = 2;
}

void fn_803F3310(UnkStruct_803F32E8* self) {
    self->unk_0x1C8 = self->unk_0x1C4;
    self->unk_0x1C4 = 1;
}

