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

extern void fn_8002A7F0(void* thread);                          // JASAudioThread::stop
extern void fn_8002C308(f32 level);                             // JASDriver::setDSPLevel
extern f32 fn_8002C330(void);                                   // JASDriver::getDSPLevel
extern u8 fn_8002C3EC(JASDriverCallback callback, void* data);  // JASDriver::registerSubFrameCallback
extern void fn_8002C5A8(JASDSPChannel* channel);                // JASDSPChannel::drop
extern JASDSPChannel* fn_8002CD70(u32 index);                   // JASDSPChannel::getHandle

extern void* lbl_8053A2A8;

s32 fn_8002A66C(void* data);

JASAudioReseter* fn_8002A55C(JASAudioReseter* self) {
    self->mFadeCount = 0;
    self->mIsDone = 1;
    self->mStopThread = 0;
    self->mDSPLevel = fn_8002C330();
    return self;
}

#pragma cplusplus on
extern "C" s32 fn_8002A5A4(JASAudioReseter* self, u32 fadeCount, u8 stopThread) {
    if (self->mIsDone == 0) {
        return 0;
    }
    self->mStopThread = stopThread;

    JASCriticalSection cs;
    if (!fn_8002C3EC(fn_8002A66C, self)) {
        return 0;
    }
    self->mDSPLevel = fn_8002C330();
    self->mFadeCount = fadeCount;
    self->mIsDone = 0;
    return 1;
}
#pragma cplusplus reset

void fn_8002A640(JASAudioReseter* self) {
    fn_8002C308(self->mDSPLevel);
}

s32 fn_8002A664(JASAudioReseter* self) {
    return self->mIsDone;
}

s32 fn_8002A66C(void* data) {
    JASAudioReseter* self = (JASAudioReseter*)data;
    JASDSPChannel* channel;
    u32 fadeCount;
    u32 i;

    if (self->mFadeCount == 0) {
        for (i = 0; i < 64; i++) {
            channel = fn_8002CD70(i);
            if ((u8)channel->mStatus == 0) {
                fn_8002C5A8(channel);
            }
        }
        if (self->mStopThread) {
            fn_8002A7F0(lbl_8053A2A8);
        }
        self->mIsDone = 1;
        return -1;
    }

    self->mFadeCount--;
    fadeCount = self->mFadeCount;
    fn_8002C308(fn_8002C330() * fadeCount / (fadeCount + 1));
    return 0;
}

