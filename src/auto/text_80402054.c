// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

typedef void* OSMessage;
typedef struct OSThread OSThread;

typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x0[0x20];
} OSMessageQueue; // size 0x20

typedef struct OSMutex {
    /* 0x00 */ u8 unk_0x0[0x18];
} OSMutex; // size 0x18

#define OS_MESSAGE_NOBLOCK 0
#define OS_MESSAGE_BLOCK 1

struct JKRThread;

extern "C" BOOL fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags);  // OSSendMessage
extern "C" BOOL fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags); // OSReceiveMessage
extern "C" void fn_80043568(OSMutex* mutex);                                       // OSLockMutex
extern "C" void fn_80043644(OSMutex* mutex);                                       // OSUnlockMutex
extern "C" OSThread* fn_80045214(void);                                            // OSGetCurrentThread
extern "C" JKRThread* fn_800855CC(JKRThread* self, OSThread* threadRecord, s32 messageCount); // JKRThread's constructor
extern "C" JKRThread* fn_80085674(JKRThread* self, s16 shouldDelete);              // JKRThread's destructor

struct JKRThread {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x4[0x78];

    JKRThread(OSThread* threadRecord, s32 messageCount) { fn_800855CC(this, threadRecord, messageCount); }
}; // size 0x7C

/* A job for the thread; fn_80401F40 and fn_80401FA0 are destructors of its classes. */
struct UnkStruct_80401FA0 {
    /* 0x0 */ UnkStruct_80401FA0* mNext;
    /* 0x4 */ u32 unk_0x4;

    /* 0x8 */ virtual ~UnkStruct_80401FA0();
    virtual void execute();
};

/* Points at a job in the queue */
struct UnkJobIterator {
    /* 0x0 */ UnkStruct_80401FA0* mJob;

    UnkJobIterator() {}
    UnkJobIterator(UnkStruct_80401FA0* job) { mJob = job; }
    bool isValid() const { return mJob != 0; }
    UnkStruct_80401FA0* get() const { return mJob; }
    UnkStruct_80401FA0* operator->() const { return mJob; }
}; // size 0x4

/* The thread's job queue (lbl_80529CA0) */
struct UnkStruct_80529CA0 {
    /* 0x00 */ OSMessageQueue mMessageQueue;
    /* 0x20 */ OSMessage mMessage;
    /* 0x24 */ OSMutex mMutex;
    /* 0x3C */ UnkStruct_80401FA0* mHead;
    /* 0x40 */ UnkStruct_80401FA0* mTail;

    BOOL waitMessage() { return fn_80042FE4(&mMessageQueue, 0, OS_MESSAGE_BLOCK); }

    UnkJobIterator begin() { return UnkJobIterator(mHead); }

    UnkStruct_80401FA0* getFirst(void** job) {
        UnkStruct_80401FA0* first = mHead;
        *job = first;
        return first;
    }

    void remove(UnkStruct_80401FA0* job) {
        fn_80043568(&mMutex);
        UnkStruct_80401FA0* prev = 0;
        for (UnkStruct_80401FA0* cur = mHead; cur != 0; cur = cur->mNext) {
            if (cur == job) {
                if (prev != 0) {
                    prev->mNext = cur->mNext;
                    if (mTail == cur) {
                        mTail = prev;
                    }
                } else if (mHead == mTail) {
                    mHead = 0;
                    mTail = 0;
                } else {
                    mHead = cur->mNext;
                }
            }
            prev = cur;
        }
        fn_80043644(&mMutex);
        fn_80042F1C(&mMessageQueue, 0, OS_MESSAGE_NOBLOCK);
    }

    /* Takes the first job out of the queue */
    bool pop(void** job) {
        UnkStruct_80401FA0* first = mHead;
        *job = first;
        if (first != 0) {
            remove(first);
            return true;
        }
        return false;
    }
}; // size 0x44

extern "C" void* fn_80402054(void* param) {
    UnkStruct_80529CA0* queue = (UnkStruct_80529CA0*)param;
    UnkStruct_80401FA0* first;
    UnkStruct_80401FA0* job;

    {
        JKRThread thread(fn_80045214(), 0);
        fn_80085674(&thread, -1);
    }

    while (queue->waitMessage()) {
        while ((first = queue->getFirst((void**)&job)) != 0) {
            queue->remove(first);
            job->execute();
        }
    }
    return 0;
}
