/* Functions from 0x8020D65C to 0x8020D6AC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
} UnkEntry_8020D60C;

typedef struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
} UnkList_8020D60C; /* size 0x784 */

typedef struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; /* index of the current list */
    /* 0x001 */ u8 unk_0x1; /* index of the other list */
    /* 0x004 */ UnkList_8020D60C mLists[2];
} UnkStruct_804CB8B0; /* size 0xF0C */

static inline void UnkList_8020D60C_clear(UnkList_8020D60C* self) {
    self->mCount = 0;
}

void fn_8020D65C(void) {

}

void fn_8020D660(UnkStruct_804CB8B0* self) {
    self->unk_0x0 ^= 1;
    self->unk_0x1 ^= 1;
    UnkList_8020D60C_clear(&self->mLists[self->unk_0x0]);
}

void fn_8020D690(UnkStruct_804CB8B0* self) {
    self->unk_0x0 = 0;
    self->unk_0x1 = 1;
    self->mLists[0].mCount = 0;
    self->mLists[1].mCount = 0;
}

