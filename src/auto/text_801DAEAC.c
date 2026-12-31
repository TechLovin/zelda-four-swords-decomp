/* Functions from 0x801DAEAC to 0x801DAF68, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkList_801DAEAC {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 mEntries[30];
    /* 0x80 */ s32 mCount;
    /* 0x84 */ s16 unk_0x84;
} UnkList_801DAEAC; // size 0x88

void fn_801DAEAC(UnkList_801DAEAC* self, s32 value) {
    u8 found = FALSE;
    s32 i;

    for (i = 0; i < self->mCount; i++) {
        if (!found) {
            if (value == self->mEntries[i]) {
                found = TRUE;
            }
        } else {
            self->mEntries[i - 1] = self->mEntries[i];
        }
    }
    if (found) {
        self->mCount--;
    }
}

void fn_801DAF14(UnkList_801DAEAC* self, s32 value) {
    if (self->mCount < 30) {
        self->mEntries[self->mCount] = value;
        self->mCount++;
    }
}

void fn_801DAF3C(UnkList_801DAEAC* self, s32 value) {
    self->unk_0x4 = value;
}

void fn_801DAF44(UnkList_801DAEAC* self, s32 value) {
    self->unk_0x0 = value;
}

void fn_801DAF4C(UnkList_801DAEAC* self) {
    self->unk_0x0 = -1;
    self->unk_0x4 = -1;
    self->mCount = 0;
    self->unk_0x84 = 0;
}

