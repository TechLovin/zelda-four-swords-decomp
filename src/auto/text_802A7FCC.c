/* Functions from 0x802A7FCC to 0x802A7FFC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802A7FCC {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x230 - 0x70];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
} UnkStruct_802A7FCC;

extern const f32 lbl_80540834;
extern const f32 lbl_80540838;

void fn_802A7FCC(UnkStruct_802A7FCC* self) {
    self->unk_0x60 = lbl_80540834;
    self->unk_0x64 = lbl_80540834;
    self->unk_0x68 = lbl_80540838;
    self->unk_0x6C = lbl_80540838;
    self->unk_0x238 = 0;
    self->unk_0x230 = 0;
    self->unk_0x234 = 20;
}
