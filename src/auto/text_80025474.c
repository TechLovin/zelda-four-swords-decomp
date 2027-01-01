/* Functions from 0x80025474 to 0x80025C94, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio2: JAISound (names inferred from JSystem). */
typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

#pragma cplusplus on

struct JAISound;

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

struct JAISoundHandle {
    bool isSoundAttached() const { return mSound != 0; }

    /* 0x0 */ JAISound* mSound;
}; // size 0x4

struct JASSoundParams {
    void init() {
        mVolume = 1.0f;
        mPitch = 1.0f;
        mFxMix = 0.0f;
        mPan = 0.5f;
        mDolby = 0.0f;
    }

    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
}; // size 0x14

struct JAITransition {
    void zero() {
        mIncrement = 0.0f;
        mRemainingSteps = 0;
        mTarget = 0.0f;
    }

    void set(f32 target, f32 value, u32 steps) {
        mRemainingSteps = steps;
        mIncrement = (target - value) / mRemainingSteps;
        mTarget = target;
    }

    f32 apply(f32 value) {
        if (mRemainingSteps > 1) {
            mRemainingSteps--;
            value += mIncrement;
        } else if (mRemainingSteps == 1) {
            mRemainingSteps = 0;
            value = mTarget;
        }
        return value;
    }

    /* 0x0 */ f32 mIncrement;
    /* 0x4 */ f32 mTarget;
    /* 0x8 */ u32 mRemainingSteps;
}; // size 0xC

struct JAISoundFader {
    void forceIn() {
        mIntensity = 1.0f;
        mTransition.zero();
    }

    void forceOut() {
        mIntensity = 0.0f;
        mTransition.zero();
    }

    void fadeOut(u32 steps) {
        if (steps != 0) {
            mTransition.set(0.0f, mIntensity, steps);
        } else {
            forceOut();
        }
    }

    bool isOut() const { return mTransition.mRemainingSteps == 0 && mIntensity < 0.01f; }
    void calc() { mIntensity = mTransition.apply(mIntensity); }

    /* 0x0 */ f32 mIntensity;
    /* 0x4 */ JAITransition mTransition;
}; // size 0x10

struct JAISoundParamsProperty {
    void init() {
        mVolume = 1.0f;
        mFxMix = 0.0f;
        mPitch = 1.0f;
    }

    /* 0x0 */ f32 mVolume;
    /* 0x4 */ f32 mFxMix;
    /* 0x8 */ f32 mPitch;
}; // size 0xC

struct JAISoundParamsTransition {
    void init() {
        mVolume.zero();
        mPitch.zero();
        mFxMix.zero();
        mPan.zero();
        mDolby.zero();
    }

    /* 0x00 */ JAITransition mVolume;
    /* 0x0C */ JAITransition mPitch;
    /* 0x18 */ JAITransition mFxMix;
    /* 0x24 */ JAITransition mPan;
    /* 0x30 */ JAITransition mDolby;
}; // size 0x3C

struct JAISoundParamsMove {
    void init() {
        mParams.init();
        mTransition.init();
    }

    void calc() {
        mParams.mVolume = mTransition.mVolume.apply(mParams.mVolume);
        mParams.mPitch = mTransition.mPitch.apply(mParams.mPitch);
        mParams.mFxMix = mTransition.mFxMix.apply(mParams.mFxMix);
        mParams.mDolby = mTransition.mDolby.apply(mParams.mDolby);
        mParams.mPan = mTransition.mPan.apply(mParams.mPan);
    }

    /* 0x00 */ JASSoundParams mParams;
    /* 0x14 */ JAISoundParamsTransition mTransition;
}; // size 0x50

struct JAISoundParams {
    void init() {
        mMove.init();
        mProperty.init();
    }

    /* 0x00 */ JAISoundParamsProperty mProperty;
    /* 0x0C */ JAISoundParamsMove mMove;
}; // size 0x5C

struct JAISoundStatus {
    void init() {
        *(u8*)this = 0;
        ((u8*)this)[1] = 0;
        *(u16*)&mState = 0;
    }

    void die() {
        mFadingOut = 0;
        mDead = 1;
    }

    void fadeOut() {
        mFadingOut = 1;
        mDead = 1;
    }

    bool isPlaying() const { return mState == 5; }
    bool isPaused() const { return mPaused; }

