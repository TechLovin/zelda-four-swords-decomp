// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SaveSlot {
    /* 0x00 */ s64 mSaveTime;
    /* 0x08 */ u32 unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x65 - 0x0C];
    /* 0x65 */ u8 mFlags;
    /* 0x66 */ u8 unk_0x66[0xC8 - 0x66];
} SaveSlot; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x0000 */ u8 unk_0x00[0x10];
    /* 0x0010 */ s32 mIndex;
    /* 0x0014 */ u8 unk_0x14[0x20 - 0x14];
    /* 0x0020 */ SaveSlot mSlots[3];
    /* 0x0278 */ u8 unk_0x278[0x8];
    /* 0x0280 */ u8 unk_0x280[0x1D4C];
} UnkStruct_8050EC80;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x0[0x24C];
    /* 0x24C */ u8 unk_0x24C;
} UnkStruct_80529DEC;

typedef struct UnkStruct_803D2E10 {
    /* 0x0000 */ u8 unk_0x0[0x54];
    /* 0x0054 */ s32 unk_0x54;
    /* 0x0058 */ u8 unk_0x58[0x82 - 0x58];
    /* 0x0082 */ s16 unk_0x82;
    /* 0x0084 */ u8 unk_0x84[0x420 - 0x84];
    /* 0x0420 */ u8 unk_0x420[0x1D4C]; // copy of the save data's unk_0x280
    /* 0x216C */ u8 unk_0x216C;
    /* 0x216D */ u8 unk_0x216D;
    /* 0x216E */ u8 unk_0x216E;
    /* 0x216F */ u8 unk_0x216F;
    /* 0x2170 */ u8 mCursor;
    /* 0x2171 */ u8 unk_0x2171; // copy of mCursor
    /* 0x2172 */ u8 unk_0x2172[0x2177 - 0x2172];
    /* 0x2177 */ u8 unk_0x2177;
} UnkStruct_803D2E10;

extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern UnkStruct_80529DEC lbl_80529DEC;
extern void* lbl_8053AD30;
extern void* lbl_8053AF80;

extern void* memcpy(void* dst, const void* src, u32 n);
s64 OSGetTime(void);
u32 fn_80309C4C(void* self, u32 mask, s32 count);
void fn_80458880(void* self, u32 arg1, s8 arg2);

static inline u8 getSlotFlags(void) {
    return lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].mFlags;
}

static inline void setSaveTime(s64 time) {
    lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].mSaveTime = time;
}

static inline SaveSlot* getCurrentSlot(void) {
    return &lbl_8050EC80.mSlots[lbl_8050EC80.mIndex];
}

