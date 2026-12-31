/* Functions from 0x803E4308 to 0x803E4344, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_803E4308 {
    /* 0x000 */ u8 pad_0x0[0x1D4];
    /* 0x1D4 */ s32 unk_0x1D4;
    /* 0x1D8 */ s32 unk_0x1D8;
    /* 0x1DC */ u8 pad_0x1DC[0x4];
    /* 0x1E0 */ s32 unk_0x1E0;
    /* 0x1E4 */ u8 pad_0x1E4[0x3C];
    /* 0x220 */ s32 unk_0x220;
    /* 0x224 */ u8 pad_0x224[0x30];
    /* 0x254 */ s16 unk_0x254;
} UnkStruct_803E4308;

void fn_803E4308(UnkStruct_803E4308* self) {
    self->unk_0x220 = 0;
    self->unk_0x254 = 0;
    self->unk_0x1E0 = 5;
    self->unk_0x1D8 = self->unk_0x1D4;
    self->unk_0x1D4 = 4;
}

void fn_803E4330(UnkStruct_803E4308* self) {
    self->unk_0x1D8 = self->unk_0x1D4;
    self->unk_0x1D4 = 3;
}

