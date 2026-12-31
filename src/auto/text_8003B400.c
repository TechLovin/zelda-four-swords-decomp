/* Functions from 0x8003B400 to 0x8003B6A8, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio setup code, written in C: the class layouts below are its members. */
typedef struct JKRHeap JKRHeap;

typedef struct JASMemChunk {
    /* 0x00 */ struct JASMemChunk* mNext;
} JASMemChunk;

typedef struct JASGenericMemPool {
    /* 0x00 */ JASMemChunk* mFreeList;
    /* 0x04 */ s32 mFreeCount;
    /* 0x08 */ s32 mTotalCount;
    /* 0x0C */ u32 mUsedMax;
} JASGenericMemPool; // size 0x10

/* Parameters for starting JAS, the low-level driver. */
typedef struct JAU_JASInitializer {
    /* 0x00 */ u32 unk_0x0;
    /* 0x04 */ u32 unk_0x4;
    /* 0x08 */ u32 unk_0x8;
    /* 0x0C */ s32 mAudioThreadPriority;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C; /* object count of the pool lbl_804B21BC */
    /* 0x20 */ s32 unk_0x20; /* object count of the pool lbl_804B21AC */
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ f32 unk_0x2C;
    /* 0x30 */ u32 unk_0x30;
} JAU_JASInitializer; // size 0x34

/* Object counts of the sound interface's memory pools. */
typedef struct JAU_JAIInitializer {
    /* 0x00 */ s32 unk_0x0; /* pool lbl_804B222C */
    /* 0x04 */ s32 unk_0x4; /* pool lbl_804B221C */
    /* 0x08 */ s32 unk_0x8; /* pool lbl_804B21FC */
    /* 0x0C */ s32 unk_0xC; /* pool lbl_804B220C */
} JAU_JAIInitializer; // size 0x10

extern JASGenericMemPool lbl_804B21FC;
extern JASGenericMemPool lbl_804B220C;
extern JASGenericMemPool lbl_804B221C;
extern JASGenericMemPool lbl_804B222C;
extern JKRHeap* lbl_8053A2C0; /* JASDram */
extern const f32 lbl_8053B2A8; /* 1.0f */

void fn_800289FC(JASGenericMemPool* self, u32 size, s32 count); /* JASGenericMemPool::newMemPool */
s32 fn_80083A3C(JKRHeap* heap);                                 /* JKRHeap::getFreeSize */

typedef struct JKRThread JKRThread;
typedef struct JKRThreadSwitch JKRThreadSwitch;

/* Only the audio memory block is used here. */
typedef struct JKRAram {
    /* 0x00 */ u8 unk_0x0[0x7C];
    /* 0x7C */ u32 mAudioMemoryPtr;
    /* 0x80 */ u32 mAudioMemorySize;
    /* 0x84 */ u8 unk_0x84[0x20];
} JKRAram; // size 0xA4

extern JASGenericMemPool lbl_804B21AC;
extern JASGenericMemPool lbl_804B21BC; /* JASTrack's pool */
extern JKRThread* lbl_8053A2A8;        /* JASGlobalInstance<JASAudioThread>::sInstance */
extern JKRAram* lbl_8053A7A0;          /* JKRAram::sAramObject */
extern JKRThreadSwitch* lbl_8053A8D0;  /* JKRThreadSwitch::sManager */

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
JKRThread* fn_800282C0(void);                               /* JASDvd::getThreadPointer */
s32 fn_800282C8(s32 priority, s32 msgCount, u32 stackSize); /* JASDvd::createThread */
void fn_80028AFC(JKRHeap* heap, u32 size);                  /* JASKernel::setupRootHeap */
void fn_80028C1C(u32 base, u32 size);                       /* JASKernel::setupAramHeap */
void fn_8002A740(s32 priority);                             /* JASAudioThread::create */
void fn_8002C308(f32 level);                                /* JASDriver::setDSPLevel */
void fn_8002C350(u32 mode);                                 /* JASDriver::setOutputMode */
void fn_80030EF8(u32 path);
void fn_8003189C(u32 blockSize, u32 channelMax);
u32 fn_80044B94(void); /* OSGetSoundMode */
JKRThread* fn_80085880(JKRThreadSwitch* self, JKRThread* thread, s32 threadId); /* JKRThreadSwitch::enter */

