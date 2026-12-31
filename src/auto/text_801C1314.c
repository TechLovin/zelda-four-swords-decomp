/* Functions from 0x801C1314 to 0x801C1374, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801C1314 {
    /* 0x00 */ u16 unk_0x0; // flags
    /* 0x02 */ u16 unk_0x2;
    /* 0x04 */ u16 unk_0x4;
    /* 0x06 */ u16 unk_0x6;
    /* 0x08 */ u16 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ u8 unk_0x10[0x40];
    /* 0x50 */ s32 unk_0x50;
} UnkStruct_801C1314;

BOOL fn_801C1314(UnkStruct_801C1314* self) {
    BOOL result = FALSE;

    if (self->unk_0x50 >= 0 && !(self->unk_0x0 & 0x40) && !(self->unk_0x0 & 0x80) && self->unk_0x4 != 0 &&
        self->unk_0xC > 0 && self->unk_0x6 == self->unk_0x4 && self->unk_0x8 != self->unk_0x4) {
        result = TRUE;
    }
    return result;
}
