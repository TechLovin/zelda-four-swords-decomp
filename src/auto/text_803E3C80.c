/* Functions from 0x803E3C80 to 0x803E3CB0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_803E3C80 {
    /* 0x000 */ u8 unk_0x0[0x1D4];
    /* 0x1D4 */ s32 unk_0x1D4;
    /* 0x1D8 */ s32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x78];
    /* 0x254 */ s16 unk_0x254;
} UnkStruct_803E3C80;

void fn_803E3C80(UnkStruct_803E3C80* self) {
    self->unk_0x1D8 = self->unk_0x1D4;
    self->unk_0x1D4 = 7;
}

void fn_803E3C94(UnkStruct_803E3C80* self) {
    self->unk_0x254 = 0;
    self->unk_0x1D8 = self->unk_0x1D4;
    self->unk_0x1D4 = 6;
}

