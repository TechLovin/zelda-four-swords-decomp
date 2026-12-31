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

extern UnkStruct_8050EC80 lbl_8050EC80;

static inline UnkEntry_8050EC80* getEntry(s32 entry) {
    return &lbl_8050EC80.mEntries[entry];
}

static inline u8 isLastBitSet(const UnkEntry_8050EC80* entry) {
    if (entry->unk_0x14 & 0x80000000) {
        return TRUE;
    }
    return FALSE;
}

void fn_803B8C74(u8 value) {
    lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x72 = value;
}

u8 fn_803B8C90(void) {
    return lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x72;
}

BOOL fn_803B90E4(s32 entry, s32 arg1) {
    if (arg1 < 3) {
        return TRUE;
    }
    if (isLastBitSet(&lbl_8050EC80.mEntries[entry])) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_803B9120(s32 arg0) {
    if (arg0 < 3) {
        return TRUE;
    } else if (lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x14 & 0x80000000) {
        return TRUE;
    } else {
        return FALSE;
    }
}

