// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ u32 unk_0x14; // 4 bits for each of 8 indices
    /* 0x18 */ u8 unk_0x18[0xB0];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

typedef struct UnkStruct_80404074 {
    /* 0x000 */ u8 unk_0x000[0x350];
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ u8 unk_0x354[0x388 - 0x354];
    /* 0x388 */ s32 unk_0x388;
    /* 0x38C */ u8 unk_0x38C[0x664 - 0x38C];
    /* 0x664 */ u8 unk_0x664;
} UnkStruct_80404074;

extern UnkStruct_8050EC80 lbl_8050EC80; // the save data

static inline BOOL isEntryBitSet(s32 entry, s32 index, s32 bit) {
    u32 mask;

    if (index < 0 || index > 7) {
        return FALSE;
    }
    if (bit < 0 || bit > 3) {
        return FALSE;
    }
    mask = 1 << (index * 4 + bit);
    return (mask & lbl_8050EC80.mEntries[entry].unk_0x14) != 0;
}

static inline BOOL isIndexBitSet(s32 index, s32 bit) {
    return isEntryBitSet(lbl_8050EC80.mIndex, index, bit);
}
