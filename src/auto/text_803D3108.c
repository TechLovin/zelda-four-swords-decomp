// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SaveSlot {
    /* 0x00 */ u8 mData[0xC0];
    /* 0xC0 */ u32 mChecksum;
    /* 0xC4 */ u32 mInverseChecksum;
} SaveSlot; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ u8 unk_0x14[0xC];
    /* 0x20 */ SaveSlot mSlots[3];
} UnkStruct_8050EC80;

typedef struct UnkStruct_803D3108 {
    /* 0x0000 */ u8 unk_0x0[0x1C0];
    /* 0x01C0 */ SaveSlot mSlots[3];
    /* 0x0418 */ u8 unk_0x418[0x216C - 0x418];
    /* 0x216C */ u8 unk_0x216C;
} UnkStruct_803D3108;

extern UnkStruct_8050EC80 lbl_8050EC80;
extern u8 lbl_8051C1A0[]; // the memory card manager

extern void* memcpy(void* dst, const void* src, u32 n);
void fn_803B9CCC(void* self, const void* src, s32 size, s32 offset);
void fn_803BACF8(SaveSlot* slots, u8 index); // updates a slot's checksums

void fn_803D3108(UnkStruct_803D3108* self) {
    memcpy(self->mSlots, lbl_8050EC80.mSlots, sizeof(self->mSlots));
    fn_803BACF8(self->mSlots, lbl_8050EC80.mIndex);
    fn_803B9CCC(lbl_8051C1A0, self->mSlots, sizeof(self->mSlots), 0);
    self->unk_0x216C = 0x13;
}
