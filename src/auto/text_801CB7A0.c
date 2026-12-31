/* Functions from 0x801CB7A0 to 0x801CB85C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801CB7A0 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 unk_0xF4;
} UnkStruct_801CB7A0;

void fn_801CB7A0(UnkStruct_801CB7A0* self) {
    if (self != NULL) {
        self->unk_0xF4 |= 0x40;
        self->unk_0xF4 |= 1;
        self->unk_0x24 = 1;
    }
}

s16 fn_801CB7CC(s16 angle) {
    u16 uangle = angle;
    u16 diff;

    if (uangle <= 0x4000) {
        diff = 0x4000 - uangle;
        return 0x4000 + diff;
    }
    if (uangle >= 0x4000 && uangle <= 0x8000) {
        diff = uangle - 0x4000;
        return 0x4000 - diff;
    }
    if (uangle >= 0x8000 && uangle <= 0xC000) {
        diff = 0xC000 - uangle;
        return 0xC000 + diff;
    }
    diff = uangle - 0xC000;
    return 0xC000 - diff;
}

