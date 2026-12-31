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
void* fn_802D6A9C(void);
void fn_802D7844(void* self, u8 value, s32 index);

static inline u8 getStatusUnk8(UnkStruct_80215BCC* self, s32 index) {
    return self->entries[index].status.unk_0x8;
}

static inline u8 getStatusUnk9(UnkStruct_80215BCC* self, s32 index) {
    return self->entries[index].status.unk_0x9;
}

static inline void setStatusBytes(UnkStruct_8050EC80* self, u8 arg0, u8 arg1) {
    self->mEntries[self->mIndex].unk_0x65 = arg0;
    self->mEntries[self->mIndex].unk_0x64 = arg1;
}

void fn_80215BCC(UnkStruct_80215BCC* self, s32 index) {
    if (self->entries[index].status.unk_0x0 && !fn_801ED7B0(&self->entries[index].status)) {
        setStatusBytes(&lbl_8050EC80, self->entries[index].status.unk_0x8, self->entries[index].status.unk_0x9);
        fn_802D7844(fn_802D6A9C(), 1, self->entries[index].unk_0x0);
    }
}
