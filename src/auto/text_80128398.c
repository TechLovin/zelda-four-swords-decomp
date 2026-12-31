/* Functions from 0x80128398 to 0x801283E8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkObject_80128398 {
    /* 0x000 */ u8 unk_0x0[0x198];
    /* 0x198 */ void* unk_0x198;
} UnkObject_80128398;

typedef struct UnkList_80128398 {
    /* 0x00 */ s32 mCount;
    /* 0x04 */ void* mEntries[8];
} UnkList_80128398; // size 0x24

void fn_80128398(UnkList_80128398* self, UnkObject_80128398* object) {
    self->mEntries[self->mCount] = object->unk_0x198;
    self->mCount++;
}

void fn_801283BC(UnkList_80128398* self) {
    s32 i;

    self->mCount = 0;
    for (i = 0; i < 8; i++) {
        self->mEntries[i] = NULL;
    }
}

