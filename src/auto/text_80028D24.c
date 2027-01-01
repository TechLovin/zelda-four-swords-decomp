/* Functions from 0x80028D24 to 0x8002A504, found by decomp-toolkit. */
#include "common.h"
#include "stdarg.h"

typedef struct JKRArchive JKRArchive;
typedef struct OSMessageQueue OSMessageQueue;
typedef void* OSMessage;

#define OS_MESSAGE_BLOCK 1

typedef struct OSMutex {
    /* 0x00 */ u8 unk_0x00[0x18];
} OSMutex; // size 0x18

typedef struct SDIFileEntry {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ u32 dataSize;
} SDIFileEntry;

#define JASREPORT_LINE_SIZE 64

/* JASReport's ring buffer of lines. */
extern OSMutex lbl_804B2500;                      // sMutex
extern char (*lbl_8053A2D0)[JASREPORT_LINE_SIZE]; // sBuffer
extern s32 lbl_8053A2D4;                          // sLineMax
extern s32 lbl_8053A2D8;                          // sLineCount
extern s32 lbl_8053A2DC;                          // sWritePosition

s32 fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags);      // OSSendMessage
void fn_80043568(OSMutex* mutex);                                          // OSLockMutex
void fn_80043644(OSMutex* mutex);                                          // OSUnlockMutex
s32 fn_8006B4E8(char* buffer, u32 size, const char* format, va_list args); // vsnprintf
SDIFileEntry* fn_8007C674(const JKRArchive* self, u16 id);                 // JKRArchive::findIdResource
u32 fn_8007CF9C(JKRArchive* self, void* buffer, u32 bufferSize, u16 id);   // JKRArchive::readResource
void* fn_800282C0(void);                                                   // JASDvd::getThreadPointer

struct JASThread;
typedef void (*JASThreadCallback)(void*);
s32 fn_80029300(struct JASThread* self, JASThreadCallback callback, const void* msg, u32 size); // JASTaskThread::sendCmdMsg

typedef void (*LoadResCallback)(u32 readSize, void* arg);

#pragma cplusplus on
/* Scoped OSMutex lock. */
class JASMutexLock {
public:
    JASMutexLock(OSMutex* mutex) {
        mMutex = mutex;
        fn_80043568(mMutex);
    }
    ~JASMutexLock() { fn_80043644(mMutex); }

private:
    /* 0x00 */ OSMutex* mMutex;
};

/* Argument of JASResArcLoader's load callback. */
struct TLoadResInfo {
    TLoadResInfo(JKRArchive* archive, u16 id, void* buffer, u32 bufferSize)
        : mArchive(archive), mID(id), mBuffer(buffer), mBufferSize(bufferSize), mCallback(0), mCallbackArg(0),
          mMessageQueue(0) {}

    /* 0x00 */ JKRArchive* mArchive;
    /* 0x04 */ u16 mID;
    /* 0x08 */ void* mBuffer;
    /* 0x0C */ u32 mBufferSize;
    /* 0x10 */ LoadResCallback mCallback;
    /* 0x14 */ void* mCallbackArg;
    /* 0x18 */ OSMessageQueue* mMessageQueue;
}; // size 0x1C
#pragma cplusplus reset

#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)

typedef s64 OSTime;
typedef struct OSThread OSThread;
typedef struct JKRHeap JKRHeap;

typedef struct OSThreadQueue {
    /* 0x0 */ OSThread* head;
    /* 0x4 */ OSThread* tail;
} OSThreadQueue; // size 0x8

