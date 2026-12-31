/* Functions from 0x80215E48 to 0x80215ECC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkEntry {
    /* 0x00 */ s32 mId;
    /* 0x04 */ u8 unk_0x4[0x20];
} UnkEntry; // size 0x24

typedef struct UnkEntryList {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ UnkEntry mEntries[1]; // mCount entries
} UnkEntryList;

s32 fn_80215E48(UnkEntryList* self, s32 index) {
    return self->mEntries[index].mId;
}

s32 fn_80215E58(UnkEntryList* self, s32 id) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < self->mCount; i++) {
        if (id == self->mEntries[i].mId) {
            result = i;
            break;
        }
    }
    return result;
}

s32 fn_80215E98(UnkEntryList* self) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < self->mCount; i++) {
        if (self->mEntries[i].mId >= 0) {
            count++;
        }
    }
    return count;
}

