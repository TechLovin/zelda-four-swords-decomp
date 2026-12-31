/* Functions from 0x803E45FC to 0x803E462C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_803E45FC {
    /* 0x000 */ u8 pad_0x0[0x1D4];
    /* 0x1D4 */ s32 unk_0x1D4;
    /* 0x1D8 */ s32 unk_0x1D8;
    /* 0x1DC */ u8 pad_0x1DC[0x1E0 - 0x1DC];
    /* 0x1E0 */ s32 unk_0x1E0;
    /* 0x1E4 */ u8 pad_0x1E4[0x254 - 0x1E4];
    /* 0x254 */ s16 unk_0x254;
} UnkStruct_803E45FC;

void fn_803E45FC(UnkStruct_803E45FC* self) {
    self->unk_0x1D8 = self->unk_0x1D4;
    self->unk_0x1D4 = 1;
}

void fn_803E4610(UnkStruct_803E45FC* self) {
    self->unk_0x1E0 = 0;
    self->unk_0x254 = 0;
    self->unk_0x1D8 = self->unk_0x1D4;
    self->unk_0x1D4 = 0;
}

