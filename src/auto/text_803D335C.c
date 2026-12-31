// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct SaveSlot {
    /* 0x00 */ u8 mData[0xC0];
    /* 0xC0 */ u32 mChecksum;
    /* 0xC4 */ u32 mInverseChecksum;
} SaveSlot; // size 0xC8

typedef struct UnkBuffer_803B93E8 {
    /* 0x000 */ u8 unk_0x000[0x9C4];
} UnkBuffer_803B93E8; // size: 0x9C4

typedef struct UnkStruct_803D335C {
    /* 0x0000 */ u8 unk_0x0[0x1C0];
    /* 0x01C0 */ union {
        SaveSlot mSlots[3];
        u8 mSlotBuffer[0x260]; /* padded to 32 bytes for the memory card */
    };
    /* 0x0420 */ UnkBuffer_803B93E8 mBuffers[3];
    /* 0x216C */ u8 unk_0x216C;
} UnkStruct_803D335C;

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ u8 unk_0x14[0x20 - 0x14];
    /* 0x20 */ SaveSlot mSlots[3];
} UnkStruct_8050EC80;

extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern u8 lbl_8051C1A0[]; // the memory card manager

void* memcpy(void* dst, const void* src, u32 size);
s32 fn_803B93E8(void* self, SaveSlot* slots, UnkBuffer_803B93E8* buffers, s32 index); // resets a slot
void fn_803B9D54(void* self, const void* src1, u32 size1, const void* src2, u32 size2, s32 offset);
void fn_803BACF8(SaveSlot* slots, u8 index); // updates a slot's checksums

static inline void setSlot(UnkStruct_8050EC80* save, const SaveSlot* slot, s32 index) {
    memcpy(&save->mSlots[index], slot, sizeof(SaveSlot));
}

// copies every slot but the current one into the save data
static inline void copyOtherSlots(UnkStruct_803D335C* self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (i != lbl_8050EC80.mIndex) {
            SaveSlot* slot = &self->mSlots[i];
            setSlot(&lbl_8050EC80, slot, i);
        }
    }
}

void fn_803D335C(UnkStruct_803D335C* self) {
    s32 i;

    fn_803B93E8(&lbl_8050EC80, self->mSlots, self->mBuffers, 0);
    fn_803BACF8(self->mSlots, 0);
    fn_803B93E8(&lbl_8050EC80, self->mSlots, self->mBuffers, 1);
    fn_803BACF8(self->mSlots, 1);
    fn_803B93E8(&lbl_8050EC80, self->mSlots, self->mBuffers, 2);
    fn_803BACF8(self->mSlots, 2);
    fn_803B9D54(lbl_8051C1A0, self->mSlots, sizeof(self->mSlots), self->mBuffers, sizeof(self->mBuffers), 0);
    for (i = 0; i < 3; i++) {
        if (i != lbl_8050EC80.mIndex) {
            memcpy(&lbl_8050EC80.mSlots[i], &((u8*)self->mSlots)[i * sizeof(SaveSlot)], sizeof(SaveSlot));
        }
    }
    self->unk_0x216C = 0x10;
}
