/* Functions from 0x8034A800 to 0x8034A81C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkClass_8034A800 {
    /* 0x000 */ u8 unk_0x0[0x108];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
} UnkClass_8034A800;

void fn_8034A800(UnkClass_8034A800* self) {
    self->unk_0x108 = 10000;
    self->unk_0x234 = 0;
    self->unk_0x230 = 2;
}
