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

struct OSThread {
    /* 0x000 */ u8 pad_0x000[0x318];
}; // size 0x318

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

extern u8 lbl_80510E60[0x1000]; // the memory card thread's stack
extern OSThread lbl_80511E60;   // the memory card thread

void fn_80053128(void);            // CARDInit
void fn_80043530(OSMutex* mutex);  // OSInitMutex
void fn_80043838(OSCond* cond);    // OSInitCond
OSThread* fn_80045214(void);       // OSGetCurrentThread
s32 fn_8004632C(OSThread* thread); // OSGetThreadPriority
BOOL fn_8004581C(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, s32 priority,
                 u16 attribute);   // OSCreateThread
s32 fn_80045D44(OSThread* thread); // OSResumeThread
void* fn_803BAA64(void* param);    // the memory card thread's entry

void fn_803BA980(UnkStruct_8051C1A0* self) {
    fn_80053128();
    self->unk_0x1FF4 = 0;
    self->mCommand = 0;
    self->mStatus = 0;
    self->unk_0x1FF5 = 2;
    fn_80043530(&self->mMutex);
    fn_80043838(&self->mCond);
    fn_8004581C(&lbl_80511E60, fn_803BAA64, NULL, lbl_80510E60 + sizeof(lbl_80510E60), sizeof(lbl_80510E60),
                fn_8004632C(fn_80045214()) + 1, 1);
    fn_80045D44(&lbl_80511E60);
}
