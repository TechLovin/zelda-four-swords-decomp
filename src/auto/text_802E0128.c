/* Functions from 0x802E0128 to 0x802E0168, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802E0128 {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
} UnkStruct_802E0128;

extern const f32 lbl_8054118C; /* 16.0f */
extern const f32 lbl_80541190;
extern const f32 lbl_80541194;

void fn_802E0128(UnkStruct_802E0128* self) {
    self->unk_0x60 = lbl_80541194;
    self->unk_0x64 = lbl_80541194;
    self->unk_0x68 = lbl_8054118C;
    self->unk_0x6C = lbl_80541190;
    self->unk_0x234 = self->unk_0x90 & 0x3F;
    self->unk_0x238 = -1;
    self->unk_0x23C = lbl_80541190;
    self->unk_0x230 = 0;
}
