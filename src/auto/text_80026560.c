/* Functions from 0x80026560 to 0x80026E94, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio2: JAIStream (names inferred from JAudio2). */
#pragma cplusplus on

extern "C" {
extern const f32 lbl_8053B018; /* 1.0f */
extern const f32 lbl_8053B01C; /* 0.0f */
extern const f32 lbl_8053B020; /* 0.5f */
}

struct JASGenericMemPool;
struct JAIStream;
struct Vec3f;

struct JAISoundID {
    JAISoundID() {}
    JAISoundID(const JAISoundID& other) { mId.mFull = other.mId.mFull; }

    /* 0x0 */ union {
        u32 mFull;
        struct {
            u8 mSection;
            u8 mGroup;
            u16 mWave;
        } mInfo;
    } mId;
}; // size 0x4

struct JAISoundActivity {
    /* 0x0 */ u8 mMute : 1;
    /* 0x0 */ u8 mPaused : 1;
    /* 0x0 */ u8 unk_0x0_2 : 6;
}; // size 0x1

struct JASSoundParams {
    void init() {
        mVolume = lbl_8053B018;
        mPitch = lbl_8053B018;
        mFxMix = lbl_8053B01C;
        mPan = lbl_8053B020;
        mDolby = lbl_8053B01C;
    }

    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
}; // size 0x14

struct JAISoundParamTransition {
    /* 0x0 */ f32 mStep;
    /* 0x4 */ f32 mTarget;
    /* 0x8 */ u32 mCount;
}; // size 0xC

struct JAISoundParamsMove {
    /* 0x00 */ JASSoundParams mParams;
    /* 0x14 */ JAISoundParamTransition mTransitions[5];
}; // size 0x50

/* JSystem's JASSoundChild */
struct JAISoundChild {
    /* 0x00 */ JAISoundParamsMove mMove;
    /* 0x50 */ JASSoundParams mParams;
}; // size 0x64

struct JAISoundFader {
    f32 getIntensity() const { return mIntensity; }

    /* 0x0 */ f32 mIntensity;
    /* 0x4 */ JAISoundParamTransition mTransition;
}; // size 0x10

struct JAISoundStatus {
    bool isMute() const { return mActivity.mMute; }
    bool isPaused() const { return mActivity.mPaused; }
    bool isMute(const JAISoundActivity& activity) const { return mActivity.mMute || activity.mMute; }
    bool isPaused(const JAISoundActivity& activity) const { return mActivity.mPaused || activity.mPaused; }

    void die() {
        mFadingOut = 0;
        mDead = 1;
    }

    /* 0x0 */ JAISoundActivity mActivity;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 mState;
    /* 0x3 */ u8 mDead : 1;
    /* 0x3 */ u8 unk_0x3_1 : 3;
    /* 0x3 */ u8 mFadingOut : 1;
    /* 0x3 */ u8 unk_0x3_5 : 3;
}; // size 0x4

struct JAIAudible {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual JASSoundParams* getOuterParams(s32 index);
};

struct JAIAudience {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual JAIAudible* newAudible(const Vec3f* pos, JAISoundID id, const JASSoundParams* params, u32 flag);
    /* 0x10 */ virtual s32 getMaxChannels();
    /* 0x14 */ virtual void deleteAudible(JAIAudible* audible);
    /* 0x18 */ virtual u32 calcPriority(JAIAudible* audible);
    /* 0x1C */ virtual void mixChannelOut(const JASSoundParams& params, JAIAudible* audible, s32 index);
};

struct JAISound {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ void* mHandle;
    /* 0x08 */ JAIAudible* mAudible;
    /* 0x0C */ JAIAudience* mAudience;
    /* 0x10 */ u32 unk_0x10;
    /* 0x14 */ u32 unk_0x14;
    /* 0x18 */ JAISoundID mSoundID;
    /* 0x1C */ JAISoundStatus mStatus;
    /* 0x20 */ u8 unk_0x20[0x4];
    /* 0x24 */ JAISoundFader mFader;
    /* 0x34 */ u32 mPriority;
    /* 0x38 */ u32 unk_0x38;
    /* 0x3C */ u8 unk_0x3C[0x5C];
}; // size 0x98

struct JASAramStream {
    void setPitch(f32 pitch) { mPitch = pitch; }

    void setVolume(f32 volume) {
        for (s32 i = 0; i < 6; i++) {
            mVolume[i] = volume;
        }
    }

    void setPan(f32 pan) {
        for (s32 i = 0; i < 6; i++) {
            mPan[i] = pan;
        }
    }

    void setFxMix(f32 fxMix) {
        for (s32 i = 0; i < 6; i++) {
            mFxMix[i] = fxMix;
        }
    }

