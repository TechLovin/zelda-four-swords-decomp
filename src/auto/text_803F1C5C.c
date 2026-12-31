/* Functions from 0x803F1C5C to 0x803F1C70, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_803F1C5C {
    /* 0x000 */ u8 unk_0x0[0x1C4];
    /* 0x1C4 */ s32 unk_0x1C4;
    /* 0x1C8 */ s32 unk_0x1C8;
} UnkStruct_803F1C5C;

void fn_803F1C5C(UnkStruct_803F1C5C* self) {
    self->unk_0x1C8 = self->unk_0x1C4;
    self->unk_0x1C4 = 11;
}
