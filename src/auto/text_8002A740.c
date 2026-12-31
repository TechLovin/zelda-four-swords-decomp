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

typedef struct JASAudioThread {
    /* 0x00 */ u8 unk_0x0[0x30];
    /* 0x30 */ OSMessageQueue mMessageQueue;
} JASAudioThread;

/* Messages the audio thread's loop handles */
#define AUDIOMSG_DMA 0
#define AUDIOMSG_STOP 2

#define OS_MESSAGE_NOBLOCK 0

extern void fn_80028DA8(s32 index, const char* name);                          // JASProbe::start
extern void fn_80028E14(s32 index);                                            // JASProbe::stop
extern BOOL fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags); // OSSendMessage

extern const char lbl_8045CB28[]; // "UPDATE-DAC"

extern BOOL fn_800430C0(OSMessageQueue* queue, OSMessage message, s32 flags); // OSJamMessage

void fn_8002A7F0(JASAudioThread* self);                         // JASAudioThread::stop
extern void fn_8002C308(f32 level);                             // JASDriver::setDSPLevel
extern f32 fn_8002C330(void);                                   // JASDriver::getDSPLevel
extern u8 fn_8002C3EC(JASDriverCallback callback, void* data);  // JASDriver::registerSubFrameCallback
extern void fn_8002C5A8(JASDSPChannel* channel);                // JASDSPChannel::drop
extern JASDSPChannel* fn_8002CD70(u32 index);                   // JASDSPChannel::getHandle

extern void* lbl_8053A2A8;

s32 fn_8002A66C(void* data);

void fn_8002A7F0(JASAudioThread* self) {
    fn_800430C0(&self->mMessageQueue, (OSMessage)AUDIOMSG_STOP, OS_MESSAGE_BLOCK);
}

void fn_8002A958(void) {
    JASAudioThread* thread = lbl_8053A2A8;

    fn_80028E14(4);
    fn_80028DA8(4, lbl_8045CB28);
    fn_80042F1C(&thread->mMessageQueue, (OSMessage)AUDIOMSG_DMA, OS_MESSAGE_NOBLOCK);
}

