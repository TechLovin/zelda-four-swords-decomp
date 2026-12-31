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

typedef struct UnkEntry_8021606C {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x10];
    /* 0x18 */ UnkStatus status;
} UnkEntry_8021606C; // size: 0x24

typedef struct UnkStruct_8021606C {
    /* 0x0 */ s32 count;
    /* 0x4 */ UnkEntry_8021606C entries[1]; // variable length
} UnkStruct_8021606C;

u8 fn_801ED7B0(UnkStatus* status);

static inline s32 getCount(UnkStruct_8021606C* self) {
    return self->count;
}

static inline UnkEntry_8021606C* getEntry(UnkStruct_8021606C* self, s32 index) {
    return &self->entries[index];
}

BOOL fn_8021606C(const UnkStruct_8021606C* __restrict self) {
    s32 count = self->count;
    BOOL result = FALSE;
    s32 i;

    for (i = 0; i < count; i++) {
        if (self->entries[i].unk_0x4 < 0 && fn_801ED7B0((UnkStatus*)&self->entries[i].status)) {
            result = TRUE;
            break;
        }
    }
    return result;
}
