/* Functions from 0x802BED94 to 0x802BEE18, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802BED94 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ f32 unk_0xC;
    /* 0x010 */ f32 unk_0x10;
    /* 0x014 */ u8 unk_0x14[0x60 - 0x14];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x90; /* packed parameters */
    /* 0x094 */ s16 unk_0x94;
    /* 0x096 */ u8 unk_0x96[0xB0 - 0x96];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x230 - 0xB4];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
} UnkStruct_802BED94;

extern const f32 lbl_80540C10;
extern const f32 lbl_80540C1C;
extern const f32 lbl_80540C24;
extern const f32 lbl_80540C28;

void fn_802BED94(UnkStruct_802BED94* self) {
    self->unk_0x240 = (self->unk_0x90 >> 22) & 0x1F;
    self->unk_0x244 = self->unk_0x90 & 0xFFF;
    self->unk_0xB0 = 13;
    self->unk_0x94 = 0;
    self->unk_0x230 = 0;
    self->unk_0xC += lbl_80540C1C;
    self->unk_0x10 += lbl_80540C1C;
    self->unk_0x60 = lbl_80540C24;
    self->unk_0x64 = lbl_80540C24;
    self->unk_0x68 = lbl_80540C28;
    self->unk_0x6C = lbl_80540C28;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = lbl_80540C10;
}