    /* 0x0 */ u8 mMute : 1;
    /* 0x0 */ u8 mPaused : 1;
    /* 0x0 */ u8 unk_0x0_2 : 6;
    /* 0x1 */ u8 mPersistent : 1;
    /* 0x1 */ u8 mHasLifeTime : 1;
    /* 0x1 */ u8 unk_0x1_2 : 6;
    /* 0x2 */ u8 mState;
    /* 0x3 */ u8 mDead : 1;
    /* 0x3 */ u8 mCalculated : 1;
    /* 0x3 */ u8 unk_0x3_2 : 2;
    /* 0x3 */ u8 mFadingOut : 1;
    /* 0x3 */ u8 unk_0x3_5 : 3;
}; // size 0x4

struct JASChannelParams;

struct JAIAudible {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual JASSoundParams* getOuterParams(int index);
    /* 0x10 */ virtual void calc();
};

struct JAIAudience {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual JAIAudible* newAudible(const Vec3f* pos, JAISoundID id, const Vec3f* param_3, u32 param_4);
    /* 0x10 */ virtual int getMaxChannels();
    /* 0x14 */ virtual void deleteAudible(JAIAudible* audible);
    /* 0x18 */ virtual u32 calcPriority(JAIAudible* audible);
};

struct JASTrack;
struct JAITempoMgr;

struct JAISoundVtbl {
    /* 0x00 */ void* mEntries[12];
}; // size 0x30

struct JAISound {
    /* 0x08 */ virtual s32 getNumChild() const;
    /* 0x0C */ virtual JAISound* getChild(int index);
    /* 0x10 */ virtual void releaseChild(int index);
    /* 0x14 */ virtual void* asSe();     /* fn_800257BC */
    /* 0x18 */ virtual void* asSeq();    /* fn_800257C4 */
    /* 0x1C */ virtual void* asStream(); /* fn_800257CC */
    /* 0x20 */ virtual JASTrack* getTrack();
    /* 0x24 */ virtual JASTrack* getChildTrack(int index);
    /* 0x28 */ virtual JAITempoMgr* getTempoMgr();
    /* 0x2C */ virtual bool tryDie();

    bool isStopping() const {
        return mStatus.mDead && (!mStatus.mFadingOut || mFader.isOut());
    }

    void releaseHandle() {
        if (mHandle != 0) {
            mHandle->mSound = 0;
            mHandle = 0;
        }
    }

    /* 0x04 */ JAISoundHandle* mHandle;
    /* 0x08 */ JAIAudible* mAudible;
    /* 0x0C */ JAIAudience* mAudience;
    /* 0x10 */ u32 mLifeTime;
    /* 0x14 */ u32 mPrepareCount;
    /* 0x18 */ JAISoundID mSoundID;
    /* 0x1C */ JAISoundStatus mStatus;
    /* 0x20 */ u32 mUserData;
    /* 0x24 */ JAISoundFader mFader;
    /* 0x34 */ u32 mPriority;
    /* 0x38 */ u32 mCount;
    /* 0x3C */ JAISoundParams mParams;
}; // size 0x98

struct JASTrack {
    /* 0x000 */ u8 unk_0x000[0x1D0];
    /* 0x1D0 */ u32 mChannelMgrCount;
};

