/* Functions from 0x8002AAF8 to 0x8002C2B0, found by decomp-toolkit. */
#include "common.h"

/* JAudio2's JASDSPChannel */
typedef struct JASDSPChannel JASDSPChannel;

/* JAudio2's JASOscillator::Data */
typedef struct JASOscillatorData {
    /* 0x00 */ s32 mTarget;
    /* 0x04 */ u8 unk_0x4[0x18 - 0x4];
} JASOscillatorData; // size 0x18

/* JAudio2's JASOscillator */
typedef struct JASOscillator {
    /* 0x00 */ const JASOscillatorData* mData;
    /* 0x04 */ f32 unk_0x4;
    /* 0x08 */ f32 unk_0x8;
    /* 0x0C */ f32 unk_0xC;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ u16 unk_0x14;
    /* 0x16 */ u16 mDirectRelease;
    /* 0x18 */ u8 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
} JASOscillator; // size 0x20

/* A JASMemPool */
typedef struct GlobalObject GlobalObject;

/* JAudio2's JASDsp::TChannel */
typedef struct JASDspTChannel {
    /* 0x000 */ u8 unk_0x0[0x66];
    /* 0x066 */ u16 unk_0x66;
    /* 0x068 */ u8 unk_0x68[0x180 - 0x68];
} JASDspTChannel; // size 0x180

typedef s32 (*JASDSPChannelCallback)(s32 type, JASDspTChannel* channel, void* data);

extern GlobalObject lbl_804B21CC;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);

extern void fn_80028AD8(GlobalObject* pool, void* ptr, u32 size);                               // JASGenericMemPool::free
extern void fn_8002C588(JASDSPChannel* channel);                                                // JASDSPChannel::free
extern void fn_8002C598(JASDSPChannel* channel);                                                // JASDSPChannel::play
extern void fn_8002C5A8(JASDSPChannel* channel);                                                // JASDSPChannel::drop
extern JASDSPChannel* fn_8002C6B4(u8 priority, JASDSPChannelCallback callback, void* data);     // JASDSPChannel::alloc
extern JASDSPChannel* fn_8002C790(u8 priority, JASDSPChannelCallback callback, void* data);     // JASDSPChannel::allocForce
extern void fn_8002C874(JASDSPChannel* channel, u8 priority);                                   // JASDSPChannel::setPriority
extern void fn_8002D7BC(JASOscillator* osc, const void* data);                                  // JASOscillator::initStart
extern void fn_8002D8D4(JASOscillator* osc);                                                    // JASOscillator::release

typedef void* OSMessage;

typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x0[0x20];
} OSMessageQueue; // size 0x20

#define OS_MESSAGE_NOBLOCK 0
#define BANK_DISPOSE_MSG_COUNT 16

extern void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count);  // OSInitMessageQueue
extern BOOL fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags); // OSReceiveMessage

extern OSMessageQueue lbl_8052E1E8;                    // JASChannel::sBankDisposeMsgQueue
extern OSMessage lbl_8052E298[BANK_DISPOSE_MSG_COUNT]; // JASChannel::sBankDisposeMsg
extern OSMessage lbl_8052E2D8[BANK_DISPOSE_MSG_COUNT]; // JASChannel::sBankDisposeList
extern s32 lbl_8053A320;                               // JASChannel::sBankDisposeListSize

s32 fn_8002B18C(s32 type, JASDspTChannel* dspChannel, void* data);

#pragma cplusplus on
class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    BOOL mLevel;
};

/* JAudio2's JASLfo */
typedef struct JASLfo {
    /* 0x00 */ u32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ f32 mPhase;
    /* 0x0C */ f32 mDepth;
    /* 0x10 */ f32 mPitch;
    /* 0x14 */ u16 mDelay;
    /* 0x16 */ u16 mDelayCounter;
} JASLfo; // size 0x18

typedef struct JASWaveInfo {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 mBaseKey;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ s32 mOffsetStart;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ const u32* unk_0x24; // 0 once the wave is unloaded
} JASWaveInfo; // size 0x28

typedef struct JASChannelParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mPitch;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
} JASChannelParams; // size 0x18

typedef struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 unk_0x10;
} JASSoundParams; // size 0x14

