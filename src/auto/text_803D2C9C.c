// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ s64 mSaveTime;
    /* 0x08 */ u32 unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x65 - 0xC];
    /* 0x65 */ u8 mFlags;
    /* 0x66 */ u8 unk_0x66[0xC8 - 0x66];
} UnkEntry_8050EC80; // size 0xC8

// The save data
typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u64 mCardSerial;
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ u8 unk_0x14[0x20 - 0x14];
    /* 0x20 */ UnkEntry_8050EC80 mEntries[3];
} UnkStruct_8050EC80;

// Memory card manager
typedef struct UnkStruct_8051C1A0 {
    /* 0x0000 */ u8 unk_0x0000[0x1FF8];
    /* 0x1FF8 */ u64 mCardSerial;
} UnkStruct_8051C1A0;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x24C];
    /* 0x24C */ u8 unk_0x24C;
    /* 0x24D */ u8 unk_0x24D[0x107];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkClass_803D2C9C {
    /* 0x0000 */ u8 unk_0x0000[0x54];
    /* 0x0054 */ s32 unk_0x0054;
    /* 0x0058 */ u8 unk_0x0058[0x1C0 - 0x58];
    /* 0x01C0 */ UnkEntry_8050EC80 mEntries[3];
    /* 0x0418 */ u8 unk_0x0418[0x8];
    /* 0x0420 */ u8 unk_0x0420[0x1D4C];
    /* 0x216C */ u8 unk_0x216C;
    /* 0x216D */ u8 unk_0x216D;
    /* 0x216E */ u8 unk_0x216E;
    /* 0x216F */ u8 unk_0x216F[0x2175 - 0x216F];
    /* 0x2175 */ u8 unk_0x2175;
    /* 0x2176 */ u8 unk_0x2176;
    /* 0x2177 */ u8 unk_0x2177;
} UnkClass_803D2C9C;

extern UnkStruct_8050EC80 lbl_8050EC80;
extern UnkStruct_8051C1A0 lbl_8051C1A0;
extern UnkStruct_80529DEC lbl_80529DEC;

s64 OSGetTime(void);
s32 fn_803B9A94(UnkStruct_8051C1A0* self, void* entries, u32 entriesSize, void* data, u32 dataSize, s32 arg5);
void fn_803BADAC(UnkEntry_8050EC80* entry);

static inline u8 getFlags(void) {
    return lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].mFlags;
}

static inline void setFlags(u8 flags) {
    lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].mFlags = flags;
}

static inline void setSaveTime(s64 time) {
    lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].mSaveTime = time;
}

static inline UnkEntry_8050EC80* getCurrentEntry(void) {
    return &lbl_8050EC80.mEntries[lbl_8050EC80.mIndex];
}

void fn_803D2C9C(UnkClass_803D2C9C* self) {
    UnkEntry_8050EC80* entry;
    s32 result = fn_803B9A94(&lbl_8051C1A0, self->mEntries, sizeof(self->mEntries), self->unk_0x0420,
                             sizeof(self->unk_0x0420), 0);

    if (result == 0) {
        return;
    }
    if (result == 1) {
        if (lbl_8050EC80.mCardSerial == lbl_8051C1A0.mCardSerial) {
            fn_803BADAC(&self->mEntries[lbl_8050EC80.mIndex]);
            setSaveTime(OSGetTime());
            entry = getCurrentEntry();
            if (!(entry->mFlags & 1)) {
                entry->mFlags |= 1;
            }
            entry = getCurrentEntry();
            if (entry->unk_0x08 & 1) {
                entry->mFlags |= 2;
            }
            self->unk_0x0054 = 0x7E;
            self->unk_0x2177 = 0;
            self->unk_0x216D = 0x12;
            self->unk_0x216E = 1;
            lbl_80529DEC.unk_0x24C = 1;
        } else {
            self->unk_0x0054 = 0x7C;
            self->unk_0x2177 = 0;
            self->unk_0x216D = 6;
        }
    } else if (result == 2) {
        self->unk_0x216C = 5;
        self->unk_0x2175 = 1;
    }
}
