/* Functions from 0x801C11F0 to 0x801C1224, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801C11F0 {
    /* 0x0 */ u16 unk_0x0;
    /* 0x2 */ u16 unk_0x2;
    /* 0x4 */ u8 unk_0x4[0x8];
    /* 0xC */ s32 unk_0xC;
} UnkStruct_801C11F0;

BOOL fn_801C11F0(UnkStruct_801C11F0* self) {
    BOOL result = FALSE;

    if (self->unk_0xC > 1 && self->unk_0xC != self->unk_0x2 && (self->unk_0x0 & 6)) {
        result = TRUE;
    }
    return result;
}
