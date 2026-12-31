// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct OSThread {
    /* 0x000 */ u8 pad_0x000[0x318];
} OSThread; // size 0x318

typedef struct UnkThreadParam_80401FEC {
    /* 0x00 */ u8 mMessageQueue[0x20]; // OSMessageQueue
    /* 0x20 */ void* mMessage;
    /* 0x24 */ u8 mMutex[0x18]; // OSMutex
    /* 0x3C */ void* mHead;
    /* 0x40 */ void* mTail;
} UnkThreadParam_80401FEC; // size 0x44

BOOL fn_8004581C(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, s32 priority,
                 u16 attribute);     // OSCreateThread
s32 fn_80045D44(OSThread* thread); // OSResumeThread
void* fn_80402054(void* param);

extern void* lbl_8053ADF0;
extern void* lbl_8053ADF4;

static OSThread sThread;                                    // lbl_80528980
static u8 sStack[0x1000] __attribute__((aligned(32)));      // lbl_80528980 + 0x320
static UnkThreadParam_80401FEC sParam;
UnkThreadParam_80401FEC lbl_80529CA0;

void fn_80401FEC(s32 priority, void* arg1, void* arg2) {
    lbl_8053ADF0 = arg1;
    lbl_8053ADF4 = arg2;
    fn_8004581C(&sThread, fn_80402054, &sParam, sStack + sizeof(sStack), sizeof(sStack), priority, 1);
    fn_80045D44(&sThread);
}
