/* Functions from 0x801DAEAC to 0x801DAF68, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkList_801DAEAC {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 mEntries[30];
    /* 0x80 */ s32 mCount;
    /* 0x84 */ s16 unk_0x84;
} UnkList_801DAEAC; // size 0x88

void fn_801DAF3C(UnkList_801DAEAC* self, s32 value) {
    self->unk_0x4 = value;
}

void fn_801DAF44(UnkList_801DAEAC* self, s32 value) {
    self->unk_0x0 = value;
}
