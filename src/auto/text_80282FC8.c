/* Functions from 0x80282FC8 to 0x80282FE0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80282FC8 {
    /* 0x000 */ u8 unk_0x000[0x400];
    /* 0x400 */ u8 unk_0x400;
    /* 0x401 */ u8 unk_0x401[0x2B];
    /* 0x42C */ u8 unk_0x42C;
    /* 0x42D */ u8 unk_0x42D;
    /* 0x430 */ s32 unk_0x430;
} UnkStruct_80282FC8;

void fn_80282FC8(UnkStruct_80282FC8* self) {
    self->unk_0x42C = 0;
    self->unk_0x430 = 0;
    self->unk_0x42D = 0;
    self->unk_0x400 = 0;
}
