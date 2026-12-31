/* Functions from 0x8021F1F0 to 0x8021F28C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkList {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ s32 mEntries[1]; /* real capacity unknown */
} UnkList;

typedef struct UnkStruct_8021F1F0 {
    /* 0x0 */ s16 unk_0x0;
    /* 0x4 */ UnkList mList;
} UnkStruct_8021F1F0;

static inline void removeEntry(UnkList* list, s32 value) {
    s32 count;
    s32* entry = list->mEntries;
    u8 found = FALSE;
    s32 i;

    if (list->mCount <= 0) {
        return;
    }
    for (i = 0; count = list->mCount, i < count; i++, entry++) {
        if (!found) {
            if (value == *entry) {
                found = TRUE;
            }
        } else {
            entry[-1] = *entry;
        }
    }
    if (found) {
        list->mCount--;
    }
}

void fn_8021F1F0(UnkStruct_8021F1F0* self, s32 value) {
    if (self->mList.mCount > 0) {
        removeEntry(&self->mList, value);
    }
}

void fn_8021F25C(UnkStruct_8021F1F0* self, s32 value) {
    self->mList.mEntries[self->mList.mCount] = value;
    self->mList.mCount++;
}

void fn_8021F27C(UnkStruct_8021F1F0* self) {
    self->unk_0x0 = 0;
    self->mList.mCount = 0;
}

