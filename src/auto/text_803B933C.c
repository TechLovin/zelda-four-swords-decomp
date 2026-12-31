// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_803B933C {
    /* 0x00 */ u8 unk_0x00[0x08];
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u8 unk_0x0C[0x59 - 0x0C];
    /* 0x59 */ u8 unk_0x59;
    /* 0x5A */ u8 unk_0x5A[0x5C - 0x5A];
    /* 0x5C */ u8 unk_0x5C;
    /* 0x5D */ u8 unk_0x5D[0x68 - 0x5D];
    /* 0x68 */ u8 unk_0x68;
    /* 0x69 */ u8 unk_0x69;
    /* 0x6A */ u8 unk_0x6A[0xC8 - 0x6A];
} UnkStruct_803B933C; // size: 0xC8

void* memset(void* dst, int val, u32 n);
void* memcpy(void* dst, const void* src, u32 n);

static inline void initEntry(UnkStruct_803B933C* entry) {
    UnkStruct_803B933C data;

    memset(&data, 0, sizeof(data));
    data.mFlags |= 0x4;
    data.mFlags |= 0x40;
    data.mFlags |= 0x400;
    data.mFlags |= 0x4000;
    data.mFlags |= 0x40000;
    data.mFlags |= 0x400000;
    data.mFlags |= 0x4000000;
    data.unk_0x5C = 1;
    data.unk_0x59 = 50;
    data.mFlags |= 0x20000000;
    data.unk_0x68 = 1;
    data.unk_0x69 = 1;
    memcpy(entry, &data, sizeof(data));
}

#pragma exceptions on
s32 fn_803B933C(void* self, UnkStruct_803B933C* entries, s32 index) {
    UnkStruct_803B933C* entry = &entries[index];
    UnkStruct_803B933C data;

    memset(&data, 0, sizeof(data));
    data.mFlags |= 0x4;
    data.mFlags |= 0x40;
    data.mFlags |= 0x400;
    data.mFlags |= 0x4000;
    data.mFlags |= 0x40000;
    data.mFlags |= 0x400000;
    data.mFlags |= 0x4000000;
    data.unk_0x5C = 1;
    data.unk_0x59 = 50;
    data.mFlags |= 0x20000000;
    data.unk_0x68 = 1;
    data.unk_0x69 = 1;
    memcpy(entry, &data, sizeof(data));
    return 0;
}