extern const f32 lbl_8053B0C0; // 1.0f
extern const f32 lbl_8053B0C4; // 0.0f
extern const f32 lbl_8053B0C8; // 0.5f
extern const u32 lbl_80539BD8[2];

extern "C" {
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); // __construct_array
void fn_8002D604(JASLfo* self);                                              // JASLfo::JASLfo
void fn_8002D78C(JASOscillator* self);                                       // JASOscillator::JASOscillator
}

/* JAudio2's JASChannel */
class JASChannel {
public:
    typedef void (*Callback)(u32 type, JASChannel* channel, JASDspTChannel* dspChannel, void* data);

    ~JASChannel() {
        if (mDspChannel) {
            fn_8002C5A8(mDspChannel);
        }
        if (mCallback) {
            mCallback(2, this, 0, mCallbackData);
        }
    }

    static void operator delete(void* ptr, unsigned long size) {
        JASCriticalSection cs;
        fn_80028AD8(&lbl_804B21CC, ptr, size);
    }

    /* 0x000 */ s32 mStatus;
    /* 0x004 */ u8 unk_0x4;
    /* 0x008 */ JASDSPChannel* mDspChannel;
    /* 0x00C */ Callback mCallback;
    /* 0x010 */ void* mCallbackData;
    /* 0x014 */ u32 unk_0x14; // updates left until callback type 3
    /* 0x018 */ void* mBankDisposeID;
    /* 0x01C */ JASOscillator mOscillators[2];
    /* 0x05C */ JASLfo mVibrate;
    /* 0x074 */ JASLfo mTremolo;
    /* 0x08C */ u16 mMixConfig[6];
    /* 0x098 */ u16 mPriority;
    /* 0x09C */ JASChannelParams mParams;
    /* 0x0B4 */ JASSoundParams mSoundParams;
    /* 0x0C8 */ s16 mKey;
    /* 0x0CA */ u16 mVelocity;
    /* 0x0CC */ f32 mKeySweep;
    /* 0x0D0 */ f32 mKeySweepTarget;
    /* 0x0D4 */ u32 mKeySweepCount;
    /* 0x0D8 */ u32 mSkipSamples;
    /* 0x0DC */ s32 mWaveType; // 0: wave, 2: oscillator
    /* 0x0E0 */ JASWaveInfo mWaveInfo;
    /* 0x108 */ u32 mWaveAddress; // the oscillator's number if mWaveType is 2
}; // size 0x10C

extern "C" s32 fn_8002B26C(JASChannel* self, JASDspTChannel* dspChannel); // JASChannel::initialUpdateDSPChannel
extern "C" s32 fn_8002B6D4(JASChannel* self, JASDspTChannel* dspChannel); // JASChannel::updateDSPChannel

extern const f32 lbl_8053B100;
extern const f32 lbl_8053B104;

extern "C" {
u16 fn_8002C328(void); // JASDriver::getChannelLevel_dsp
u32 fn_8002C358(void); // JASDriver::getOutputMode
// JASDsp::TChannel::setAutoMixer
void fn_8002D374(JASDspTChannel* dspChannel, u16 volume, u8 pan, u8 dolby, u8 fxmix, u8 unused);
}

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries

/* JGeometry's TAngleConstant_<f32> */
struct TAngleConstant {
    static inline f32 RADIAN_DEG180() { return 3.1415927f; }
    static inline f32 RADIAN_DEG360() { return 6.2831855f; }
};

/* JMath's sine of an angle in radians */
static inline f32 JMASinRadian(f32 radian) {
    if (radian < 0.0f) {
        return -lbl_8052EBC0[(s32)(radian * (-2048.0f / TAngleConstant::RADIAN_DEG360())) & 0x7FF].sin;
    }
    return lbl_8052EBC0[(s32)(radian * (2048.0f / TAngleConstant::RADIAN_DEG360())) & 0x7FF].sin;
}

/* JAudio2's JASChannel::MixConfig */
typedef union JASMixConfig {
    u16 whole;
    struct {
        u8 upper;
        u8 lower0 : 4;
        u8 lower1 : 4;
    } parts;
} JASMixConfig; // size 0x2

