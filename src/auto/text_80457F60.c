/* Functions from 0x80457F60 to 0x80457F80, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80457F60 {
    /* 0x00 */ u8 unk_0x0[0x6D];
    /* 0x6D */ u8 unk_0x6D;
    /* 0x6E */ u8 unk_0x6E[6];
    /* 0x74 */ u8 unk_0x74;
} UnkStruct_80457F60;

void fn_80457F60(UnkStruct_80457F60* self) {
    self->unk_0x74 = 1;
}

void fn_80457F6C(UnkStruct_80457F60* self) {
    self->unk_0x74 = 0;
    self->unk_0x6D = 180;
}