typedef struct JSUPtrLink {
    /* 0x0 */ void* mObject;
    /* 0x4 */ void* mList;
    /* 0x8 */ struct JSUPtrLink* mPrev;
    /* 0xC */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

typedef struct JSUPtrList {
    /* 0x0 */ JSUPtrLink* mHead;
    /* 0x4 */ JSUPtrLink* mTail;
    /* 0x8 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct JSUTree {
    /* 0x0 */ JSUPtrList mList;
    /* 0xC */ JSUPtrLink mLink;
} JSUTree; // size 0x1C

/* JAudio2's JASProbe */
typedef struct JASProbe {
    /* 0x000 */ const char* mName;
    /* 0x004 */ u32 mStartTime;
    /* 0x008 */ f32 mTime;
    /* 0x00C */ f32 mAverage;
    /* 0x010 */ f32 mMax;
    /* 0x014 */ f32 mSum;
    /* 0x018 */ f32 mHistory[100];
    /* 0x1A8 */ u32 mCount;
} JASProbe; // size 0x1AC

struct OSMessageQueue {
    /* 0x00 */ OSThreadQueue queueSend;
    /* 0x08 */ OSThreadQueue queueReceive;
    /* 0x10 */ OSMessage* msgArray;
    /* 0x14 */ s32 msgCount;
    /* 0x18 */ s32 firstIndex;
    /* 0x1C */ s32 usedCount;
}; // size 0x20

s32 fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags); // OSReceiveMessage
void fn_8004613C(OSThreadQueue* queue);                                // OSSleepThread

/* A JKRThread with a thread queue, the base of JASAudioThread */
typedef struct JASThread {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x4[0x2C];
    /* 0x30 */ OSMessageQueue mMessageQueue;
    /* 0x50 */ u8 unk_0x50[0x2C];
    /* 0x7C */ OSThreadQueue mThreadQueue;
    /* 0x84 */ u8 unk_0x84;
} JASThread; // size 0x88

typedef s16* (*JASMixCallback)(u32 count);

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern OSTime OSGetTime(void);
extern void OSInitThreadQueue(OSThreadQueue* queue);

extern JSUPtrLink* fn_80086E44(JSUPtrLink* self, s16 shouldDelete); // JSUPtrLink's destructor
extern JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 shouldDelete); // JSUPtrList's destructor
extern void dtor_80084580(void* ptr);                               // operator delete
extern void* fn_8008552C(void* self, JKRHeap* heap, u32 stackSize, s32 messageCount,
                         s32 priority); // JKRThread's constructor
extern s16 fn_80027E9C(s32 value);      // clamps to s16

void fn_80028DA8(s32 index, const char* name); // JASProbe::start
void fn_80028E14(s32 index);                   // JASProbe::stop

extern JKRHeap* lbl_8053A2C0;      // JASDram
extern void* lbl_80491898[];       // vtable
extern JASProbe* lbl_8052E1A8[16]; // JASProbe::sProbeTable
extern const char lbl_8045CB0C[];  // "MONO-MIX"
extern const char lbl_8045CB18[];  // "MONO(W)-MIX"
extern const char lbl_8053B0A0[7]; // "DSPMIX"
extern const char lbl_8053B0A8[7]; // "MIXING"

typedef struct JASLfo JASLfo;

extern u32 lbl_804918A8[10];      // updateDSP's history
extern u32 lbl_8053A304;          // sSubFrameCounter
extern u32 lbl_8053A310;          // updateDSP's old_time
extern s8 lbl_8053A314;           // guard of old_time
extern volatile s32 lbl_8053A318; // DSP mails left in this frame
extern JASLfo lbl_8052E318;       // JASLfo::sFreeRunLfo

u32 OSGetTick(void);
void fn_800280E8(void);
void fn_8002C1E8(void);
void fn_8002C454(void);
void fn_8002C47C(void);
void fn_8002CB9C(void);
BOOL fn_8002CC10(void);
void fn_8002CE70(void);
void fn_8002D6C8(JASLfo* self, f32 delta); // JASLfo::incCounter
f32 fn_8002A1F0(void);
u32 fn_8002A1F8(void);

typedef void (*AIDCallback)(void);

extern s16* lbl_804B2518[3]; // sDmaDacBuffer
extern u8 lbl_80539BC0;      // number of DSP DAC buffers
extern s16** lbl_8053A2E0;   // sDspDacBuffer
extern s32 lbl_8053A2E4;     // sDspDacWriteBuffer
extern s32 lbl_8053A2E8;     // sDspDacReadBuffer
extern s32 lbl_8053A2EC;     // sDspStatus
extern s32 lbl_8053A300;     // sOutputRate

