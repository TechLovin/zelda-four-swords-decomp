/* Functions from 0x80354B2C to 0x80354B40, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80354B2C {
    /* 0x000 */ u8 unk_0x0[0x14];
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 unk_0x18[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230;
} UnkStruct_80354B2C;

extern const f32 lbl_80542788; /* 0.0f */

void fn_80354B2C(UnkStruct_80354B2C* self) {
    self->unk_0x230 = 0;
    self->unk_0x14 = lbl_80542788;
}
