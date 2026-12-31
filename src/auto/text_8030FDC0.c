/* Functions from 0x8030FDC0 to 0x8030FDD8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8030FDC0 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x24];
    /* 0x25C */ s32 unk_0x25C;
} UnkStruct_8030FDC0;

void fn_8030FDC0(UnkStruct_8030FDC0* self, s32 arg1) {
    self->unk_0x25C = arg1;
    self->unk_0x234 = 60;
    self->unk_0x230 = 6;
}