void fn_80027B18(void* ptr, u32 size);                     // JASCalc::bzero
void* fn_80084514(u32 size, JKRHeap* heap, s32 alignment); // operator new[]
void fn_80040F90(void* addr, u32 size);                    // DCStoreRange
void fn_8002C1AC(void);                                    // JASChannel::initBankDisposeMsgQueue
void fn_8004F908(u8* stack);                               // AIInit
void fn_8004F538(u32 startAddr, u32 length);               // AIInitDMA
void fn_8004F6D8(u32 rate);                                // AISetDSPSampleRate
AIDCallback fn_8004F4F4(AIDCallback callback);             // AIRegisterDMACallback
void fn_80029A50(s32 outputRate);                          // JASDriver::setOutputRate
s32 fn_8002A200(void);                                     // JASDriver::getDacSize

extern JKRHeap* lbl_8053A8A8;                              // JKRHeap::sSystemHeap
JKRHeap* fn_80028C0C(void);                                // JASKernel::getSystemHeap
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment); // operator new
void fn_80027844(const void* src, void* dst, u32 size);    // JASCalc::bcopy

#pragma cplusplus on
inline void* operator new(u32 size, JKRHeap* heap, s32 alignment) {
    return fn_8008440C(size, heap, alignment);
}

class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    BOOL mLevel;
};

/* JASMemChunkPool<1024, JASThreadingModel::ObjectLevelLockable>, same as in text_80028268.c */
struct JASMemChunkPool {
    struct MemoryChunk {
        MemoryChunk(MemoryChunk* next) {
            mNextChunk = next;
            mUsedSize = 0;
            mChunks = 0;
        }
        u32 getFreeSize() { return sizeof(mBuffer) - mUsedSize; }
        void revive() { mUsedSize = 0; }
        void* alloc(u32 size) {
            u8* ptr = mBuffer + mUsedSize;
            mUsedSize += size;
            mChunks++;
            return ptr;
        }
        bool checkArea(void* ptr) { return mBuffer <= (u8*)ptr && (u8*)ptr < mBuffer + sizeof(mBuffer); }
        void free(void* ptr) { mChunks--; }
        bool isEmpty() { return mChunks == 0; }
        MemoryChunk* getNextChunk() { return mNextChunk; }
        void setNextChunk(MemoryChunk* chunk) { mNextChunk = chunk; }

        /* 0x00 */ MemoryChunk* mNextChunk;
        /* 0x04 */ u32 mUsedSize;
        /* 0x08 */ u32 mChunks;
        /* 0x0C */ u8 mBuffer[0x400];
    }; // size 0x40C

    bool createNewChunk() {
        if (mChunk != 0 && mChunk->isEmpty()) {
            mChunk->revive();
            return true;
        }
        MemoryChunk* chunk = mChunk;
        mChunk = new (fn_80028C0C(), 0) MemoryChunk(chunk);
        if (mChunk != 0) {
            return true;
        }
        mChunk = new (lbl_8053A8A8, 0) MemoryChunk(chunk);
        if (mChunk != 0) {
            return true;
        }
        mChunk = chunk;
        return false;
    }

    void* alloc(u32 size) {
        JASMutexLock lock(&mMutex);

        if (mChunk->getFreeSize() < size) {
            if (size > sizeof(mChunk->mBuffer)) {
                return 0;
            }
            if (!createNewChunk()) {
                return 0;
            }
        }
        return mChunk->alloc(size);
    }

    bool free(void* ptr) {
        JASMutexLock lock(&mMutex);
        MemoryChunk* chunk = mChunk;
        MemoryChunk* prevChunk = 0;

        while (chunk != 0) {
            if (chunk->checkArea(ptr)) {
                chunk->free(ptr);
                if (chunk != mChunk && chunk->isEmpty()) {
                    MemoryChunk* nextChunk = chunk->getNextChunk();
                    dtor_80084580(chunk);
                    prevChunk->setNextChunk(nextChunk);
                }
                return true;
            }
            prevChunk = chunk;
            chunk = chunk->getNextChunk();
        }
        return false;
    }

    /* 0x00 */ OSMutex mMutex;
    /* 0x18 */ MemoryChunk* mChunk;
}; // size 0x1C