extern "C" {

extern JAISoundVtbl lbl_804917D8; /* JAISound's vtable */

void fn_80036310(JASTrack* track, u32 count);                         /* sets the number of channel managers */
void fn_800367C4(JASTrack* track, u32 index, JASSoundParams* params); /* JASTrack::assignExtBuffer */

void fn_80025784(JAISound* self); /* JAISound::stop */

void fn_80025474(JAISoundHandle* self) {
    if (self->mSound != 0) {
        self->mSound->mHandle = 0;
        self->mSound = 0;
    }
}

void fn_80025490(JAISound* self, JAISoundHandle* handle) {
    if (handle->isSoundAttached()) {
        fn_80025784(handle->mSound);
    }
    if (self->mHandle != 0) {
        self->releaseHandle();
    }
    self->mHandle = handle;
    self->mHandle->mSound = self;
}

void fn_800254FC(JAISoundParams* self, const JASSoundParams* __restrict in, JASSoundParams* __restrict out, f32 volume) {
    out->mVolume = self->mMove.mParams.mVolume * (in->mVolume * self->mProperty.mVolume) * volume;
    out->mFxMix = self->mMove.mParams.mFxMix + (in->mFxMix + self->mProperty.mFxMix);
    out->mPitch = self->mMove.mParams.mPitch * (in->mPitch * self->mProperty.mPitch);
    out->mPan = in->mPan + self->mMove.mParams.mPan - 0.5f;
    out->mDolby = in->mDolby + self->mMove.mParams.mDolby;
}

void fn_80025574(JAISound* self) {
    *(JAISoundVtbl**)self = &lbl_804917D8;
    self->mParams.mMove.mParams.init();
}

void fn_800255A4(JAISound* self, JAISoundID id, const Vec3f* pos, JAIAudience* audience) {
    self->mHandle = 0;
    self->mSoundID = id;
    self->mStatus.init();
    self->mUserData = 0;
    self->mParams.init();
    self->mFader.forceIn();
    self->mAudience = audience;
    self->mPrepareCount = 0;
    self->mCount = 0;

    if (pos != 0 && self->mAudience != 0) {
        self->mAudible = self->mAudience->newAudible(pos, self->mSoundID, 0, 0);
    } else {
        self->mAudible = 0;
    }
    self->mPriority = 0;
}

void fn_800256C8(JAISound* self, u32 fadeCount) {
    if (fadeCount == 0) {
        fn_80025784(self);
    } else {
        self->mFader.fadeOut(fadeCount);
        self->mStatus.mPersistent = 0;
        self->mStatus.mHasLifeTime = 0;
        self->mStatus.fadeOut();
    }
}

void fn_80028F54(const char* format, ...);
void fn_80025784(JAISound* self) {
    self->mStatus.die();
    self->releaseHandle();
}

s32 fn_800257BC(void) {
    return 0;
}

s32 fn_800257C4(void) {
    return 0;
}

s32 fn_800257CC(void) {
    return 0;
}

void fn_800257D4(JAISound* self) {
    if (self->mAudible != 0) {
        self->mAudience->deleteAudible(self->mAudible);
        self->mAudible = 0;
        self->mAudience = 0;
    }
    self->mFader.forceOut();
    self->releaseHandle();
    self->mStatus.mState = 6;
}

void fn_8002585C(JAISound* self) {
    if ((++self->mPrepareCount & 0xFF) == 0) {
        fn_80028F54("It cost %d steps to prepare Sound(ID:%08x, Address%08x).\n", self->mPrepareCount, self->mSoundID.mId.mFull, self);
    }
}

bool fn_800258A8(JAISound* self) {
    self->mStatus.mCalculated = 1;
    if (self->isStopping() && self->tryDie()) {
        return false;
    }

    bool isPlaying = self->mStatus.isPlaying();
    if (isPlaying) {
        self->mCount++;
    }

    bool isPaused = self->mStatus.isPaused();
    if (!isPaused) {
        self->mFader.calc();
    }

    bool isActive = isPlaying && !isPaused;
    if (isActive) {
        self->mParams.mMove.calc();
        if (self->mAudible != 0) {
            self->mAudible->calc();
        }
        if (self->mStatus.mHasLifeTime) {
            if (self->mLifeTime == 0) {
                self->mStatus.die();
            } else {
                self->mLifeTime--;
            }
        }
    }

    if (self->mAudience != 0 && self->mAudible != 0) {
        u32 priority = self->mAudience->calcPriority(self->mAudible);
        self->mPriority = priority;
        if (priority == 0xFFFFFFFF && !self->mStatus.mPersistent) {
            self->mStatus.die();
        }
    } else {
        self->mPriority = 0;
    }
    return isActive;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80025BCC(JAISound* self, JASTrack* track) {
    JASSoundParams* params[8];
    int count = 0;

    for (int i = 0; i < self->mAudience->getMaxChannels(); i++) {
        JASSoundParams* outer = self->mAudible->getOuterParams(i);
        if (outer != 0) {
            params[count++] = outer;
        }
    }
    fn_80036310(track, count);
    for (u32 i = 0; i < track->mChannelMgrCount; i++) {
        fn_800367C4(track, i, params[i]);
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

}

#pragma cplusplus reset

