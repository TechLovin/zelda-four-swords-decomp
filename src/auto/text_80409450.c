// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on
#pragma use_lmw_stmw on

class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
};

class UnkObjectBase_80409450 {
public:
    /* 0x0 */ u8 unk_0x0[0x8];

    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14(JAISoundID id); // starts a sound
};

class UnkObject_80409450 : public UnkObjectBase_80409450 {
public:
    /* 0x0C */ u8 unk_0x0C[0x44 - 0xC];
    /* 0x44 */ u8 unk_0x44;
    /* 0x45 */ u8 unk_0x45;
};

/* same object as in text_80409330.c */
struct UnkStruct_80409330 {
    /* 0x000 */ u8 unk_0x000[0x2B8];
    /* 0x2B8 */ UnkObject_80409450* unk_0x2B8[4];
    /* 0x2C8 */ u8 unk_0x2C8[0x340 - 0x2C8];
    /* 0x340 */ s32 mIndex; /* goes to lbl_80529DEC.unk_0x118 */
    /* 0x344 */ u8 unk_0x344[0x348 - 0x344];
    /* 0x348 */ s32 mBit; /* goes to lbl_80529DEC.unk_0x11C */
    /* 0x34C */ u8 unk_0x34C[0x350 - 0x34C];
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ u8 unk_0x354[0x41E - 0x354];
    /* 0x41E */ s16 mTimer;
    /* 0x420 */ u8 unk_0x420[0x663 - 0x420];
    /* 0x663 */ u8 unk_0x663;
    /* 0x664 */ u8 unk_0x664[0x668 - 0x664];
    /* 0x668 */ s32 unk_0x668;
};

/* where the 0xC8-byte entries start is a guess */
struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ u32 unk_0x14; // 4 bits for each of 8 indices
    /* 0x18 */ u8 unk_0x18[0xB0];
}; // size 0xC8

struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ s32 unk_0x120;
    /* 0x124 */ s32 unk_0x124;
    /* 0x128 */ u8 unk_0x128[0x24B - 0x128];
    /* 0x24B */ u8 unk_0x24B;
    /* 0x24C */ u8 unk_0x24C[0x254 - 0x24C];
    /* 0x254 */ u8 unk_0x254;
}; // size 0x258

extern "C" {
extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern UnkStruct_80529DEC lbl_80529DEC;

void fn_80409450(UnkStruct_80409330* self);
}

static inline BOOL isIndexBitSet(s32 index, s32 bit) {
    u32 mask;

    if (index < 0 || index > 7) {
        return FALSE;
    }
    if (bit < 0 || bit > 3) {
        return FALSE;
    }
    mask = 1 << (index * 4 + bit);
    return (mask & lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x14) != 0;
}

void fn_80409450(UnkStruct_80409330* self) {
    s32 i;

    self->mTimer++;
    if (self->unk_0x663 == 0) {
        if (self->mTimer == 1) {
            for (i = 0; i < 4; i++) {
                self->unk_0x2B8[i]->unk_0x44 = 0;
                self->unk_0x2B8[i]->unk_0x45 = 0;
                self->unk_0x2B8[i]->unkVirtual_0x14(0x10001);
            }
        } else if (self->mTimer == 26) {
            for (i = 0; i < 4; i++) {
                self->unk_0x2B8[i]->unk_0x44 = 0;
                self->unk_0x2B8[i]->unk_0x45 = 0;
                self->unk_0x2B8[i]->unkVirtual_0x14(0x2000E);
            }
        }
    }

    if (self->mTimer >= 36 || self->unk_0x663 != 0) {
        lbl_80529DEC.unk_0x120 = self->mIndex;
        lbl_80529DEC.unk_0x124 = self->mBit;
        if ((self->mIndex == 0 && self->mBit == 2) || (self->mIndex == 1 && self->mBit == 2) ||
            (self->mIndex == 2 && self->mBit == 2) || (self->mIndex == 3 && self->mBit == 2) ||
            (self->mIndex == 4 && self->mBit == 2) || (self->mIndex == 5 && self->mBit == 2) ||
            (self->mIndex == 6 && self->mBit == 2) || (self->mIndex == 7 && self->mBit == 1)) {
            self->mIndex = 10;
            self->mBit = 2;
            lbl_80529DEC.unk_0x24B = 0;
        }
        lbl_80529DEC.unk_0x118 = self->mIndex;
        lbl_80529DEC.unk_0x11C = self->mBit;
        if (isIndexBitSet(lbl_80529DEC.unk_0x118, lbl_80529DEC.unk_0x11C)) {
            lbl_80529DEC.unk_0x254 = 1;
        } else {
            lbl_80529DEC.unk_0x254 = 0;
        }
        self->unk_0x350 = 22;
    }
}
