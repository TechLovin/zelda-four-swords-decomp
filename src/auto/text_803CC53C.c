// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SaveSlot {
    /* 0x00 */ u8 mData[0xC0];
    /* 0xC0 */ u32 mChecksum;
    /* 0xC4 */ u32 mInverseChecksum;
} SaveSlot; // size 0xC8

typedef struct UnkBuffer_803B93E8 {
    /* 0x000 */ u8 unk_0x000[0x9C4];
} UnkBuffer_803B93E8; // size: 0x9C4

typedef struct UnkStruct_803CC53C {
    /* 0x000 */ u8 unk_0x0[0x5C];
    /* 0x05C */ SaveSlot* mSlots;            /* 3 slots, 0x258 bytes on the memory card */
    /* 0x060 */ UnkBuffer_803B93E8* mBuffers; /* 3 buffers, 0x1D4C bytes on the memory card */
    /* 0x064 */ u8 unk_0x64[0x110 - 0x64];
    /* 0x110 */ u8 unk_0x110;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 unk_0x112;
} UnkStruct_803CC53C;

// Memory card manager (lbl_8051C1A0); fn_803B9F40 is its thread's loop.
typedef struct UnkStruct_8051C1A0 {
    /* 0x0000 */ u8 unk_0x0[0x1FF4];
    /* 0x1FF4 */ u8 mChannel;
    /* 0x1FF8 */ u64 mSerialNo;
} UnkStruct_8051C1A0;

extern u8 lbl_8050EC80[]; // the save data
extern UnkStruct_8051C1A0 lbl_8051C1A0;

s32 fn_80058748(s32 chan, u64* serialNo); // CARDGetSerialNo
s32 fn_803B93E8(void* self, SaveSlot* slots, UnkBuffer_803B93E8* buffers, s32 index); // resets a slot
void fn_803B9D54(UnkStruct_8051C1A0* self, const void* src1, u32 size1, const void* src2, u32 size2, s32 offset);
void fn_803BACF8(SaveSlot* slots, u8 index); // updates a slot's checksums

void fn_803CC53C(UnkStruct_803CC53C* self) {
    u64 serialNo;

    fn_803B93E8(lbl_8050EC80, self->mSlots, self->mBuffers, 0);
    fn_803BACF8(self->mSlots, 0);
    fn_803B93E8(lbl_8050EC80, self->mSlots, self->mBuffers, 1);
    fn_803BACF8(self->mSlots, 1);
    fn_803B93E8(lbl_8050EC80, self->mSlots, self->mBuffers, 2);
    fn_803BACF8(self->mSlots, 2);
    fn_803B9D54(&lbl_8051C1A0, self->mSlots, 0x258, self->mBuffers, 0x1D4C, 0);
    self->unk_0x112 = self->unk_0x110;
    self->unk_0x110 = 9;
    fn_80058748(lbl_8051C1A0.mChannel, &serialNo);
    lbl_8051C1A0.mSerialNo = serialNo;
}
