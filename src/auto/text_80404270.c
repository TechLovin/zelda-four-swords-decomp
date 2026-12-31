/* Functions from 0x80404270 to 0x80404648, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ u32 unk_0x14; // 4 bits for each of 8 indices
    /* 0x18 */ u8 unk_0x18[0x4E];
    /* 0x66 */ u8 unk_0x66; // 1 bit for each of 8 indices
    /* 0x67 */ u8 unk_0x67[0x61];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8050EC80 lbl_8050EC80;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x23F];
    /* 0x23F */ u8 unk_0x23F;
    /* 0x240 */ u8 unk_0x240[0x114];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkStruct_80404270 {
    /* 0x000 */ u8 unk_0x000[0x656];
    /* 0x656 */ u8 unk_0x656;
} UnkStruct_80404270;

extern UnkStruct_80529DEC lbl_80529DEC;

static inline BOOL isIndexFlagSet(s32 index) {
    if (lbl_8053AAF8->unk_0x7E != 0) {
        return ((u8)(1 << index) & lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x66) != 0;
    }
    return FALSE;
}

static inline BOOL isIndexBitSet(s32 index, s32 bit) {
    u32 mask;

    if (index < 0 || index > 7) {
        return FALSE;
    }
    mask = 1 << (index * 4 + bit);
    return (mask & lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x14) != 0;
}

BOOL fn_80404270(UnkStruct_80404270* self, s32 arg1) {
    if (lbl_80529DEC.unk_0x23F == 0 && lbl_8053AAF8->unk_0x7E != 0 && self->unk_0x656 == 0 && !isIndexFlagSet(arg1)) {
        if ((arg1 == 0 && isIndexBitSet(arg1, 1)) || (arg1 == 1 && isIndexBitSet(arg1, 1)) ||
            (arg1 == 2 && isIndexBitSet(arg1, 1)) || (arg1 == 3 && isIndexBitSet(arg1, 1)) ||
            (arg1 == 4 && isIndexBitSet(arg1, 1)) || (arg1 == 5 && isIndexBitSet(arg1, 1)) ||
            (arg1 == 6 && isIndexBitSet(arg1, 1)) || (arg1 == 7 && isIndexBitSet(arg1, 2))) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL fn_804045F8(UnkStruct_80404270* self, s32 arg1) {
    return isIndexFlagSet(arg1);
}
