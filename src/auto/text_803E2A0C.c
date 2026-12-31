/* Functions from 0x803E2A0C to 0x803E2A20, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_803E2A0C {
    /* 0x000 */ u8 unk_0x0[0x1D4];
    /* 0x1D4 */ s32 unk_0x1D4;
    /* 0x1D8 */ s32 unk_0x1D8;
} UnkStruct_803E2A0C;

void fn_803E2A0C(UnkStruct_803E2A0C* self) {
    self->unk_0x1D8 = self->unk_0x1D4;
    self->unk_0x1D4 = 13;
}
