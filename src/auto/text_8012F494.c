/* Functions from 0x8012F494 to 0x8012F554, found by decomp-toolkit. */
#include "common.h"
typedef struct UnkObject_80128398 {
    /* 0x000 */ u8 unk_0x0[0x198];
    /* 0x198 */ s32 unk_0x198;
} UnkObject_80128398;
typedef struct UnkList_80128398 {
    /* 0x00 */ s32 mCount;
    /* 0x04 */ s32 mEntries[64]; /* -1 when unused */
} UnkList_80128398;

void fn_8012F494(UnkList_80128398* self) {
    int i;

    self->mCount = 0;
    for (i = 0; i < 64; i++) {
        self->mEntries[i] = -1;
    }
}

void fn_8012F530(UnkList_80128398* self, UnkObject_80128398* object) {
    self->mEntries[self->mCount] = object->unk_0x198;
    self->mCount++;
}
