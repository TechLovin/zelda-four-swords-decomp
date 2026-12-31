/* Functions from 0x80212BA0 to 0x80212C18, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkList {
    /* 0x00 */ s32 mEntries[32];
    /* 0x80 */ s32 mCount;
} UnkList; /* size = 0x84 */

void fn_80212BA0(UnkList* self, s32 value) {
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

void fn_80212BFC(UnkList* self, s32 value) {
    self->mEntries[self->mCount] = value;
    self->mCount++;
}

