/* Functions from 0x8021CFF8 to 0x8021D048, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8021CFF8 {
    /* 0x000 */ u8 pad_0x0[0x108];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 pad_0x10C[0x138];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 pad_0x248[0x31C];
    /* 0x564 */ s32 unk_0x564;
    /* 0x568 */ s32 unk_0x568;
    /* 0x56C */ u8 pad_0x56C[0x32];
    /* 0x59E */ u16 unk_0x59E;
} UnkStruct_8021CFF8;

BOOL fn_8021CFF8(UnkStruct_8021CFF8* self) {
    BOOL result = FALSE;

    if (self->unk_0x564 == 3 && self->unk_0x59E == 0) {
        result = TRUE;
    }
    return result;
}

BOOL fn_8021D020(UnkStruct_8021CFF8* self) {
    BOOL result = FALSE;

    if (self->unk_0x108 <= self->unk_0x244 - self->unk_0x568) {
        result = TRUE;
    }
    return result;
}