/* JASTaskThread's queued command */
struct JASThreadCallStack {
    /* 0x0 */ void (*mCallback)(void*);
    /* 0x4 */ u32 mHasBuffer; /* the argument is stored in the command itself */
    /* 0x8 */ union {
        void* mArg;
        u8 mBuffer[4];
    };
};

/* JKRThread::sendMessage */
static inline BOOL JASThread_sendMessage(JASThread* self, OSMessage message) {
    return fn_80042F1C(&self->mMessageQueue, message, 0);
}

/* JKRThread::waitMessageBlock */
static inline OSMessage JASThread_waitMessageBlock(JASThread* self) {
    OSMessage message;
    fn_80042FE4(&self->mMessageQueue, &message, OS_MESSAGE_BLOCK);
    return message;
}

/* JKRThread::waitMessage */
static inline OSMessage JASThread_waitMessage(JASThread* self, BOOL* received) {
    OSMessage message;
    BOOL result = fn_80042FE4(&self->mMessageQueue, &message, 0);

    if (received != 0) {
        *received = result;
    }
    return message;
}
#pragma cplusplus reset

typedef struct JASMemChunkPool JASMemChunkPool;

JASMemChunkPool* fn_80028C14(void);              // JASKernel::getCommandHeap
void* fn_80085674(void* self, s16 shouldDelete); // JKRThread's destructor

#pragma cplusplus on
/* JASTaskThread::allocCallStack, with a copy of the message in the command */
static inline JASThreadCallStack* JASThread_allocCallStack(JASThreadCallback callback, const void* msg, u32 size) {
    u32 commandSize = size + 8;
    JASThreadCallStack* command = (JASThreadCallStack*)fn_80028C14()->alloc(commandSize);

    if (command == 0) {
        return 0;
    }
    command->mHasBuffer = TRUE;
    fn_80027844(msg, command->mBuffer, size);
    command->mCallback = callback;
    return command;
}

static JASThreadCallStack* JASThread_allocCallStack(JASThread* self, JASThreadCallback callback, const void* msg,
                                                    u32 size) {
    JASThreadCallStack* command;
    u32 commandSize = size + 8;

    command = (JASThreadCallStack*)fn_80028C14()->alloc(commandSize);
    if (command == 0) {
        return 0;
    }
    command->mHasBuffer = TRUE;
    fn_80027844(msg, command->mBuffer, size);
    command->mCallback = callback;
    return command;
}

/* JASTaskThread::allocCallStack, with a pointer */
static inline JASThreadCallStack* JASThread_allocCallStack(void (*callback)(void*), void* arg) {
    JASThreadCallStack* command = (JASThreadCallStack*)fn_80028C14()->alloc(sizeof(JASThreadCallStack));

    if (command == 0) {
        return 0;
    }
    command->mHasBuffer = FALSE;
    command->mArg = arg;
    command->mCallback = callback;
    return command;
}
#pragma cplusplus reset