/* JAudio2's JASCalc::clamp01 */
static inline f32 JASCalc_clamp01(f32 value) {
    if (value <= 0.0f) {
        return 0.0f;
    }
    if (value >= 1.0f) {
        return 1.0f;
    }
    return value;
}

/* what the oscillators and LFOs give a channel for one update (JAudio2's JASOscillator::EffectParams) */
typedef struct JASEffectParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mPitch;
    /* 0x08 */ f32 mPan;
    /* 0x0C */ f32 mFxmix;
    /* 0x10 */ f32 mDolby;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 mTremolo;
} JASEffectParams;

/* JAudio2's JASChannel::PanVector */
typedef struct JASPanVector {
    /* 0x0 */ f32 mSound;
    /* 0x4 */ f32 mEffect;
    /* 0x8 */ f32 mChannel;
} JASPanVector; // size 0xC

/* JAudio2's JASChannel::calcEffect */
static inline f32 JASChannel_calcEffect(const JASPanVector* vector) {
    return vector->mChannel + (vector->mSound + vector->mEffect);
}

/* JAudio2's JASChannel::calcPan */
static inline f32 JASChannel_calcPan(const JASPanVector* vector) {
    return (vector->mChannel - 0.5f) + (0.5f + (vector->mSound - 0.5f) + (vector->mEffect - 0.5f));
}

extern "C" {
f32 fn_80027D8C(f32 x);                                                // JASCalc::pow2
f32 fn_8002A1F0(void);                                                 // JASDriver::getDacRate
u8 fn_8002C260(JASChannel* self);                                      // JASChannel::checkBankDispose
void fn_8002D1E0(JASDspTChannel* dspChannel, const JASWaveInfo* info, u32 address, u32 startSample); // JASDsp::TChannel::setWaveInfo
void fn_8002D330(JASDspTChannel* dspChannel, u32 oscillator);          // JASDsp::TChannel::setOscInfo
void fn_8002D348(JASDspTChannel* dspChannel);                          // JASDsp::TChannel::initAutoMixer
void fn_8002D3A0(JASDspTChannel* dspChannel, u16 pitch);               // JASDsp::TChannel::setPitch
void fn_8002D3B8(JASDspTChannel* dspChannel, u8 index, s16 volume);    // JASDsp::TChannel::setMixerInitVolume
void fn_8002D3D8(JASDspTChannel* dspChannel, u8 index, s16 volume);    // JASDsp::TChannel::setMixerVolume
void fn_8002D404(JASDspTChannel* dspChannel, u8 pause);                // JASDsp::TChannel::setPauseFlag
void fn_8002D554(JASDspTChannel* dspChannel, u8 index, u8 bus);        // JASDsp::TChannel::setBusConnect
void fn_8002D6C8(JASLfo* self, f32 delta);                             // JASLfo::incCounter
void fn_8002D718(JASLfo* self);                                        // JASLfo::resetCounter
void fn_8002D860(JASOscillator* osc, f32 time);                        // JASOscillator::incCounter
f32 fn_8002D8BC(JASOscillator* osc);                                   // JASOscillator::getValue
void fn_8002D9D4(JASOscillator* osc);                                  // JASOscillator::update
}

/* JAudio2's JASOscillator::isRelease */
static inline u8 JASOscillator_isRelease(const JASOscillator* osc) {
    return osc->unk_0x1C == 3 || osc->unk_0x1C == 4;
}

/* JAudio2's JASChannel::effectOsc */
static inline void JASChannel_effectOsc(JASChannel* self, u32 index, JASEffectParams* params) {
    f32 value = fn_8002D8BC(&self->mOscillators[index]);
    switch (self->mOscillators[index].mData->mTarget) {
    case 1:
        params->mPitch *= value;
        break;
    case 0:
        params->mVolume *= value;
        break;
    case 2:
        value -= 0.5;
        params->mPan += value;
        break;
    case 3:
        params->mFxmix += value;
        break;
    case 4:
        params->mDolby += value;
        break;
    case 5:
        params->unk_0x14 *= value;
        break;
    case 6:
        params->mTremolo *= value;
        break;
    }
}

