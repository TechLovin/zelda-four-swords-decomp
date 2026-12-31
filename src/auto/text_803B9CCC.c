// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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
    /* 0x0020 */ u8 mData[0x1FAC]; // save data; the end isn't known
    /* 0x1FCC */ s32 mCommand;
    /* 0x1FD0 */ s32 mStatus;
    /* 0x1FD4 */ OSMutex mMutex;
    /* 0x1FEC */ OSCond mCond;
} UnkStruct_8051C1A0;

BOOL fn_8004377C(OSMutex* mutex); // OSTryLockMutex
void fn_80043644(OSMutex* mutex); // OSUnlockMutex
void fn_8004392C(OSCond* cond);   // OSSignalCond
void* memcpy(void* dst, const void* src, u32 n);

void fn_803B9CCC(UnkStruct_8051C1A0* self, const void* src, u32 size, s32 offset) {
    if (fn_8004377C(&self->mMutex)) {
        memcpy(&self->mData[offset], src, size);
        self->mCommand = 3;
        fn_80043644(&self->mMutex);
        fn_8004392C(&self->mCond);
    }
}
