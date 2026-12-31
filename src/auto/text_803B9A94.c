// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;

typedef struct OSThreadQueue {
    /* 0x00 */ OSThread* head;
    /* 0x04 */ OSThread* tail;
} OSThreadQueue; // size 0x8

typedef struct OSMutexLink {
    /* 0x00 */ OSMutex* next;
    /* 0x04 */ OSMutex* prev;
} OSMutexLink; // size 0x8

struct OSMutex {
    /* 0x00 */ OSThreadQueue queue;
    /* 0x08 */ OSThread* thread;
    /* 0x0C */ s32 count;
    /* 0x10 */ OSMutexLink link;
}; // size 0x18

typedef struct OSCond {
    /* 0x00 */ OSThreadQueue queue;
} OSCond; // size 0x8

// Memory card manager (lbl_8051C1A0); fn_803B9F40 is its thread's loop.
typedef struct UnkStruct_8051C1A0 {
    /* 0x0000 */ u8 unk_0x0[0x20];
    /* 0x0020 */ u8 unk_0x20[0x260];
    /* 0x0280 */ u8 unk_0x280[0x1D4C];
    /* 0x1FCC */ s32 mCommand;
    /* 0x1FD0 */ s32 mStatus;
    /* 0x1FD4 */ OSMutex mMutex;
    /* 0x1FEC */ OSCond mCond;
} UnkStruct_8051C1A0;

void* memcpy(void* dst, const void* src, u32 n);
BOOL fn_8004377C(OSMutex* mutex); // OSTryLockMutex
void fn_80043644(OSMutex* mutex); // OSUnlockMutex

s32 fn_803B9A94(UnkStruct_8051C1A0* self, void* dst1, u32 size1, void* dst2, u32 size2, s32 offset) {
    s32 result = 0;

    if (fn_8004377C(&self->mMutex)) {
        if (self->mStatus == 3) {
            memcpy(dst1, &self->unk_0x20[offset], size1);
            memcpy(dst2, &self->unk_0x280[offset], size2);
            result = 1;
            self->mStatus = 1;
        } else {
            result = 2;
            self->mStatus = 2;
        }
        fn_80043644(&self->mMutex);
    }
    return result;
}
