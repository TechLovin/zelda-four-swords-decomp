/* Functions from 0x8043A0E8 to 0x8043A208, found by decomp-toolkit. */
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

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x234];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkClass_8053AED0 {
    /* 0x00 */ u8 unk_0x00[0xDD];
    /* 0xDD */ u8 unk_0xDD; // one bit per player
} UnkClass_8053AED0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8050EC80 lbl_8050EC80;
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */

void fn_8043A0E8(u8 arg0) {
    if (lbl_8053AAF8->unk_0x7F == 0 || (lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x14 & 1) ||
        lbl_80529DEC.unk_0x118 != 0 || lbl_80529DEC.unk_0x11C != 0 || arg0) {
        if (lbl_80529DEC.unk_0x118 != 10 || lbl_80529DEC.unk_0x11C != 2) {
            lbl_8053AED0->unk_0xDD = 0xF;
        }
    }
}

void fn_8043A170(s32 index, u8 arg1) {
    if (lbl_8053AAF8->unk_0x7F == 0 || (lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x14 & 1) ||
        lbl_80529DEC.unk_0x118 != 0 || lbl_80529DEC.unk_0x11C != 0 || arg1) {
        if (lbl_80529DEC.unk_0x118 != 10 || lbl_80529DEC.unk_0x11C != 2) {
            lbl_8053AED0->unk_0xDD |= (u8)(1 << index);
        }
    }
}

