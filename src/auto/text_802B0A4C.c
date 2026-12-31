/* Functions from 0x802B0A4C to 0x802B0AB4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802B0A4C {
    /* 0x000 */ u8 unk_0x0[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x90; /* packed parameters */
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
} UnkStruct_802B0A4C;

extern const f32 lbl_80540990;
extern const f32 lbl_805409A0;
extern const f32 lbl_805409A4;

void fn_802B0A4C(UnkStruct_802B0A4C* self) {
    self->unk_0x248 = (self->unk_0x90 >> 22) & 0x1F;
    self->unk_0x24C = (self->unk_0x90 >> 17) & 0x1F;
    self->unk_0x250 = (self->unk_0x90 >> 12) & 0x1F;
    self->unk_0x60 = lbl_805409A0;
    self->unk_0x64 = lbl_805409A0;
    self->unk_0x68 = lbl_805409A4;
    self->unk_0x6C = lbl_805409A4;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x230 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = lbl_80540990;
}