    void setDolby(f32 dolby) {
        for (s32 i = 0; i < 6; i++) {
            mDolby[i] = dolby;
        }
    }

    void setChannelVolume(s32 channel, f32 volume) { mVolume[channel] = volume; }
    void setChannelPan(s32 channel, f32 pan) { mPan[channel] = pan; }
    void setChannelFxMix(s32 channel, f32 fxMix) { mFxMix[channel] = fxMix; }
    void setChannelDolby(s32 channel, f32 dolby) { mDolby[channel] = dolby; }

    /* 0x000 */ u8 unk_0x0[0x178];
    /* 0x178 */ f32 mPitch;
    /* 0x17C */ f32 mVolume[6];
    /* 0x194 */ f32 mPan[6];
    /* 0x1AC */ f32 mFxMix[6];
    /* 0x1C4 */ f32 mDolby[6];
    /* 0x1DC */ u8 unk_0x1DC[0xC];
}; // size 0x1E8

struct JAIStreamStrategy {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void calc(JAIStream* stream);
    /* 0x10 */ virtual void mixOut(JAIStream* stream, JASSoundParams& params);
};

struct JAIStreamStrategyMgr {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual JAIStreamStrategy* getStrategy(JAISoundID id);
    /* 0x10 */ virtual void freeStrategy(JAIStreamStrategy* strategy);
};

struct JAIStreamAramMgr {
    /* 0x08 */ virtual void* newStreamAram(u32* size);
    /* 0x0C */ virtual void deleteStreamAram(void* aram);
};

struct JAIStreamMgr {
    /* 0x00 */ u8 unk_0x0[0x68];
    /* 0x68 */ JAIStreamAramMgr* mStreamAramMgr;
    /* 0x6C */ JAIStreamStrategyMgr* mStrategyMgr;
}; // size 0x70

struct JAIStream {
    /* 0x000 */ JAISound mSound;
    /* 0x098 */ u8 mLink[0x10];
    /* 0x0A8 */ JASAramStream mAramStream;
    /* 0x290 */ s32 mPhase;
    /* 0x294 */ s32 mEntry;
    /* 0x298 */ s32 mCategory;
    /* 0x29C */ void* mAram;
    /* 0x2A0 */ JAISoundChild* mChildren[6];
    /* 0x2B8 */ JAIStreamMgr* mStreamMgr;
    /* 0x2BC */ JAIStreamStrategy* mStrategy;
    /* 0x2C0 */ JAIStreamStrategyMgr* mStrategyMgr;
    /* 0x2C4 */ u8 mPaused;
    /* 0x2C5 */ u8 mPrepared;
    /* 0x2C6 */ u8 mFinished;
}; // size 0x2C8

typedef void (*JASAramStreamCallback)(s32 type, JASAramStream* aramStream, void* stream);

extern "C" {
extern JASGenericMemPool lbl_804B220C; /* JAISoundChild's pool */
extern u8 lbl_80491840[];              /* JAIStream's vtable */

/* JAISoundParams::mixOutAll */
void fn_800254FC(void* self, const JASSoundParams& in, JASSoundParams* out, f32 volume);
void fn_80025574(JAISound* self);                                                     /* JAISound::JAISound */
void fn_800255A4(JAISound* self, JAISoundID id, const Vec3f* pos, void* audience);    /* JAISound::start_JAISound_ */
void fn_800257D4(JAISound* self);                                                     /* JAISound::die_JAISound_ */
void fn_8002585C(JAISound* self);                                                     /* JAISound::stop_JAISound_ */
bool fn_800258A8(JAISound* self);                                                     /* JAISound::calc_JAISound_ */
void fn_80025D68(JAISoundChild* self);                                                /* JAISoundChild::init */
void fn_80025E38(JAISoundChild* self);                                                /* JAISoundChild::calc */
void* fn_80028A8C(JASGenericMemPool* self, u32 size);                                 /* JASGenericMemPool::alloc */
void fn_80028AD8(JASGenericMemPool* self, void* ptr, u32 size);                       /* JASGenericMemPool::free */
void fn_8003192C(JASAramStream* self);                                                /* JASAramStream::JASAramStream */
void fn_80031A80(JASAramStream* self, void* aram, u32 size, JASAramStreamCallback callback, void* stream); /* init */
bool fn_80031B74(JASAramStream* self, s32 entry, s32 param_1);                        /* JASAramStream::prepare */
bool fn_80031C30(JASAramStream* self);                                                /* JASAramStream::start */
bool fn_80031C64(JASAramStream* self, u16 releaseTime);                               /* JASAramStream::stop */
bool fn_80031C9C(JASAramStream* self, bool pause);                                    /* JASAramStream::pause */
bool fn_80031CE4(JASAramStream* self);                                                /* JASAramStream::cancel */
void* fn_80086E2C(void* self, void* object);                                          /* JSUPtrLink::JSUPtrLink */

void fn_80026560(s32 type, JASAramStream* aramStream, void* arg);
JAIStream* fn_80026590(JAIStream* self, JAIStreamMgr* mgr, JAIStreamStrategyMgr* strategyMgr);
void fn_8002662C(JAIStream* self, JAISoundID id, s32 entry, const Vec3f* pos, JAIAudience* audience, s32 category);
bool fn_800266C0(JAIStream* self);
void fn_80026874(JAIStream* self, const JASSoundParams& params, JAISoundActivity activity); /* JAIStream::mixOut_ */
bool fn_80026B5C(JAIStream* self);
void fn_80026CC8(JAIStream* self);
s32 fn_80026D88(void);
JAISoundChild* fn_80026D90(JAIStream* self, s32 index);
void fn_80026E28(JAIStream* self, s32 index);
s32 fn_80026E78(void);
s32 fn_80026E80(void);
void fn_80026E88(void);
s32 fn_80026E8C(void);
}

