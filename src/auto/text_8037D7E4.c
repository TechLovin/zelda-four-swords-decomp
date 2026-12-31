/* Functions from 0x8037D7E4 to 0x8037D800, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8037D7E4 {
    u8 pad_0x00[0x3C];
    f32 unk_0x3C;
    f32 unk_0x40;
    f32 unk_0x44;
    u8 pad_0x48[0x230 - 0x48];
    s32 unk_0x230;
} UnkStruct_8037D7E4;

extern const f32 lbl_80543090;

void fn_8037D7E4(UnkStruct_8037D7E4* self) {
    self->unk_0x3C = self->unk_0x40 = self->unk_0x44 = lbl_80543090;
    self->unk_0x230 = 2;
}
