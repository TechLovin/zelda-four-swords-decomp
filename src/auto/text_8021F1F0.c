/* Functions from 0x8021F1F0 to 0x8021F28C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkList {
    /* 0x0 */ s16 unk_0x0;
    /* 0x4 */ s32 mCount;
    /* 0x8 */ s32 mEntries[1]; /* real capacity unknown */
} UnkList;

static inline void removeEntry(s32* entry, s32* count, s32 value) {
    s32 i;
    u8 found = FALSE;

    if (*count <= 0) {
        return;
    }
    for (i = 0; i < *count; i++, entry++) {
        if (!found) {
            if (value == *entry) {
                found = TRUE;
            }
        } else {
            entry[-1] = *entry;
        }
    }
    if (found) {
        (*count)--;
    }
}

void fn_8021F1F0(UnkList* self, s32 value) {
    if (self->mCount > 0) {
        s32 i;
        u8 found = FALSE;
        s32* entry = self->mEntries;

        if (self->mCount > 0) {
            for (i = 0; i < self->mCount; i++, entry++) {
                if (!found) {
                    if (value == *entry) {
                        found = TRUE;
                    }
                } else {
                    entry[-1] = *entry;
                }
            }
            if (found) {
                self->mCount--;
            }
        }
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

