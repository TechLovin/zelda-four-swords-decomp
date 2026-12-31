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
    /* 0x0000 */ u8 unk_0x0[0x1FCC];
    /* 0x1FCC */ s32 mCommand;
    /* 0x1FD0 */ s32 mStatus;
    /* 0x1FD4 */ OSMutex mMutex;
    /* 0x1FEC */ OSCond mCond;
} UnkStruct_8051C1A0;

BOOL fn_8004377C(OSMutex* mutex); // OSTryLockMutex
void fn_80043644(OSMutex* mutex); // OSUnlockMutex

s32 fn_803B9940(UnkStruct_8051C1A0* self) {
    s32 result;

    if (fn_8004377C(&self->mMutex)) {
        switch (self->mStatus) {
        case 1:
            result = 2;
            break;
        case 2:
            result = 1;
            break;
        case 3:
            result = 3;
            break;
        case 4:
            result = 4;
            break;
        case 5:
            result = 5;
            break;
        case 0:
            result = 0;
            break;
        case 6:
            result = 7;
            break;
        case 7:
            result = 6;
            break;
        case 8:
            result = 11;
            break;
        case 9:
            result = 12;
            break;
        case 10:
            result = 9;
            break;
        case 11:
            result = 10;
            break;
        case 12:
            result = 8;
            break;
        case 13:
            result = 14;
            break;
        }
        fn_80043644(&self->mMutex);
        return result;
    }
    return 14;
}
