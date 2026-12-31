// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JKRHeap JKRHeap;

// mDoDvdThd_toMainRam_c: a DVD thread command that loads a file to main RAM
typedef struct mDoDvdThd_toMainRam_c {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ u8 mIsDone;
    /* 0x05 */ u8 unk_0x5[0x7];
    /* 0x0C */ u8 mMountDirection;
    /* 0x10 */ s32 mEntryNumber;
    /* 0x14 */ void* mData;
    /* 0x18 */ s32 mDataSize;
    /* 0x1C */ JKRHeap* mHeap;
} mDoDvdThd_toMainRam_c; // size 0x20

extern JKRHeap* lbl_8053ADF4; // the DVD thread's default heap

// JKRDvdRipper::loadToMainRAM
void* fn_80080828(s32 entryNum, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap, s32 allocDirection,
                  u32 offset, s32* compression, u32* returnSize);
s32 fn_80083A10(JKRHeap* heap, void* ptr); // JKRHeap::getSize
