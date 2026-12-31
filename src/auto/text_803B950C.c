// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803B950C {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u8 unk_0xC[0x4D];
    /* 0x59 */ u8 unk_0x59;
    /* 0x5A */ u8 unk_0x5A[0x2];
    /* 0x5C */ u8 unk_0x5C;
    /* 0x5D */ u8 unk_0x5D[0xB];
    /* 0x68 */ u8 unk_0x68;
    /* 0x69 */ u8 unk_0x69;
    /* 0x6A */ u8 unk_0x6A[0x5E];
} UnkStruct_803B950C; // size: 0xC8

void* memset(void* dst, int val, u32 n);
void fn_803B950C(UnkStruct_803B950C* self, void* buffer) {
    memset(self, 0, sizeof(UnkStruct_803B950C));
    memset(buffer, 0, 0x9C4);
    self->unk_0x5C = 1;
    self->unk_0x59 = 50;
    self->mFlags |= 0x4;
    self->mFlags |= 0x40;
    self->mFlags |= 0x400;
    self->mFlags |= 0x4000;
    self->mFlags |= 0x40000;
    self->mFlags |= 0x400000;
    self->mFlags |= 0x4000000;
    self->mFlags |= 0x20000000;
    self->unk_0x68 = 1;
    self->unk_0x69 = 1;
}
