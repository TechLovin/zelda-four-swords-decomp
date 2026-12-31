/* Functions from 0x8021F1F0 to 0x8021F28C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkList {
    /* 0x0 */ s16 unk_0x0;
    /* 0x4 */ s32 mCount;
    /* 0x8 */ s32 mEntries[1]; /* real capacity unknown */
} UnkList;

void fn_8021F1F0(UnkList* self, s32 value) {
    u8 found;
    s32 i;

    if (self->mCount <= 0) {
        return;
    }
    found = FALSE;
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

void fn_8021F25C(UnkList* self, s32 value) {
    self->mEntries[self->mCount] = value;
    self->mCount++;
}

void fn_8021F27C(UnkList* self) {
    self->unk_0x0 = 0;
    self->mCount = 0;
}

