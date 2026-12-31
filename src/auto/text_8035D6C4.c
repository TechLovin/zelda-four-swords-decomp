/* Functions from 0x8035D6C4 to 0x8035D6F4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8035D6C4 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ s32 unk_0x244;
} UnkStruct_8035D6C4;

void fn_8035D6C4(UnkStruct_8035D6C4* self) {
    if (self->unk_0x238 != 0) {
        self->unk_0x234 = 0x400;
        self->unk_0x230 = 1;
        self->unk_0x244 = 0x38;
        self->unk_0x238 = 4;
    }
}
