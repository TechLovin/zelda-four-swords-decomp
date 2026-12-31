// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;
typedef struct UnkStruct_802B1D98 UnkStruct_802B1D98;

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
    /* 0x1FF4 */ u8 unk_0x1FF4;
    /* 0x1FF5 */ u8 unk_0x1FF5;
} UnkStruct_8051C1A0;

extern UnkStruct_802B1D98* lbl_8053ACA8;

u8 fn_802B1DCC(UnkStruct_802B1D98* self);
u32 fn_803B9940(UnkStruct_8051C1A0* self, s32 chan);
BOOL fn_80056048(s32 chan);       // CARDProbe
void fn_80043568(OSMutex* mutex); // OSLockMutex
void fn_80043644(OSMutex* mutex); // OSUnlockMutex
void fn_8004392C(OSCond* cond);   // OSSignalCond
