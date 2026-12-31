/* JSystem's JKRDvdRipper (JKRDvdRipper.cpp): 0x80080774 to 0x800813BC. */
#include "common.h"

#pragma use_lmw_stmw on

typedef struct JKRHeap JKRHeap;

typedef struct DVDFileInfo {
    /* 0x00 */ u8 unk_0x0[0x34];
    /* 0x34 */ u32 length;
    /* 0x38 */ void* callback;
} DVDFileInfo; // size 0x3C

typedef struct JKRDvdFile {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 unk_0x4[0x14];
    /* 0x18 */ u8 mIsAvailable;
    /* 0x19 */ u8 unk_0x19[0x43];
    /* 0x5C */ DVDFileInfo mFileInfo;
    /* 0x98 */ u8 unk_0x98[0x60];
} JKRDvdFile; // size 0xF8

extern u8 lbl_80539D70;          // JKRDvdRipper::errorRetry
extern u8* lbl_8053A848;         // szpBuf
extern u8* lbl_8053A84C;         // szpEnd
extern u32 lbl_8053A85C;         // srcOffset
extern u32 lbl_8053A860;         // transLeft
extern u8* lbl_8053A864;         // srcLimit
extern JKRDvdFile* lbl_8053A868; // srcFile

void DCInvalidateRange(void* addr, u32 length);
s32 fn_80048874(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, s32 prio); // DVDReadPrio
void fn_8004C228(void);                                                               // VIWaitForRetrace
JKRDvdFile* fn_8007E7E0(JKRDvdFile* self);                                            // JKRDvdFile::JKRDvdFile
JKRDvdFile* fn_8007E904(JKRDvdFile* self, s16 shouldDelete);                          // JKRDvdFile::~JKRDvdFile
u8 fn_8007EA0C(JKRDvdFile* self, const char* path);                                   // JKRDvdFile::open

// JKRDvdRipper::loadToMainRAM, from a path and from an open file
void* fn_80080774(const char* path, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap, s32 allocDirection,
                  u32 offset, s32* compression, u32* returnSize);
void* fn_800808DC(JKRDvdFile* file, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap, s32 allocDirection,
                  u32 offset, s32* compression, u32* returnSize);
u8* fn_800811D4(void); // firstSrcData

u8 fn_800813B4(void) {
    return lbl_80539D70;
}