extern "C" {
f32 fn_8002D634(JASLfo* self); // JASLfo::getValue
void fn_8002BC40(JASChannel* self, JASDspTChannel* dspChannel, f32 volume, f32 pan, f32 fxmix, f32 dolby);
void fn_8002BD78(JASChannel* self, u16* mixerVolume, f32 volume, f32 pan, f32 fxmix, f32 dolby);
}
#pragma cplusplus reset

#pragma cplusplus on
#pragma cplusplus on
extern "C" JASChannel* fn_8002AAF8(JASChannel* self, JASChannel::Callback callback, void* data) {
    self->mStatus = 0;
    self->mDspChannel = 0;
    self->mCallback = callback;
    self->mCallbackData = data;
    self->unk_0x14 = 0;
    self->mBankDisposeID = 0;
    fn_80066FFC(self->mOscillators, (void*)fn_8002D78C, 0, sizeof(JASOscillator), 2);
    fn_8002D604(&self->mVibrate);
    fn_8002D604(&self->mTremolo);

    self->mParams.mVolume = lbl_8053B0C0;
    self->mParams.mPitch = lbl_8053B0C0;
    self->mParams.unk_0x08 = lbl_8053B0C4;
    self->mParams.mPan = lbl_8053B0C8;
    self->mParams.unk_0x10 = lbl_8053B0C4;
    self->mParams.unk_0x14 = lbl_8053B0C4;

    self->mSoundParams.mVolume = lbl_8053B0C0;
    self->mSoundParams.mPitch = lbl_8053B0C0;
    self->mSoundParams.unk_0x04 = lbl_8053B0C4;
    self->mSoundParams.mPan = lbl_8053B0C8;
    self->mSoundParams.unk_0x10 = lbl_8053B0C4;

    self->mKey = 0;
    self->mVelocity = 0x7F;
    self->mKeySweep = lbl_8053B0C4;
    self->mKeySweepTarget = lbl_8053B0C4;
    self->mKeySweepCount = 0;
    self->mSkipSamples = 0;
    self->mWaveInfo.mBaseKey = 60;
    self->mWaveInfo.unk_0x24 = lbl_80539BD8;
    self->mWaveType = 0;
    self->mWaveAddress = 0;

    self->mMixConfig[0] = 0x150;
    self->mMixConfig[1] = 0x210;
    self->mMixConfig[2] = 0x352;
    self->mMixConfig[3] = 0x412;
    self->mMixConfig[4] = 0;
    self->mMixConfig[5] = 0;
    self->mPriority = 0x13F;
    self->unk_0x4 = 0;
    return self;
}
#pragma cplusplus reset

extern "C" s32 fn_8002AC14(JASChannel* self) {
    JASDSPChannel* dspChannel = fn_8002C6B4(self->mPriority, fn_8002B18C, self);
    if (!dspChannel) {
        delete self;
        return 0;
    }
    self->mDspChannel = dspChannel;
    fn_8002C598(dspChannel);
    self->mStatus = 1;
    return 1;
}