/* JAIStream::die_JAIStream_ */
static inline void JAIStream_die(JAIStream* self) {
    fn_800257D4(&self->mSound);
    for (s32 i = 0; i < 6; i++) {
        if (self->mChildren[i] != 0) {
            fn_80028AD8(&lbl_804B220C, self->mChildren[i], sizeof(JAISoundChild));
            self->mChildren[i] = 0;
        }
    }
    if (self->mStrategy != 0) {
        self->mStrategyMgr->freeStrategy(self->mStrategy);
        self->mStrategy = 0;
    }
}

/* JAIStream's JASAramStream callback */
void fn_80026560(s32 type, JASAramStream* aramStream, void* arg) {
    JAIStream* stream = (JAIStream*)arg;
    switch (type) {
        case 1:
            stream->mPrepared = TRUE;
            break;
        case 0:
            stream->mFinished = TRUE;
            break;
    }
}

JAIStream* fn_80026590(JAIStream* self, JAIStreamMgr* mgr, JAIStreamStrategyMgr* strategyMgr) {
    fn_80025574(&self->mSound);
    fn_80086E2C(self->mLink, self);
    self->mSound.vtbl = lbl_80491840;
    fn_8003192C(&self->mAramStream);
    self->mPhase = 0;
    self->mStrategyMgr = strategyMgr;
    self->mStreamMgr = mgr;
    self->mAram = 0;
    self->mPrepared = FALSE;
    self->mFinished = FALSE;
    for (s32 i = 0; i < 6; i++) {
        self->mChildren[i] = 0;
    }
    return self;
}

void fn_8002662C(JAIStream* self, JAISoundID id, s32 entry, const Vec3f* pos, JAIAudience* audience, s32 category) {
    self->mCategory = category;
    self->mEntry = entry;
    fn_800255A4(&self->mSound, id, pos, audience);
    self->mPhase = 0;

    if (self->mStrategyMgr != 0) {
        self->mStrategy = self->mStrategyMgr->getStrategy(id);
    } else {
        self->mStrategy = 0;
    }
}

#pragma auto_inline off /* fn_80026874 calls this */
bool fn_800266C0(JAIStream* self) {
    switch (self->mPhase) {
        case 0: {
            u32 size;
            self->mAram = self->mStreamMgr->mStreamAramMgr->newStreamAram(&size);
            if (self->mAram != 0) {
                fn_80031A80(&self->mAramStream, self->mAram, size, fn_80026560, self);
                self->mPhase = 1;
                self->mSound.unk_0x14 = 0;
            } else {
                fn_8002585C(&self->mSound);
            }
            break;
        }
        case 1:
            if (self->mSound.mAudible != 0) {
                JASSoundParams* params = self->mSound.mAudible->getOuterParams(0);
                self->mAramStream.setPitch(params->mPitch);
                self->mAramStream.setVolume(params->mVolume);
                self->mAramStream.setPan(params->mPan);
                self->mAramStream.setFxMix(params->mFxMix);
                self->mAramStream.setDolby(params->mDolby);
            }
            self->mPrepared = FALSE;
            if (fn_80031B74(&self->mAramStream, self->mEntry, -1)) {
                self->mPhase = 2;
            }
            break;
        case 2:
            if (self->mPrepared) {
                self->mPrepared = FALSE;
                self->mPhase = 3;
            } else {
                fn_8002585C(&self->mSound);
            }
            break;
        case 3:
            return true;
        case 4:
            break;
    }
    return false;
}
#pragma auto_inline reset

