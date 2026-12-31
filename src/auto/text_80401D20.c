// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JKRHeap JKRHeap;
typedef struct JKRMemArchive JKRMemArchive;

typedef struct JKRMemArchiveVtbl {
    /* 0x00 */ void* unk_0x0[2];
    /* 0x08 */ void* (*dtor)(JKRMemArchive* self, s16 shouldDelete);
} JKRMemArchiveVtbl;

struct JKRMemArchive {
    /* 0x00 */ JKRMemArchiveVtbl* vtbl;
    /* 0x04 */ u8 unk_0x4[0x2C];
    /* 0x30 */ u8 mIsMounted;
    /* 0x31 */ u8 unk_0x31[0x3F];
}; // size 0x70

// JKRArchive::EMountDirection
typedef enum EMountDirection {
    MOUNT_DIRECTION_HEAD = 1,
    MOUNT_DIRECTION_TAIL = 2
} EMountDirection;

// A DVD thread command that mounts an archive in main RAM (name inferred, see mDoDvdThd_mountAramArchive_c)
typedef struct mDoDvdThd_mountMemArchive_c {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ u8 mIsDone;
    /* 0x05 */ u8 unk_0x5[0x7];
    /* 0x0C */ u8 mMountDirection;
    /* 0x10 */ s32 mEntryNumber;
    /* 0x14 */ JKRMemArchive* mArchive;
    /* 0x18 */ JKRHeap* mHeap;
} mDoDvdThd_mountMemArchive_c; // size 0x1C

extern JKRHeap* lbl_8053ADF4; // the DVD thread's default heap

void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);                            // operator new
JKRMemArchive* fn_800845F0(JKRMemArchive* self, s32 entryNum, s32 mountDirection);    // JKRMemArchive::JKRMemArchive

