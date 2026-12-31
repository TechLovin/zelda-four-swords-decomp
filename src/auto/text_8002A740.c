/* Functions from 0x8002A55C to 0x8002AAA0, found by decomp-toolkit. */
#include "common.h"

/* JAudio2's JASAudioReseter */
typedef struct JASAudioReseter {
    /* 0x00 */ u32 mFadeCount;
    /* 0x04 */ f32 mDSPLevel;
    /* 0x08 */ s32 mIsDone;
    /* 0x0C */ u8 mStopThread;
} JASAudioReseter; // size 0x10

/* JAudio2's JASDSPChannel */
typedef struct JASDSPChannel {
    /* 0x00 */ s32 mStatus;
} JASDSPChannel;

typedef s32 (*JASDriverCallback)(void* data);

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);

#pragma cplusplus on
class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    BOOL mLevel;
};
#pragma cplusplus reset

typedef void* OSMessage;

typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x0[0x20];
} OSMessageQueue; // size 0x20

#define OS_MESSAGE_BLOCK 1

typedef struct JKRHeap JKRHeap;
typedef struct OSThread OSThread;

typedef struct OSThreadQueue {
    /* 0x0 */ OSThread* head;
    /* 0x4 */ OSThread* tail;
} OSThreadQueue; // size 0x8

#pragma cplusplus on
struct JKRThread {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x4[0x28];
    /* 0x2C */ OSThread* mThreadRecord;
    /* 0x30 */ OSMessageQueue mMessageQueue;
    /* 0x50 */ u8 unk_0x50[0x24];
    /* 0x74 */ JKRHeap* mCurrentHeap;
    /* 0x78 */ u32 unk_0x78;

    inline JKRThread(JKRHeap* heap, u32 stackSize, s32 messageCount, s32 priority);
}; // size 0x7C

extern "C" void* lbl_8053A2A8;   // JASGlobalInstance<JASAudioThread>::sInstance
extern "C" JKRHeap* lbl_8053A2C0; // JASDram
extern "C" void* lbl_804918D0[]; // JASAudioThread's vtable
extern "C" void OSInitThreadQueue(OSThreadQueue* queue);
extern "C" JKRThread* fn_8008552C(JKRThread* self, JKRHeap* heap, u32 stackSize, s32 messageCount,
                                  s32 priority); // JKRThread's constructor

inline JKRThread::JKRThread(JKRHeap* heap, u32 stackSize, s32 messageCount, s32 priority) {
    fn_8008552C(this, heap, stackSize, messageCount, priority);
}

template <typename T>
struct JASGlobalInstance {
    JASGlobalInstance() { lbl_8053A2A8 = getInstance(); }
    T* getInstance() { return (T*)this; }
};

struct JASAudioThread : public JKRThread, public JASGlobalInstance<JASAudioThread> {
    /* 0x7C */ OSThreadQueue mThreadQueue;
    /* 0x84 */ u8 unk_0x84;

    JASAudioThread(s32 priority) : JKRThread(lbl_8053A2C0, 0x1000, 0x10, priority) {
        vtable = lbl_804918D0;
        unk_0x84 = FALSE;
        OSInitThreadQueue(&mThreadQueue);
    }
}; // size 0x88
#pragma cplusplus reset

typedef struct JKRThread JKRThread;
typedef struct JASAudioThread JASAudioThread;

extern void OSInitThreadQueue(OSThreadQueue* queue);
extern s32 fn_80045D44(OSThread* thread);                                     // OSResumeThread
extern u32 fn_80051CC4(void);                                                 // DSPCheckMailFromDSP
extern u32 fn_80051CD4(void);                                                 // DSPReadMailFromDSP
extern void fn_8002CDEC(u16 mail);                                            // JASDsp::finishWork

extern void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);             // operator new
extern void dtor_80084580(void* ptr);                                         // operator delete
extern JKRThread* fn_8008552C(JKRThread* self, JKRHeap* heap, u32 stackSize, s32 messageCount,
                              s32 priority);                                  // JKRThread's constructor
extern JKRThread* fn_80085674(JKRThread* self, s16 shouldDelete);             // JKRThread's destructor

extern JKRHeap* lbl_8053A2C0; // JASDram
extern JKRHeap* lbl_8053A8A8; // JKRHeap::sSystemHeap
extern JKRHeap* lbl_8053A8AC; // JKRHeap::sCurrentHeap
extern void* lbl_804918D0[];  // JASAudioThread's vtable

/* Messages the audio thread's loop handles */
#define AUDIOMSG_DMA 0
#define AUDIOMSG_DSP 1
#define AUDIOMSG_STOP 2

#define OS_MESSAGE_NOBLOCK 0

