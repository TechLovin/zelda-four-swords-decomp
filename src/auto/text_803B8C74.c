/* Functions from 0x803B8C74 to 0x803B933C, found by decomp-toolkit. */
#include "common.h"

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ u32 unk_0x14; // 4 bits for each of 8 indices
    /* 0x18 */ u8 unk_0x18[0x5A];
    /* 0x72 */ u8 unk_0x72;
    /* 0x73 */ u8 unk_0x73[0x55];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

typedef struct UnkState_803B9160 {
    /* 0x00 */ u8 unk_0x00[4 * 8];
    /* 0x20 */ u8 unk_0x20[8];
    /* 0x28 */ u8 unk_0x28;
    /* 0x29 */ u8 unk_0x29[8];
    /* 0x31 */ u8 unk_0x31[8];
    /* 0x39 */ u8 unk_0x39[8];
    /* 0x41 */ u8 unk_0x41;
    /* 0x42 */ u8 unk_0x42;
    /* 0x43 */ u8 unk_0x43;
    /* 0x44 */ u8 unk_0x44;
} UnkState_803B9160; // size 0x45

typedef struct UnkStruct_803B9160 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkState_803B9160 unk_0x04;
    /* 0x4C */ s32 unk_0x4C[8];
    /* 0x6C */ s32 unk_0x6C[8];
    /* 0x8C */ s32 unk_0x8C;
    /* 0x90 */ s32 unk_0x90;
    /* 0x94 */ UnkState_803B9160 unk_0x94; // same fields as unk_0x04
} UnkStruct_803B9160;

extern UnkStruct_8050EC80 lbl_8050EC80;
extern const s32 lbl_80476548[8];
extern u8 lbl_804AFB3C[]; /* vtable */

static inline UnkEntry_8050EC80* getEntry(s32 entry) {
    return &lbl_8050EC80.mEntries[entry];
}

static inline u8 isLastBitSet(const UnkEntry_8050EC80* entry) {
    if (entry->unk_0x14 & 0x80000000) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL isEntryBitSet(s32 entry, s32 index, s32 bit) {
    u32 mask;

    if (index < 0 || index > 7) {
        return FALSE;
    }
    mask = 1 << (index * 4 + bit);
    return (mask & getEntry(entry)->unk_0x14) != 0;
}

static inline BOOL isIndexBitSet(s32 index, s32 bit) {
    u32 mask;

    if (index < 0 || index > 7) {
        return FALSE;
    }
    mask = 1 << (index * 4 + bit);
    return (mask & lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x14) != 0;
}

void fn_803B8C74(u8 value) {
    lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x72 = value;
}

u8 fn_803B8C90(void) {
    return lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x72;
}

BOOL fn_803B8CAC(s32 entry, s32 index) {
    if (index == 7) {
        if (isEntryBitSet(entry, index, 0) && isEntryBitSet(entry, index, 2) && isEntryBitSet(entry, index, 3)) {
            return TRUE;
        }
    } else {
        if (isEntryBitSet(entry, index, 0) && isEntryBitSet(entry, index, 1) && isEntryBitSet(entry, index, 3)) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL fn_803B8EBC(s32 index) {
    if (index == 7) {
        if (isIndexBitSet(index, 0) && isIndexBitSet(index, 2) && isIndexBitSet(index, 3)) {
            return TRUE;
        }
    } else if (isIndexBitSet(index, 0) && isIndexBitSet(index, 1) && isIndexBitSet(index, 3)) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_803B90E4(s32 entry, s32 arg1) {
    if (arg1 < 3) {
        return TRUE;
    }
    if (isLastBitSet(getEntry(entry))) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_803B9120(s32 arg0) {
    if (arg0 < 3) {
        return TRUE;
    }
    if (isLastBitSet(&lbl_8050EC80.mEntries[lbl_8050EC80.mIndex])) {
        return TRUE;
    }
    return FALSE;
}

UnkStruct_803B9160* fn_803B9160(UnkStruct_803B9160* self) {
    s32 i;
    s32 j;
    s32 k;

    self->vtable = lbl_804AFB3C;
    for (i = 0; i < 4 * 8; i += 8) {
        for (j = 0; j < 8; j++) {
            self->unk_0x04.unk_0x00[i + j] = 0;
            self->unk_0x94.unk_0x00[i + j] = 0;
        }
    }
    for (k = 0; k < 8; k++) {
        self->unk_0x04.unk_0x20[k] = 0;
        self->unk_0x94.unk_0x20[k] = 0;
        self->unk_0x04.unk_0x29[k] = 0;
        self->unk_0x94.unk_0x29[k] = 0;
        self->unk_0x04.unk_0x31[k] = 0;
        self->unk_0x94.unk_0x31[k] = 0;
        self->unk_0x04.unk_0x39[k] = 0;
        self->unk_0x94.unk_0x39[k] = 0;
        self->unk_0x6C[k] = self->unk_0x4C[k] = lbl_80476548[k];
    }
    self->unk_0x04.unk_0x41 = 0;
    self->unk_0x94.unk_0x41 = 0;
    self->unk_0x04.unk_0x42 = 0;
    self->unk_0x94.unk_0x42 = 0;
    self->unk_0x8C = 0;
    self->unk_0x90 = 0;
    self->unk_0x04.unk_0x28 = 0;
    self->unk_0x94.unk_0x28 = 0;
    self->unk_0x04.unk_0x43 = 0;
    self->unk_0x94.unk_0x43 = 0;
    self->unk_0x04.unk_0x44 = 0;
    self->unk_0x94.unk_0x44 = 0;
    return self;
}