JSUTree* fn_80028D24(JSUTree* self, s16 shouldDelete) {
    if (self != NULL) {
        if (self != NULL) {
            if (&self->mLink != NULL) {
                fn_80086E44(&self->mLink, 0);
            }
            if (&self->mList != NULL) {
                fn_80086EDC(&self->mList, 0);
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_80028D9C(void) {

}

s32 fn_80028DA0(s32 *arg0) {
    return *arg0;
}

/* JASProbe is probably a file of its own in the original: its functions are never inlined into the rest of this one. */
#pragma auto_inline off
#pragma cplusplus on
extern "C" void fn_80028DA8(s32 index, const char* name) {
    if (index < 16) {
        JASProbe* probe = lbl_8052E1A8[index];
        if (probe != NULL) {
            JASCriticalSection cs;
            probe->mName = name;
            probe->mStartTime = OSGetTime();
        }
    }
}

#pragma cplusplus on
extern "C" void fn_80028E14(s32 index) {
    if (index < 16) {
        JASProbe* probe = lbl_8052E1A8[index];
        if (probe != NULL) {
            JASCriticalSection cs;
            probe->mTime = (u32)OSGetTime() - probe->mStartTime;
            probe->mTime = probe->mTime / (OS_TIMER_CLOCK / 59.94f);
            if (probe->mMax < probe->mTime && probe->mCount > 100) {
                probe->mMax = probe->mTime;
            }
            probe->mAverage = probe->mAverage * 0.96f + probe->mTime * 0.04f;
            u32 slot = probe->mCount % 100;
            probe->mSum -= probe->mHistory[slot];
            probe->mHistory[slot] = probe->mTime;
            probe->mSum += probe->mTime;
            probe->mCount++;
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus reset
#pragma auto_inline reset

#pragma cplusplus on
/* JASReport */
extern "C" void fn_80028F54(const char* format, ...) {
    va_list args;

    if (lbl_8053A2D0 == 0) {
        return;
    }
    va_start(args, format);
    JASMutexLock lock(&lbl_804B2500);
    fn_8006B4E8(lbl_8053A2D0[lbl_8053A2DC], JASREPORT_LINE_SIZE, format, args);
    lbl_8053A2DC++;
    if (lbl_8053A2DC >= lbl_8053A2D4) {
        lbl_8053A2DC = 0;
    }
    if (lbl_8053A2D8 < lbl_8053A2D4) {
        lbl_8053A2D8++;
    }
    va_end(args);
}
#pragma cplusplus reset

u32 fn_80029050(const JKRArchive* archive, u16 id) {
    SDIFileEntry* fileEntry = fn_8007C674(archive, id);

    if (fileEntry == NULL) {
        return 0;
    }
    return fileEntry->dataSize;
}

#pragma cplusplus on
/* JASResArcLoader's loadResourceCallback */
extern "C" void fn_80029084(void* arg) {
    TLoadResInfo* info = (TLoadResInfo*)arg;
    u32 readSize = fn_8007CF9C(info->mArchive, info->mBuffer, info->mBufferSize, info->mID);

    if (info->mCallback != 0) {
        info->mCallback(readSize, info->mCallbackArg);
    }
    if (readSize == 0) {
        if (info->mMessageQueue != 0) {
            fn_80042F1C(info->mMessageQueue, (OSMessage)-1, OS_MESSAGE_BLOCK);
        }
    } else {
        if (info->mMessageQueue != 0) {
            fn_80042F1C(info->mMessageQueue, (OSMessage)0, OS_MESSAGE_BLOCK);
        }
    }
}

/* JASResArcLoader::loadResourceAsync */
extern "C" s32 fn_80029120(JKRArchive* archive, u16 id, void* buffer, u32 bufferSize, LoadResCallback callback,
                           void* callbackArg) {
    TLoadResInfo info(archive, id, buffer, bufferSize);

    info.mCallback = callback;
    info.mCallbackArg = callbackArg;
    return fn_80029300((JASThread*)fn_800282C0(), (JASThreadCallback)fn_80029084, &info, sizeof(info));
}
#pragma cplusplus reset

JASThread* fn_8002917C(JASThread* self, s32 priority, s32 messageCount, u32 stackSize) {
    fn_8008552C(self, lbl_8053A2C0, stackSize, messageCount, priority);
    self->vtable = lbl_80491898;
    self->unk_0x84 = FALSE;
    OSInitThreadQueue(&self->mThreadQueue);
    return self;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" JASThread* fn_800291DC(JASThread* self, s16 shouldDelete) {
    if (self != 0) {
        self->vtable = lbl_80491898;
        while (true) {
            BOOL received;
            OSMessage message = JASThread_waitMessage(self, &received);
            if (!received) {
                break;
            }
            fn_80028C14()->free(message);
        }
        fn_80085674(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" s32 fn_80029300(JASThread* self, JASThreadCallback callback, const void* msg, u32 size) {
    JASThreadCallStack* command = JASThread_allocCallStack(self, callback, msg, size);
    if (command == 0) {
        return 0;
    }
    s32 sent = fn_80042F1C(&self->mMessageQueue, command, 0);
    if (!sent) {
        fn_80028C14()->free(command);
    }
    return sent;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma use_lmw_stmw reset
#pragma cplusplus reset

extern "C" s32 fn_80029558(JASThread* self, void (*callback)(void*), void* arg) {
    JASThreadCallStack* command = JASThread_allocCallStack(callback, arg);
    if (command == 0) {
        return 0;
    }
    s32 sent = fn_80042F1C(&self->mMessageQueue, command, 0);
    if (!sent) {
        fn_80028C14()->free(command);
    }
    return sent;
}

#pragma cplusplus on
extern "C" void* fn_80029784(JASThread* self) {
    while (true) {
        JASThreadCallStack* command = (JASThreadCallStack*)JASThread_waitMessageBlock(self);
        if (self->unk_0x84) {
            fn_8004613C(&self->mThreadQueue);
        }
        if (command->mHasBuffer) {
            command->mCallback(command->mBuffer);
        } else {
            command->mCallback(command->mArg);
        }
        fn_80028C14()->free(command);
    }
}
#pragma cplusplus reset
extern "C" void fn_800298C8(AIDCallback callback) {
    fn_80029A50(0);
    s32 dacSize = fn_8002A200();
    u32 size = dacSize * 2;
    for (s32 i = 0; i < 3; i++) {
        lbl_804B2518[i] = (s16*)fn_80084514(dacSize * sizeof(s16), lbl_8053A2C0, 0x20);
        fn_80027B18(lbl_804B2518[i], size);
        fn_80040F90(lbl_804B2518[i], size);
    }
    lbl_8053A2E0 = (s16**)fn_80084514(lbl_80539BC0 * sizeof(s16*), lbl_8053A2C0, 0);
    for (s32 i = 0; i < lbl_80539BC0; i++) {
        lbl_8053A2E0[i] = (s16*)fn_80084514(fn_8002A200() * sizeof(s16), lbl_8053A2C0, 0x20);
        fn_80027B18(lbl_8053A2E0[i], size);
        fn_80040F90(lbl_8053A2E0[i], size);
    }
    lbl_8053A2E4 = lbl_80539BC0 - 1;
    lbl_8053A2E8 = 0;
    lbl_8053A2EC = 0;
    fn_8002C1AC();
    fn_8004F908(0);
    fn_8004F538((u32)lbl_804B2518[2], size);
    fn_8004F6D8(lbl_8053A300 != 0);
    fn_8004F4F4(callback);
}

#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

extern s32 lbl_8053A300;
typedef void (*JASMixFunc)(s16* buffer, u32 count, JASMixCallback callback);
typedef void (*JASDacCallback)(s16* buffer, u32 count);

void fn_8002A218(s16* buffer, u32 count, JASMixCallback callback); // JASDriver::mixMonoTrack
void fn_8002A2D8(s16* buffer, u32 count, JASMixCallback callback); // JASDriver::mixMonoTrackWide
void fn_8002A398(s16* buffer, u32 count, JASMixCallback callback); // JASDriver::mixExtraTrack
void fn_8002A478(s16* buffer, u32 count, JASMixCallback callback); // JASDriver::mixInterleaveTrack

#pragma readonly_strings on

/* sMixFuncs */
extern const JASMixFunc lbl_8045CAD0[4];
const JASMixFunc lbl_8045CAD0[4] = { fn_8002A218, fn_8002A2D8, fn_8002A398, fn_8002A478 };

extern s16* lbl_804B2518[3];             // sDmaDacBuffer
extern s32 lbl_8053A2EC;                 // sDspStatus
extern s16* lbl_8053A2F4;                // the buffer the next DMA plays
extern JASDacCallback lbl_8053A2F8;      // sDacCallbackFunc
extern u32 lbl_8053A308;                 // updateDac's dacp
extern s8 lbl_8053A30C;                  // guard of dacp

void fn_80029D08(s16* buffer, u32 count);    // JASDriver::readDspBuffer
void fn_8002A018(void);                      // JASDriver::finishDSPFrame
s32 fn_8002A200(void);                       // JASDriver::getDacSize
s32 fn_8002A20C(void);                       // JASDriver::getFrameSamples
void fn_80040F90(void* addr, u32 size);      // DCStoreRange
void fn_8004F538(u32 startAddr, u32 length); // AIInitDMA

void DCInvalidateRange(void* addr, u32 length);
void fn_80027770(const s16* s1, const s16* s2, s16* dst, u32 n); // JASCalc::imixcopy

typedef void (*JASSubFrameCallback)(s16* buffer, u32 count);

extern JASSubFrameCallback lbl_8053A2F0; // called after each DSP frame
void fn_8002CE0C(u32 subFrames, s16* left, s16* right); // JASDsp::syncFrame

extern JASMixCallback lbl_8053A2FC; // sMixCallback
extern s32 lbl_80539BC4;            // sMixMode
extern f32 lbl_80539BC8;
extern s32 lbl_80539BCC;
void fn_8004F5C0(void);
void fn_80029A10(void) {
    fn_8004F5C0();
}

void fn_8004F5D8(void);
void fn_80029A30(void) {
    fn_8004F5D8();
}

void fn_80029A50(s32 outputRate) {
    lbl_8053A300 = outputRate;
    if (outputRate == 0) {
        lbl_80539BCC = 7;
        lbl_80539BC8 = 32000.0f;
    } else {
        lbl_80539BCC = 10;
        lbl_80539BC8 = 48000.0f;
    }
    lbl_80539BC8 *= 1.0008897f;
}

#pragma cplusplus on
extern "C" void fn_80029A94(void) {
    if (!lbl_8053A30C) {
        lbl_8053A308 = 0;
        lbl_8053A30C = 1;
    }
    s16* playing = lbl_8053A2F4;
    lbl_8053A2F4 = 0;
    if (playing != 0) {
        fn_8004F538((u32)playing, fn_8002A200() * 2);
    }
    u32 frameSamples = fn_8002A20C();
    fn_80029D08(lbl_804B2518[lbl_8053A308], frameSamples);
    if (lbl_8053A2EC == 0) {
        fn_8002A018();
    }
    if (lbl_8053A2FC != 0) {
        lbl_8045CAD0[lbl_80539BC4](lbl_804B2518[lbl_8053A308], frameSamples, lbl_8053A2FC);
    }
    {
        JASCriticalSection cs;
        fn_80040F90(lbl_804B2518[lbl_8053A308], fn_8002A200() * 2);
    }
    lbl_8053A2F4 = lbl_804B2518[lbl_8053A308];
    lbl_8053A308++;
    if (lbl_8053A308 >= 3) {
        lbl_8053A308 = 0;
    }
    if (lbl_8053A2F8 != 0) {
        lbl_8053A2F8(lbl_8053A2F4, fn_8002A20C());
    }
}
#pragma cplusplus reset

#pragma push
/* JASDriver::updateDSP */
void fn_80029BF0(void) {
    u32 tick;
    u32 elapsed;
    u32 subFrames;
    u32 remaining;

    fn_80028DA8(3, "SFR-UPDATE");
    fn_8002CE70();
    fn_800280E8();
    fn_8002C47C();
    if (!lbl_8053A314) {
        lbl_8053A310 = 0;
        lbl_8053A314 = 1;
    }
    tick = OSGetTick();
    elapsed = tick - lbl_8053A310;
    lbl_8053A310 = tick;
    subFrames = fn_8002A1F8();
    remaining = lbl_8053A318;
    lbl_804918A8[subFrames - remaining] = elapsed;
    if (subFrames != remaining && (f32)lbl_804918A8[0] / (f32)elapsed < 1.1f) {
        fn_80028F54("kill DSP channel");
        fn_8002CC10();
    }
    fn_8002C1E8();
    fn_8002CB9C();
    fn_8002C454();
    fn_8002D6C8(&lbl_8052E318, 32028.5f / fn_8002A1F0());
    fn_80028E14(3);
    lbl_8053A304++;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80029D08(s16* buffer, u32 count) {
    s32 next = lbl_8053A2E8 + 1;

    if (next == lbl_80539BC0) {
        next = 0;
    }
    if (next == lbl_8053A2E4 && lbl_80539BC0 >= 3) {
        /* The DSP is late: hold the last sample of each channel. */
        s16 right = lbl_8053A2E0[lbl_8053A2E8][count / 2 - 1];
        s16 left = lbl_8053A2E0[lbl_8053A2E8][count - 1];

        for (u32 i = 0; i < count; i++) {
            lbl_8053A2E0[lbl_8053A2E8][i] = right;
        }
        for (u32 i = count; i < count * 2; i++) {
            lbl_8053A2E0[lbl_8053A2E8][i] = left;
        }
    } else {
        lbl_8053A2E8 = next;
        DCInvalidateRange(lbl_8053A2E0[lbl_8053A2E8], count * 4);
    }
    fn_80027770(lbl_8053A2E0[lbl_8053A2E8] + count, lbl_8053A2E0[lbl_8053A2E8], buffer, count);
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_8002A018(void) {
    s32 next;
    u32 samples;
    s16* buffer;

    next = lbl_8053A2E4 + 1;
    if (next == lbl_80539BC0) {
        next = 0;
    }
    if (next == lbl_8053A2E8) {
        lbl_8053A2EC = 0;
        return;
    }
    lbl_8053A2E4 = next;
    lbl_8053A318 = fn_8002A1F8();
    fn_80028DA8(7, "DSP-MAIN");
    samples = fn_8002A20C();
    buffer = lbl_8053A2E0[lbl_8053A2E4];
    fn_8002CE0C(fn_8002A1F8(), buffer, buffer + samples);
    lbl_8053A2EC = 1;
    fn_80029BF0();
    if (lbl_8053A2F0 != NULL) {
        lbl_8053A2F0(lbl_8053A2E0[lbl_8053A2E4], samples);
    }
}

#pragma pop
/* JASDriver::registerMixCallback */
void fn_8002A1E4(JASMixCallback callback, s32 mixMode) {
    lbl_8053A2FC = callback;
    lbl_80539BC4 = mixMode;
}

f32 fn_8002A1F0(void) {
    return lbl_80539BC8;
}

u32 fn_8002A1F8(void) {
    return lbl_80539BCC;
}

s32 fn_8002A200(void) {
    return lbl_80539BCC * 0xA0;
}

s32 fn_8002A20C(void) {
    return lbl_80539BCC * 0x50;
}

#pragma push
#pragma dont_inline on
void fn_8002A218(s16* buffer, u32 count, JASMixCallback callback) {
    s16* src;
    s16* dst = buffer;
    u32 i;

    fn_80028DA8(5, lbl_8045CB0C);
    src = callback(count);
    if (src != NULL) {
        fn_80028E14(5);
        for (i = count; i != 0; i--) {
            dst[0] = fn_80027E9C(dst[0] + src[0]);
            dst[1] = fn_80027E9C(dst[1] + src[0]);
            dst += 2;
            src++;
        }
    }
}

void fn_8002A2D8(s16* buffer, u32 count, JASMixCallback callback) {
    s16* src;
    s16* dst = buffer;
    u32 i;

    fn_80028DA8(5, lbl_8045CB18);
    src = callback(count);
    if (src != NULL) {
        fn_80028E14(5);
        for (i = count; i != 0; i--) {
            s32 right;
            dst[0] = fn_80027E9C(dst[0] + src[0]);
            right = dst[1];
            right -= src[0];
            dst[1] = fn_80027E9C(right);
            dst += 2;
            src++;
        }
    }
}

void fn_8002A398(s16* buffer, u32 count, JASMixCallback callback) {
    s16* right;
    s16* dst;
    s16* left;
    u32 samples;
    u32 i;

    fn_80028DA8(5, lbl_8053B0A0);
    right = callback(count);
    if (right != NULL) {
        fn_80028E14(5);
        fn_80028DA8(6, lbl_8053B0A8);
        dst = buffer;
        samples = lbl_80539BCC * 0x50;
        left = right + samples;
        for (i = count; i != 0; i--) {
            dst[0] = fn_80027E9C(dst[0] + left[0]);
            dst[1] = fn_80027E9C(dst[1] + right[0]);
            dst += 2;
            left++;
            right++;
        }
        fn_80028E14(6);
    }
}

void fn_8002A478(s16* buffer, u32 count, JASMixCallback callback) {
    s16* track = callback(count);

    if (track != NULL) {
        s16* dst = buffer;
        s16* src = track;
        u32 i;
        for (i = count * 2; i != 0; i--) {
            dst[0] = fn_80027E9C(dst[0] + src[0]);
            dst++;
            src++;
        }
    }
}
#pragma pop