extern void fn_80028DA8(s32 index, const char* name);                          // JASProbe::start
extern void fn_80028E14(s32 index);                                            // JASProbe::stop
extern BOOL fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags); // OSSendMessage

extern const char lbl_8045CB28[]; // "UPDATE-DAC"

extern BOOL fn_800430C0(OSMessageQueue* queue, OSMessage message, s32 flags); // OSJamMessage
extern BOOL fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags); // OSReceiveMessage
extern void fn_8004613C(OSThreadQueue* queue);                                 // OSSleepThread
extern void fn_80045A04(void* val);                                            // OSExitThread

/* JAudio2's JASGenericMemPool */
typedef struct JASGenericMemPool {
    /* 0x0 */ void* mFreeList;
    /* 0x4 */ s32 mFreeCount;
    /* 0x8 */ s32 mTotalCount;
    /* 0xC */ u32 mUsedMax;
} JASGenericMemPool; // size 0x10

extern JASGenericMemPool lbl_804B21CC; // JASChannel's memory pool
extern volatile s32 lbl_8053A318;      // DSP mails left in this frame
extern const char lbl_8053B0B8[8];     // "SFR_DSP"

extern void fn_800289FC(JASGenericMemPool* self, u32 size, s32 count); // JASGenericMemPool::newMemPool
extern void fn_800298C8(void (*callback)(void));
extern void fn_80029A10(void);
extern void fn_80029A30(void);
extern void fn_80029A94(void);
extern void fn_80029BF0(void);
extern void fn_8002A018(void);
extern void fn_8002C4A4(void);
extern void fn_8002C630(void);
extern void fn_8002CD80(void (*callback)(void));
extern void fn_8002CE98(void);

void fn_8002A958(void); // the DMA callback
void fn_8002A9A8(void); // the DSP callback

void fn_8002A7F0(JASAudioThread* self);                         // JASAudioThread::stop
extern void fn_8002C308(f32 level);                             // JASDriver::setDSPLevel
extern f32 fn_8002C330(void);                                   // JASDriver::getDSPLevel
extern u8 fn_8002C3EC(JASDriverCallback callback, void* data);  // JASDriver::registerSubFrameCallback
extern void fn_8002C5A8(JASDSPChannel* channel);                // JASDSPChannel::drop
extern JASDSPChannel* fn_8002CD70(u32 index);                   // JASDSPChannel::getHandle

extern void* lbl_8053A2A8; // JASGlobalInstance<JASAudioThread>::sInstance

#pragma cplusplus on
inline void* operator new(u32 size, JKRHeap* heap, s32 alignment) {
    return fn_8008440C(size, heap, alignment);
}

static inline void JKRThread_setCurrentHeap(JKRThread* self, JKRHeap* heap) {
    self->mCurrentHeap = heap ? heap : lbl_8053A8AC;
}
#pragma cplusplus reset

s32 fn_8002A66C(void* data);

#pragma cplusplus on
extern "C" void fn_8002A740(s32 priority) {
    JKRThread* thread = new (lbl_8053A2C0, 0) JASAudioThread(priority);

    JKRThread_setCurrentHeap(thread, lbl_8053A8A8);
    fn_80045D44(thread->mThreadRecord);
}
#pragma cplusplus reset

void fn_8002A7F0(JASAudioThread* self) {
    fn_800430C0(&self->mMessageQueue, (OSMessage)AUDIOMSG_STOP, OS_MESSAGE_BLOCK);
}

void fn_8002A958(void) {
    JASAudioThread* thread = lbl_8053A2A8;

    fn_80028E14(4);
    fn_80028DA8(4, lbl_8045CB28);
    fn_80042F1C(&thread->mMessageQueue, (OSMessage)AUDIOMSG_DMA, OS_MESSAGE_NOBLOCK);
}

void fn_8002A9A8(void) {
    JASAudioThread* thread = (JASAudioThread*)lbl_8053A2A8;
    u32 mail;

    while (fn_80051CC4() == 0) {
    }
    mail = fn_80051CD4();
    if (mail >> 16 == 0xF355) {
        if ((mail & 0xFF00) == 0xFF00) {
            fn_80042F1C(&thread->mMessageQueue, (OSMessage)AUDIOMSG_DSP, OS_MESSAGE_NOBLOCK);
        } else {
            fn_8002CDEC(mail);
        }
    }
}
#pragma cplusplus on

extern "C" JASAudioThread* fn_8002AA14(JASAudioThread* self, s16 shouldDelete) {
    if (self != NULL) {
        JASGlobalInstance<JASAudioThread>& instance = *self;

        self->vtable = lbl_804918D0;
        if (&instance != NULL && lbl_8053A2A8 == self->getInstance()) {
            lbl_8053A2A8 = NULL;
        }
        fn_80085674(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

