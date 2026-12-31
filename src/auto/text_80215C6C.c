// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStatus {
    /* 0x0 */ u8 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ u8 unk_0x8;
    /* 0x9 */ u8 unk_0x9;
} UnkStatus; // size: 0xC

typedef struct UnkEntry_80215BCC {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ u8 unk_0x4[0x14];
    /* 0x18 */ UnkStatus status;
} UnkEntry_80215BCC; // size: 0x24

typedef struct UnkStruct_80215BCC {
    /* 0x0 */ s32 count;
    /* 0x4 */ UnkEntry_80215BCC entries[1]; // variable length
} UnkStruct_80215BCC;

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x64];
    /* 0x64 */ u8 unk_0x64;
    /* 0x65 */ u8 unk_0x65;
    /* 0x66 */ u8 unk_0x66[0x62];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

extern UnkStruct_8050EC80 lbl_8050EC80;

u8 fn_801ED7B0(UnkStatus* status);

static inline BOOL isNewRecord(UnkStruct_80215BCC* self, s32 index) {
    BOOL result = FALSE;

    if (self->entries[index].status.unk_0x0 && !fn_801ED7B0(&self->entries[index].status)) {
        u8 best8 = lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x65;
        u8 best9 = lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x64;

        if (best8 == 0 && best9 == 0) {
            result = TRUE;
        } else {
            s8 value8 = self->entries[index].status.unk_0x8;
            s8 value9 = self->entries[index].status.unk_0x9;

            if ((u8)value8 < best8 || ((u8)value8 == best8 && (u8)value9 < best9)) {
                result = TRUE;
            }
        }
    }
    return result;
}

BOOL fn_80215C6C(UnkStruct_80215BCC* self, s32 index) {
    u8 best8;
    u8 best9;
    BOOL result = FALSE;

    if (self->entries[index].status.unk_0x0 && !fn_801ED7B0(&self->entries[index].status)) {
        best8 = lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x65;
        best9 = lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x64;

        if (best8 == 0 && best9 == 0) {
            result = TRUE;
        } else if (isLess(self->entries[index].status.unk_0x8, self->entries[index].status.unk_0x9, best8, best9)) {
            result = TRUE;
        }
    }
    return result;
}
