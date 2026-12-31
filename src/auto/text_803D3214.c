// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SaveSlot {
    /* 0x00 */ s64 mSaveTime;
    /* 0x08 */ u32 unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x65 - 0x0C];
    /* 0x65 */ u8 unk_0x65; // flags
    /* 0x66 */ u8 unk_0x66[0xC0 - 0x66];
    /* 0xC0 */ u32 mChecksum;
    /* 0xC4 */ u32 mInverseChecksum;
} SaveSlot; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u64 mSerialNo;
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ u8 unk_0x14[0x20 - 0x14];
    /* 0x20 */ SaveSlot mSlots[3];
} UnkStruct_8050EC80;

// Memory card manager (lbl_8051C1A0); fn_803B9F40 is its thread's loop.
typedef struct UnkStruct_8051C1A0 {
    /* 0x0000 */ u8 unk_0x0[0x1FF4];
    /* 0x1FF4 */ u8 mChannel;
    /* 0x1FF8 */ u64 mSerialNo;
} UnkStruct_8051C1A0;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x0[0x24C];
    /* 0x24C */ u8 unk_0x24C;
} UnkStruct_80529DEC;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xFF];
    /* 0xFF */ u8 unk_0xFF;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_803D3214 {
    /* 0x0000 */ u8 unk_0x0[0x54];
    /* 0x0054 */ s32 unk_0x54;
    /* 0x0058 */ u8 unk_0x58[0x7C - 0x58];
    /* 0x007C */ s32 mTimer;
    /* 0x0080 */ u8 unk_0x80[0x216D - 0x80];
    /* 0x216D */ u8 unk_0x216D;
    /* 0x216E */ u8 unk_0x216E;
    /* 0x216F */ u8 unk_0x216F[0x2177 - 0x216F];
    /* 0x2177 */ u8 unk_0x2177;
} UnkStruct_803D3214;

extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern UnkStruct_8051C1A0 lbl_8051C1A0;
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;

s64 OSGetTime(void);
s32 fn_80058748(s32 chan, u64* serialNo); // CARDGetSerialNo
s32 fn_803B9BDC(UnkStruct_8051C1A0* self);

static inline u8 getSlotFlags(void) {
    return lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x65;
}

static inline void setSlotFlags(u8 flags) {
    lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x65 = flags;
}

static inline u32 getSlotUnk08(void) {
    return lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x08;
}

static inline SaveSlot* getCurrentSlot(void) {
    return &lbl_8050EC80.mSlots[lbl_8050EC80.mIndex];
}

void fn_803D3214(UnkStruct_803D3214* self) {
    u64 serialNo;
    s32 result = fn_803B9BDC(&lbl_8051C1A0);

    if (result == 1) {
        self->unk_0x54 = 0x7A;
        self->unk_0x2177 = 0;
        lbl_8053AAF8->unk_0xFF = 1;
        lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].mSaveTime = OSGetTime();
        if (!(getSlotFlags() & 1)) {
            getCurrentSlot()->unk_0x65 |= 1;
        }
        if (getCurrentSlot()->unk_0x08 & 1) {
            getCurrentSlot()->unk_0x65 |= 2;
        }
        fn_80058748(lbl_8051C1A0.mChannel, &serialNo);
        lbl_8050EC80.mSerialNo = serialNo;
        self->unk_0x216D = 0x11;
        self->unk_0x216E = 0;
        lbl_80529DEC.unk_0x24C = 0;
        self->mTimer = 90;
    } else if (result == 2) {
        self->unk_0x54 = 0x79;
        self->unk_0x2177 = 0;
        self->unk_0x216D = 0x17;
        self->unk_0x216E = 0;
        lbl_80529DEC.unk_0x24C = 0;
    }
}
