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
void fn_8004392C(OSCond* cond);   // OSSignalCond

void fn_803B9D54(UnkStruct_8051C1A0* self, const void* src1, u32 size1, const void* src2, u32 size2, s32 offset) {
    if (fn_8004377C(&self->mMutex)) {
        memcpy(&self->unk_0x20[offset], src1, size1);
        memcpy(&self->unk_0x280[offset], src2, size2);
        self->mCommand = 3;
        fn_80043644(&self->mMutex);
        fn_8004392C(&self->mCond);
    }
}
