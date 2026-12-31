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

