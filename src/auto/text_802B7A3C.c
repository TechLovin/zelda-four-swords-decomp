/* Functions from 0x802B7A3C to 0x802B7A54, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802B7A3C {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
} UnkStruct_802B7A3C;

void fn_802B7A3C(UnkStruct_802B7A3C* self) {
    self->unk_0x230 = 0;
    self->unk_0x234 = self->unk_0x90 & 0x1F;
}
