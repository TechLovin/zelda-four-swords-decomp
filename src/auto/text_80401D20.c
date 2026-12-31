// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

class JKRHeap;

class JKRMemArchive {
public:
    /* 0x08 */ virtual ~JKRMemArchive();

    /* 0x04 */ u8 unk_0x4[0x2C];
    /* 0x30 */ u8 mIsMounted;
    /* 0x31 */ u8 unk_0x31[0x3F];
}; // size 0x70

// JKRArchive::EMountDirection
enum EMountDirection {
    MOUNT_DIRECTION_HEAD = 1,
    MOUNT_DIRECTION_TAIL = 2
};

// A DVD thread command that mounts an archive in main RAM (name inferred, see mDoDvdThd_mountAramArchive_c)
struct mDoDvdThd_mountMemArchive_c {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ u8 mIsDone;
    /* 0x05 */ u8 unk_0x5[0x7];
    /* 0x0C */ u8 mMountDirection;
    /* 0x10 */ s32 mEntryNumber;
    /* 0x14 */ JKRMemArchive* mArchive;
    /* 0x18 */ JKRHeap* mHeap;
}; // size 0x1C

extern "C" {
extern JKRHeap* lbl_8053ADF4; // the DVD thread's default heap

void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);                         // operator new
JKRMemArchive* fn_800845F0(JKRMemArchive* self, s32 entryNum, s32 mountDirection); // JKRMemArchive::JKRMemArchive
}

extern "C" BOOL fn_80401D20(mDoDvdThd_mountMemArchive_c* self) {
    JKRHeap* heap;
    JKRMemArchive* archive;

    heap = self->mHeap != 0 ? self->mHeap : lbl_8053ADF4;
    if (self->mMountDirection == 1) {
        JKRMemArchive* headArchive = (JKRMemArchive*)fn_8008440C(sizeof(JKRMemArchive), heap, 0);
        if (headArchive != 0) {
            headArchive = fn_800845F0(headArchive, self->mEntryNumber, MOUNT_DIRECTION_HEAD);
        }
        archive = headArchive;
    } else {
        JKRMemArchive* tailArchive = (JKRMemArchive*)fn_8008440C(sizeof(JKRMemArchive), heap, -4);
        if (tailArchive != 0) {
            tailArchive = fn_800845F0(tailArchive, self->mEntryNumber, MOUNT_DIRECTION_TAIL);
        }
        archive = tailArchive;
    }
    if (archive != 0 && archive->mIsMounted) {
        self->mArchive = archive;
    } else if (archive != 0) {
        delete archive;
    }
    self->mIsDone = TRUE;
    return self->mArchive != 0;
}

#pragma cplusplus reset