#pragma cplusplus on
/* JSystem's scoped interrupt lock. */
class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    /* 0x00 */ BOOL mLevel;
};

/* JKRThreadSwitch::getManager */
static inline JKRThreadSwitch* JKRThreadSwitch_getManager() {
    return lbl_8053A8D0;
}

/* JASMemPool_MultiThreaded<T>::newMemPool */
static inline void JASMemPool_newMemPool(JASGenericMemPool* self, u32 size, s32 count) {
    JASCriticalSection lock;
    fn_800289FC(self, size, count);
}
#pragma cplusplus reset

void fn_8003B400(JAU_JASInitializer* self) {
    self->unk_0x0 = 0;
    self->unk_0x4 = 0;
    self->unk_0x14 = -1;
    self->unk_0x18 = -1;
    self->unk_0x8 = 0x1000;
    self->mAudioThreadPriority = 3;
    self->unk_0x10 = 2;
    self->unk_0x1C = 0x80;
    self->unk_0x2C = lbl_8053B2A8;
    self->unk_0x24 = 0x2760;
    self->unk_0x28 = 2;
    self->unk_0x20 = 0;
    self->unk_0x30 = 0;
}

#pragma cplusplus on
extern "C" void fn_8003B458(JAU_JASInitializer* self, JKRHeap* heap) {
    if (lbl_8053A2A8 == NULL && fn_800282C0() == NULL) {
        fn_80028AFC(heap, self->unk_0x8);
        if (self->unk_0x0 == 0) {
            self->unk_0x0 = lbl_8053A7A0->mAudioMemoryPtr;
        }
        if (self->unk_0x4 == 0) {
            self->unk_0x4 = lbl_8053A7A0->mAudioMemorySize;
        }
        fn_80028C1C(self->unk_0x0, self->unk_0x4);
        JASMemPool_newMemPool(&lbl_804B21BC, 0x250, self->unk_0x1C);
        if (self->unk_0x20 > 0) {
            JASMemPool_newMemPool(&lbl_804B21AC, 0x50, self->unk_0x20);
        }
        fn_800282C8(self->mAudioThreadPriority, 0x80, 0x1000);
        fn_8002A740(self->unk_0x10);

        JKRThreadSwitch* threadSwitch = JKRThreadSwitch_getManager();
        if (threadSwitch != NULL) {
            s32 threadId = self->unk_0x14;
            if (threadId >= 0) {
                fn_80085880(threadSwitch, fn_800282C0(), threadId);
            }
            threadId = self->unk_0x18;
            if (threadId >= 0) {
                fn_80085880(threadSwitch, lbl_8053A2A8, threadId);
            }
        }
        fn_8002C308(self->unk_0x2C);
        fn_8003189C(self->unk_0x24, self->unk_0x28);
    }
    if (self->unk_0x30 != 0) {
        fn_80030EF8(self->unk_0x30);
    }
    switch (fn_80044B94()) {
    case 0:
        fn_8002C350(0);
        break;
    case 1:
        fn_8002C350(1);
        break;
    }
}
#pragma cplusplus reset
void fn_8003B5FC(JAU_JAIInitializer* self) {
    self->unk_0x0 = 100;
    self->unk_0x4 = 4;
    self->unk_0x8 = 2;
    self->unk_0xC = 16;
}

void fn_8003B620(JAU_JAIInitializer* self) {
    fn_80083A3C(lbl_8053A2C0);
    fn_800289FC(&lbl_804B21FC, 0x2C8, self->unk_0x8);
    fn_800289FC(&lbl_804B221C, 0x3B4, self->unk_0x4);
    fn_800289FC(&lbl_804B222C, 0x340, self->unk_0x0);
    fn_800289FC(&lbl_804B220C, 0x64, self->unk_0xC);
    fn_80083A3C(lbl_8053A2C0);
}

