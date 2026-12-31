/* Functions from 0x803F2B48 to 0x803F2B78, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_803F2B48 {
    /* 0x000 */ u8 unk_0x0[0x1C4];
    /* 0x1C4 */ s32 unk_0x1C4;
    /* 0x1C8 */ s32 unk_0x1C8;
    /* 0x1CC */ u8 unk_0x1CC[0x240 - 0x1CC];
    /* 0x240 */ s16 unk_0x240;
} UnkStruct_803F2B48;

void fn_803F2B48(UnkStruct_803F2B48* self) {
    self->unk_0x1C8 = self->unk_0x1C4;
    self->unk_0x1C4 = 5;
}

void fn_803F2B5C(UnkStruct_803F2B48* self) {
    self->unk_0x240 = 0;
    self->unk_0x1C8 = self->unk_0x1C4;
    self->unk_0x1C4 = 4;
}