#pragma cplusplus on
extern "C" s32 fn_8002ACD8(JASChannel* self) {
    JASDSPChannel* dspChannel = fn_8002C790(self->mPriority, fn_8002B18C, self);
    if (!dspChannel) {
        delete self;
        return 0;
    }
    self->mDspChannel = dspChannel;
    fn_8002C598(dspChannel);
    self->mStatus = 1;
    return 1;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8002AD9C(JASChannel* self, u16 directRelease) {
    if (self->mStatus != 1) {
        return;
    }
    if (directRelease) {
        self->mOscillators[0].mDirectRelease = directRelease;
    }
    for (u32 i = 0; i < 2; i++) {
        if (self->mOscillators[i].mData) {
            fn_8002D8D4(&self->mOscillators[i]);
        }
    }
    fn_8002C874(self->mDspChannel, self->mPriority >> 8);
    self->mStatus = 2;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8002AE34(JASChannel* self, u32 index, const void* data) {
    fn_8002D7BC(&self->mOscillators[index], data);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8002AE68(JASChannel* self, u32 index, u16 mixConfig) {
    self->mMixConfig[index] = mixConfig;
}

#pragma cplusplus on
extern "C" void fn_8002AE78(JASChannel* self, s32 keySweep, u32 count) {
    if (count == 0) {
        self->mKeySweep = keySweep;
    } else {
        self->mKeySweep = 0.0f;
        self->mKeySweepTarget = keySweep;
    }
    self->mKeySweepCount = count;
}

#pragma cplusplus on
extern "C" void fn_8002AEDC(JASChannel* self, JASDspTChannel* dspChannel, u16* mixerVolume, const JASEffectParams* params) {
    JASPanVector panVector;
    JASPanVector fxmixVector;
    JASPanVector dolbyVector;

    panVector.mSound = self->mSoundParams.mPan;
    panVector.mChannel = self->mParams.mPan;
    panVector.mEffect = params->mPan;
    fxmixVector.mSound = self->mSoundParams.unk_0x04;
    fxmixVector.mChannel = self->mParams.unk_0x10;
    fxmixVector.mEffect = params->mFxmix;
    dolbyVector.mSound = self->mSoundParams.unk_0x10;
    dolbyVector.mChannel = self->mParams.unk_0x14;
    dolbyVector.mEffect = params->mDolby;

    f32 pan = 0.5f;
    f32 dolby = 0.0f;
    switch (fn_8002C358()) {
    case 0:
        break;
    case 1:
        pan = JASChannel_calcPan(&panVector);
        break;
    case 2:
        pan = JASChannel_calcPan(&panVector);
        dolby = JASChannel_calcEffect(&dolbyVector);
        break;
    }
    f32 fxmix = JASChannel_calcEffect(&fxmixVector);

    f32 volume = self->mVelocity / 127.0f;
    volume *= volume;
    volume *= self->mParams.mVolume * (self->mSoundParams.mVolume * params->mVolume) *
              (params->mTremolo * fn_8002D634(&self->mTremolo) + 1.0f);
    if (volume < 0.0f) {
        volume = 0.0f;
    }

    pan = JASCalc_clamp01(pan);
    fxmix = JASCalc_clamp01(fxmix);
    dolby = JASCalc_clamp01(dolby);
    if (self->mMixConfig[0] == 0xFFFF) {
        fn_8002BC40(self, dspChannel, volume, pan, fxmix, dolby);
    } else {
        fn_8002BD78(self, mixerVolume, volume, pan, fxmix, dolby);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_8002B18C(s32 type, JASDspTChannel* dspChannel, void* data) {
    JASChannel* self = (JASChannel*)data;
    switch (type) {
    case 0:
        return fn_8002B6D4(self, dspChannel);
    case 1:
        return fn_8002B26C(self, dspChannel);
    case 2:
    case 3:
        fn_8002C588(self->mDspChannel);
        self->mDspChannel = 0;
        delete self;
        return -1;
    }
    return 0;
}

#pragma cplusplus on
extern "C" s32 fn_8002B26C(JASChannel* self, JASDspTChannel* dspChannel) {
    if (self->mMixConfig[0] == 0xFFFF) {
        fn_8002D348(dspChannel);
    }
    if (self->mCallback) {
        self->mCallback(1, self, dspChannel, self->mCallbackData);
    }
    if (*self->mWaveInfo.unk_0x24 == 0) {
        fn_8002C588(self->mDspChannel);
        self->mDspChannel = 0;
        delete self;
        return -1;
    }
    if (fn_8002C260(self)) {
        fn_8002C588(self->mDspChannel);
        self->mDspChannel = 0;
        delete self;
        return -1;
    }

    switch (self->mWaveType) {
    case 0:
        fn_8002D1E0(dspChannel, &self->mWaveInfo, self->mWaveAddress, self->mSkipSamples);
        break;
    case 1:
        break;
    case 2:
        fn_8002D330(dspChannel, self->mWaveAddress);
        break;
    }

    for (u8 i = 0; i < 6; i++) {
        JASMixConfig config;
        config.whole = self->mMixConfig[i];
        u32 outputMode = fn_8002C358();
        if (outputMode == 0) {
            switch (config.parts.upper) {
            case 8:
                config.parts.upper = 11;
                break;
            case 9:
                config.parts.upper = 2;
                break;
            }
        } else if (outputMode == 1) {
            if (config.parts.upper == 8) {
                config.parts.upper = 11;
            }
        }
        fn_8002D554(dspChannel, i, config.parts.upper);
    }

    JASEffectParams params;
    params.mVolume = 1.0f;
    params.mPitch = 1.0f;
    params.mPan = 0.5f;
    params.mFxmix = 0.0f;
    params.mDolby = 0.0f;
    params.unk_0x14 = 1.0f;
    params.mTremolo = 1.0f;
    for (u32 i = 0; i < 2; i++) {
        if (self->mOscillators[i].mData) {
            fn_8002D9D4(&self->mOscillators[i]);
            JASChannel_effectOsc(self, i, &params);
        }
    }
    fn_8002D718(&self->mVibrate);
    fn_8002D718(&self->mTremolo);

    u16 mixerVolume[6];
    fn_8002AEDC(self, dspChannel, mixerVolume, &params);
    for (u8 i = 0; i < 6; i++) {
        fn_8002D3B8(dspChannel, i, mixerVolume[i]);
    }

    f32 pitch = fn_80027D8C(params.unk_0x14 * fn_8002D634(&self->mVibrate) +
                            (self->mParams.unk_0x08 + (self->mKey + self->mKeySweep) / 12.0f));
    pitch = 4096.0f * (self->mParams.mPitch * (pitch * (self->mSoundParams.mPitch * params.mPitch)));
    if (pitch < 0.0f) {
        pitch = 0.0f;
    }
    fn_8002D3A0(dspChannel, pitch);
    fn_8002D404(dspChannel, self->unk_0x4);
    dspChannel->unk_0x66 = 0;
    return 0;
}

#pragma cplusplus on
extern "C" s32 fn_8002B6D4(JASChannel* self, JASDspTChannel* dspChannel) {
    if (self->mCallback) {
        self->mCallback(0, self, dspChannel, self->mCallbackData);
    }
    if (*self->mWaveInfo.unk_0x24 == 0) {
        fn_8002C588(self->mDspChannel);
        self->mDspChannel = 0;
        delete self;
        return -1;
    }
    if (fn_8002C260(self)) {
        fn_8002C588(self->mDspChannel);
        self->mDspChannel = 0;
        delete self;
        return -1;
    }

    fn_8002D404(dspChannel, self->unk_0x4);

    JASEffectParams params;
    params.mVolume = 1.0f;
    params.mPitch = 1.0f;
    params.mPan = 0.5f;
    params.mFxmix = 0.0f;
    params.mDolby = 0.0f;
    params.unk_0x14 = 1.0f;
    params.mTremolo = 1.0f;
    if (self->unk_0x4) {
        if (JASOscillator_isRelease(&self->mOscillators[0])) {
            fn_8002C588(self->mDspChannel);
            self->mDspChannel = 0;
            delete self;
            return -1;
        }
    } else {
        f32 lfoDelta = 32028.5f / fn_8002A1F0();
        fn_8002D6C8(&self->mVibrate, lfoDelta);
        fn_8002D6C8(&self->mTremolo, lfoDelta);

        if (self->unk_0x14) {
            self->unk_0x14--;
            if (self->unk_0x14 == 0 && self->mCallback) {
                self->mCallback(3, self, dspChannel, self->mCallbackData);
            }
        }

        f32 oscDelta = 48000.0f / fn_8002A1F0();
        for (u32 i = 0; i < 2; i++) {
            if (self->mOscillators[i].mData) {
                fn_8002D860(&self->mOscillators[i], oscDelta);
                JASChannel_effectOsc(self, i, &params);
                if (i == 0 && self->mOscillators[i].unk_0x1C == 0) {
                    fn_8002C588(self->mDspChannel);
                    self->mDspChannel = 0;
                    delete self;
                    return -1;
                }
            }
        }
    }

    u16 mixerVolume[6];
    fn_8002AEDC(self, dspChannel, mixerVolume, &params);
    for (u8 i = 0; i < 6; i++) {
        fn_8002D3D8(dspChannel, i, mixerVolume[i]);
    }

    f32 pitch = fn_80027D8C(params.unk_0x14 * fn_8002D634(&self->mVibrate) +
                            (self->mParams.unk_0x08 + (self->mKey + self->mKeySweep) / 12.0f));
    pitch = 4096.0f * (self->mParams.mPitch * (pitch * (self->mSoundParams.mPitch * params.mPitch)));
    if (pitch < 0.0f) {
        pitch = 0.0f;
    }
    fn_8002D3A0(dspChannel, pitch);

    if (self->unk_0x4 == 0 && self->mKeySweepCount != 0) {
        self->mKeySweep += (self->mKeySweepTarget - self->mKeySweep) / self->mKeySweepCount;
        self->mKeySweepCount--;
    }
    return 0;
}

#pragma cplusplus on
extern "C" void fn_8002BC40(JASChannel* self, JASDspTChannel* dspChannel, f32 volume, f32 pan, f32 fxmix, f32 dolby) {
    if (fn_8002C358() == 0) {
        volume *= 0.707f;
    }
    volume = JASCalc_clamp01(volume);
    fn_8002D374(dspChannel, volume * fn_8002C328(), 127.5f * pan, 127.5f * dolby, 127.5f * fxmix, 0);
}

#pragma cplusplus on
extern "C" void fn_8002BD78(JASChannel* self, u16* mixerVolume, f32 volume, f32 pan, f32 fxmix, f32 dolby) {
    for (u32 i = 0; i < 6; i++) {
        f32 level = volume;
        f32 scale;
        JASMixConfig config;
        config.whole = self->mMixConfig[i];
        if (config.parts.upper == 0) {
            mixerVolume[i] = 0;
            continue;
        }

        u32 type = config.parts.lower0;
        if (type != 0) {
            switch (type) {
            case 1:
                scale = pan;
                break;
            case 2:
                scale = fxmix;
                break;
            case 3:
                scale = dolby;
                break;
            case 5:
                scale = 1.0f - pan;
                break;
            case 6:
                scale = 1.0f - fxmix;
                break;
            case 7:
                scale = 1.0f - dolby;
                break;
            }
            switch (type) {
            case 2:
            case 6:
                level *= scale;
                break;
            default:
                if (fn_8002C358() == 0) {
                    level *= scale;
                } else {
                    level *= JMASinRadian(scale * TAngleConstant::RADIAN_DEG180() * 0.5f);
                }
                break;
            }
        }

        type = config.parts.lower1;
        if (type != 0) {
            switch (type) {
            case 1:
                scale = pan;
                break;
            case 2:
                scale = fxmix;
                break;
            case 3:
                scale = dolby;
                break;
            case 5:
                scale = 1.0f - pan;
                break;
            case 6:
                scale = 1.0f - fxmix;
                break;
            case 7:
                scale = 1.0f - dolby;
                break;
            }
            switch (type) {
            case 3:
            case 7:
                level *= JMASinRadian((0.34776f * scale + 0.32612f) * TAngleConstant::RADIAN_DEG180() * 0.5f);
                break;
            case 2:
            case 6:
                level *= scale;
                break;
            default:
                if (fn_8002C358() == 0) {
                    level *= scale;
                } else {
                    level *= JMASinRadian(scale * TAngleConstant::RADIAN_DEG180() * 0.5f);
                }
                break;
            }
        }

        level = JASCalc_clamp01(level);
        mixerVolume[i] = level * fn_8002C328();
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8002C19C(JASChannel* self) {
    self->mCallback = 0;
    self->mCallbackData = 0;
}

#pragma cplusplus on
extern "C" void fn_8002C1AC(void) {
    fn_80042EBC(&lbl_8052E1E8, lbl_8052E298, BANK_DISPOSE_MSG_COUNT);
    lbl_8053A320 = 0;
}

#pragma cplusplus on
extern "C" void fn_8002C1E8(void) {
    OSMessage message;

    lbl_8053A320 = 0;
    while (fn_80042FE4(&lbl_8052E1E8, &message, OS_MESSAGE_NOBLOCK)) {
        lbl_8052E2D8[lbl_8053A320] = message;
        lbl_8053A320++;
    }
}
#pragma cplusplus reset
extern "C" u8 fn_8002C260(JASChannel* self) {
    if (!self->mBankDisposeID) {
        return FALSE;
    }
    for (s32 i = 0; i < lbl_8053A320; i++) {
        if (self->mBankDisposeID == lbl_8052E2D8[i]) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset
