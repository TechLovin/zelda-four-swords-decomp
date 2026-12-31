// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct JKRHeap JKRHeap;
typedef struct OSThread OSThread;
typedef void* OSMessage;

typedef struct OSThreadQueue {
    /* 0x0 */ OSThread* head;
    /* 0x4 */ OSThread* tail;
} OSThreadQueue;

typedef struct OSMessageQueue {
    /* 0x00 */ OSThreadQueue queueSend;
    /* 0x08 */ OSThreadQueue queueReceive;
    /* 0x10 */ OSMessage* msgArray;
    /* 0x14 */ s32 msgCount;
    /* 0x18 */ s32 firstIndex;
    /* 0x1C */ s32 usedCount;
} OSMessageQueue;

typedef struct OSMutex {
    /* 0x00 */ OSThreadQueue queue;
    /* 0x08 */ OSThread* thread;
    /* 0x0C */ s32 count;
    /* 0x10 */ void* linkNext;
    /* 0x14 */ void* linkPrev;
} OSMutex;

typedef struct UnkCommand_80401BA4 {
    /* 0x00 */ struct UnkCommand_80401BA4* mNext;
    /* 0x04 */ u8 mIsDone;
    /* 0x08 */ void* vtable;
    /* 0x0C */ u8 mMountDirection;
    /* 0x10 */ s32 mEntryNum;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
} UnkCommand_80401BA4; // size 0x1C

typedef struct UnkThreadParam_80401FEC {
    /* 0x00 */ OSMessageQueue mMessageQueue;
    /* 0x20 */ OSMessage mMessage;
    /* 0x24 */ OSMutex mMutex;
    /* 0x3C */ UnkCommand_80401BA4* mHead;
    /* 0x40 */ UnkCommand_80401BA4* mTail;
} UnkThreadParam_80401FEC; // size 0x44

extern u8 lbl_804B0FB0[]; /* vtable */
extern u8 lbl_804B0FD0[]; /* base class vtable */
extern UnkThreadParam_80401FEC lbl_80529CA0;
extern u8 lbl_8053A218; /* default mount direction */
extern JKRHeap* lbl_8053ADF0;

BOOL fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags); /* OSSendMessage */
void fn_80043568(OSMutex* mutex);                                      /* OSLockMutex */
void fn_80043644(OSMutex* mutex);                                      /* OSUnlockMutex */
s32 fn_8004810C(const char* path);                                     /* DVDConvertPathToEntrynum */
void* fn_80083868(u32 size, int alignment, JKRHeap* heap);             /* JKRHeap::alloc */

static inline void UnkThreadParam_add(UnkThreadParam_80401FEC* self, UnkCommand_80401BA4* command) {
    OSMutex* mutex = &self->mMutex;

    fn_80043568(mutex);
    command->mNext = NULL;
    if (self->mTail == NULL) {
        self->mTail = command;
        self->mHead = command;
    } else {
        self->mTail->mNext = command;
        self->mTail = command;
    }
    fn_80043644(mutex);
    fn_80042F1C(&self->mMessageQueue, NULL, 0);
}

static inline UnkCommand_80401BA4* UnkCommand_ct(UnkCommand_80401BA4* self, s32 param_1, u8 mountDirection) {
    if (self != NULL) {
        self->vtable = lbl_804B0FD0;
        self->mIsDone = FALSE;
        self->mNext = NULL;
        self->vtable = lbl_804B0FB0;
        self->mMountDirection = mountDirection;
        self->mEntryNum = -1;
        self->unk_0x14 = param_1;
        self->unk_0x18 = 0;
        if (mountDirection == 0) {
            self->mMountDirection = lbl_8053A218;
        }
    }
    return self;
}

UnkCommand_80401BA4* fn_80401BA4(const char* path, s32 param_1, u8 mountDirection, s32 param_3) {
    UnkCommand_80401BA4* command;
    s32 entryNum = fn_8004810C(path);

    if (entryNum == -1) {
        command = NULL;
    } else {
        command = UnkCommand_ct(fn_80083868(sizeof(UnkCommand_80401BA4), -4, lbl_8053ADF0), param_1, mountDirection);
        if (command != NULL) {
            command->mEntryNum = entryNum;
            command->unk_0x18 = param_3;
            UnkThreadParam_add(&lbl_80529CA0, command);
        }
    }
    return command;
}