#pragma use_lmw_stmw on
void fn_80026874(JAIStream* self, const JASSoundParams& params, JAISoundActivity activity) {
    JASSoundParams mix;
    mix.init();
    fn_800254FC(self->mSound.unk_0x3C, params, &mix,
                self->mSound.mStatus.isMute(activity) ? lbl_8053B01C : self->mSound.mFader.getIntensity());
    if (self->mStrategy != 0) {
        self->mStrategy->mixOut(self, mix);
    }

    JASSoundParams* outParams = &mix;
    if (self->mSound.mAudible != 0 && self->mSound.mAudience != 0) {
        for (s32 i = 0; i < self->mSound.mAudience->getMaxChannels(); i++) {
            JASSoundParams* outerParams = self->mSound.mAudible->getOuterParams(i);
            if (outerParams != 0) {
                self->mSound.mAudience->mixChannelOut(mix, self->mSound.mAudible, i);
                outParams = outerParams;
                break;
            }
        }
    }

    for (s32 i = 0; i < 6; i++) {
        self->mAramStream.setPitch(outParams->mPitch);
        if (self->mChildren[i] != 0) {
            self->mAramStream.setChannelVolume(i, self->mChildren[i]->mMove.mParams.mVolume * outParams->mVolume);
            self->mAramStream.setChannelPan(i, self->mChildren[i]->mMove.mParams.mPan + outParams->mPan - lbl_8053B020);
            self->mAramStream.setChannelFxMix(i, self->mChildren[i]->mMove.mParams.mFxMix + outParams->mFxMix);
            self->mAramStream.setChannelDolby(i, self->mChildren[i]->mMove.mParams.mDolby + outParams->mDolby);
        } else {
            self->mAramStream.setChannelVolume(i, outParams->mVolume);
            self->mAramStream.setChannelPan(i, outParams->mPan);
            self->mAramStream.setChannelFxMix(i, outParams->mFxMix);
            self->mAramStream.setChannelDolby(i, outParams->mDolby);
        }
    }

    if (!self->mFinished) {
        switch (self->mSound.mStatus.mState) {
            case 5:
                break;
            case 0:
                if (fn_800266C0(self)) {
                    self->mSound.mStatus.mState = 5;
                    if (fn_80031C30(&self->mAramStream)) {
                        self->mFinished = FALSE;
                        self->mPaused = FALSE;
                        self->mPhase = 4;
                    }
                }
                break;
            case 1:
                if (fn_800266C0(self)) {
                    self->mSound.mStatus.mState = 3;
                }
                break;
            case 4:
                self->mSound.mStatus.mState = 5;
                if (fn_80031C30(&self->mAramStream)) {
                    self->mFinished = FALSE;
                    self->mPaused = FALSE;
                    self->mPhase = 4;
                }
                break;
        }
    }

    if (self->mPhase == 4) {
        bool paused = self->mSound.mStatus.isPaused(activity);
        if (paused != self->mPaused) {
            fn_80031C9C(&self->mAramStream, paused);
            self->mPaused = paused;
        }
    }
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
bool fn_80026B5C(JAIStream* self) {
    if (self->mFinished) {
        JAIStream_die(self);
        return true;
    }

    switch (self->mPhase) {
        case 0:
        case 1:
            JAIStream_die(self);
            return true;
        case 2:
        case 3:
            self->mPhase = 5;
            fn_80031CE4(&self->mAramStream);
            break;
        case 4:
            self->mPhase = 6;
            fn_80031C64(&self->mAramStream, 10);
            break;
    }
    return false;
}
#pragma use_lmw_stmw reset
void fn_80026CC8(JAIStream* self) {
    if (self->mFinished) {
        self->mPhase = 0;
        self->mSound.mStatus.die();
    }

    if (fn_800258A8(&self->mSound)) {
        for (s32 i = 0; i < 6; i++) {
            if (self->mChildren[i] != 0) {
                fn_80025E38(self->mChildren[i]);
            }
        }
        if (self->mStrategy != 0) {
            self->mStrategy->calc(self);
        }
    }
}

s32 fn_80026D88(void) {
    return 6;
}

JAISoundChild* fn_80026D90(JAIStream* self, s32 index) {
    if (self->mChildren[index] == 0) {
        JAISoundChild* child = (JAISoundChild*)fn_80028A8C(&lbl_804B220C, sizeof(JAISoundChild));
        if (child != 0) {
            child->mMove.mParams.init();
            child->mParams.init();
            fn_80025D68(child);
        }
        self->mChildren[index] = child;
    }
    return self->mChildren[index];
}

void fn_80026E28(JAIStream* self, s32 index) {
    if (self->mChildren[index] != 0) {
        fn_80028AD8(&lbl_804B220C, self->mChildren[index], sizeof(JAISoundChild));
        self->mChildren[index] = 0;
    }
}

s32 fn_80026E78(void) {
    return 0;
}

s32 fn_80026E80(void) {
    return 0;
}

void fn_80026E88(void) {

}

s32 fn_80026E8C(void) {
    return 0;
}

