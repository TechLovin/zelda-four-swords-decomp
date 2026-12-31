/* Functions from 0x80146890 to 0x801468AC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80146890 {
    /* 0x000 */ u8 pad_0x0[0x3C];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 pad_0x48[0x230 - 0x48];
    /* 0x230 */ s32 unk_0x230;
} UnkStruct_80146890;

extern const f32 lbl_8053D050;

void fn_80146890(UnkStruct_80146890* self) {
    self->unk_0x3C = self->unk_0x40 = self->unk_0x44 = lbl_8053D050;
    self->unk_0x230 = 4;
}
