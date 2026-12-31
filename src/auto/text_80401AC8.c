// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JKRHeap JKRHeap;

typedef struct JKRAramArchive {
    /* 0x00 */ u8 unk_0x0[0x6C];
} JKRAramArchive; // size 0x6C

// JKRArchive::EMountDirection
typedef enum EMountDirection {
    MOUNT_DIRECTION_HEAD = 1,
    MOUNT_DIRECTION_TAIL = 2
} EMountDirection;

// A DVD thread command that mounts an archive to ARAM (name inferred, see mDoDvdThd_toMainRam_c)
typedef struct mDoDvdThd_mountAramArchive_c {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ u8 mIsDone;
    /* 0x05 */ u8 unk_0x5[0x7];
    /* 0x0C */ u8 mMountDirection;
    /* 0x10 */ s32 mEntryNumber;
    /* 0x14 */ JKRAramArchive* mArchive;
    /* 0x18 */ JKRHeap* mHeap;
} mDoDvdThd_mountAramArchive_c; // size 0x1C

extern JKRHeap* lbl_8053ADF4; // the DVD thread's default heap

void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);                       // operator new
JKRAramArchive* fn_80079EFC(JKRAramArchive* self);                               // JKRAramArchive::JKRAramArchive
u8 fn_8007A198(JKRAramArchive* self, s32 entryNum, s32 mountDirection);          // JKRAramArchive::open

BOOL fn_80401AC8(mDoDvdThd_mountAramArchive_c* self) {
    JKRHeap* heap;
    JKRAramArchive* archive;
    BOOL result;

    heap = self->mHeap != NULL ? self->mHeap : lbl_8053ADF4;
    result = FALSE;
    if (self->mArchive == NULL) {
        if (self->mMountDirection == 1) {
            archive = fn_8008440C(sizeof(JKRAramArchive), heap, 0x20);
            if (archive != NULL) {
                archive = fn_80079EFC(archive);
            }
            self->mArchive = archive;
        } else {
            archive = fn_8008440C(sizeof(JKRAramArchive), heap, -0x20);
            if (archive != NULL) {
                archive = fn_80079EFC(archive);
            }
            self->mArchive = archive;
        }
    }
    if (self->mArchive != NULL) {
        result = fn_8007A198(self->mArchive, self->mEntryNumber,
                             self->mMountDirection == 1 ? MOUNT_DIRECTION_HEAD : MOUNT_DIRECTION_TAIL);
    }
    self->mIsDone = TRUE;
    return result;
}
