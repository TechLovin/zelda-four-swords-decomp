/* Functions from 0x80021F24 to 0x800227A8, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio2: JAISeq (names inferred from JSystem). */
typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

#pragma cplusplus on

struct JAISoundID {
    /* 0x0 */ u32 mId;
}; // size 0x4

struct JAISeqData {
    /* 0x0 */ void* mBase;
    /* 0x4 */ u32 mOffset;
}; // size 0x8

struct JASSoundParams {
    void init() {
        mVolume = 1.0f;
        mPitch = 1.0f;
        mFxMix = 0.0f;
        mPan = 0.5f;
        mDolby = 0.0f;
    }

    void set(const JASSoundParams& other) {
        mVolume = other.mVolume;
        mFxMix = other.mFxMix;
        mPitch = other.mPitch;
        mPan = other.mPan;
        mDolby = other.mDolby;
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
    f32 getIntensity() const { return mIntensity; }
    bool isOut() const { return mTransition.mRemainingSteps == 0 && mIntensity < 0.01f; }

    /* 0x0 */ f32 mIntensity;
    /* 0x4 */ JAITransition mTransition;
}; // size 0x10

struct JAITempoMgr {
    void init() {
        mTempo = 1.0f;
        mTransition.zero();
    }

    void calc() { mTempo = mTransition.apply(mTempo); }

    /* 0x0 */ f32 mTempo;
    /* 0x4 */ JAITransition mTransition;
}; // size 0x10

struct JAISoundStatus {
    void die() {
        mFadingOut = 0;
        mDead = 1;
    }

    /* 0x0 */ u8 mMute : 1;
    /* 0x0 */ u8 mPaused : 1;
    /* 0x0 */ u8 unk_0x0_2 : 6;
    /* 0x1 */ u8 unk_0x1_0 : 1;
    /* 0x1 */ u8 unk_0x1_1 : 1;
    /* 0x1 */ u8 unk_0x1_2 : 1;
    /* 0x1 */ u8 unk_0x1_3 : 5;
    /* 0x2 */ u8 mState;
    /* 0x3 */ u8 mDead : 1;
    /* 0x3 */ u8 unk_0x3_1 : 3;
    /* 0x3 */ u8 mFadingOut : 1;
    /* 0x3 */ u8 unk_0x3_5 : 3;
}; // size 0x4

struct JAISoundActivity {
    /* 0x0 */ u8 mMute : 1;
    /* 0x0 */ u8 mPaused : 1;
    /* 0x0 */ u8 unk_0x0_2 : 6;
}; // size 0x1

struct JAIAudible;

struct JAIAudience {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual s32 getMaxChannels();
    /* 0x14 */ virtual void deleteAudible(JAIAudible* audible);
    /* 0x18 */ virtual u32 calcPriority(JAIAudible* audible);
    /* 0x1C */ virtual void mixChannelOut(const JASSoundParams& params, JAIAudible* audible, s32 index);
};

struct JAISoundParams {
    /* 0x00 */ u8 unk_0x00[0x5C];
}; // size 0x5C

struct JAISound {
    bool isStopping() const {
        return mStatus.mDead && (!mStatus.mFadingOut || mFader.isOut());
    }

    /* 0x00 */ void* vtbl;
    /* 0x04 */ void* mHandle;
    /* 0x08 */ JAIAudible* mAudible;
    /* 0x0C */ JAIAudience* mAudience;
    /* 0x10 */ u8 unk_0x10[0x8];
    /* 0x18 */ JAISoundID mSoundID;
    /* 0x1C */ JAISoundStatus mStatus;
    /* 0x20 */ u8 unk_0x20[0x4];
    /* 0x24 */ JAISoundFader mFader;
    /* 0x34 */ u32 mPriority;
    /* 0x38 */ u8 unk_0x38[0x4];
    /* 0x3C */ JAISoundParams mSoundParams;
}; // size 0x98

struct JASTrack {
    /* 0x000 */ u8 unk_0x0[0x130];
    /* 0x130 */ JASTrack* mChildren[16];
    /* 0x170 */ u8 unk_0x170[0xD0];
    /* 0x240 */ s32 mTrackStatus;
    /* 0x244 */ u8 unk_0x244[0xC];
}; // size 0x250

struct JAISeq;

struct JAISeqStrategy {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void calc(JAISeq* seq);
    /* 0x10 */ virtual void mixOut(JAISeq* seq, JASSoundParams& params);
};

struct JAISeqStrategyMgr {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual JAISeqStrategy* getStrategy(JAISoundID id);
    /* 0x10 */ virtual void freeStrategy(JAISeqStrategy* strategy);
};

struct JAISeqDataMgr {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual s32 getSeqData(JAISoundID id, JAISeqData* seqData);
};

struct JAISeqMgr {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JAISeqDataMgr* mSeqDataMgr;
};

struct JAISeq {
    /* 0x000 */ u8 mLink[0x10];
    /* 0x010 */ JAISound mSound;
    /* 0x0A8 */ void* vtbl;
    /* 0x0AC */ s32 unk_0xAC;
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ JASSoundParams mParams;
    /* 0x0C8 */ JASTrack mTrack;
    /* 0x318 */ JAISeqData mSeqData;
    /* 0x320 */ u8 mPlaying;
    /* 0x324 */ JAISeqMgr* mSeqMgr;
    /* 0x328 */ JAISeqStrategyMgr* mStrategyMgr;
    /* 0x32C */ JAISeqStrategy* mStrategy;
    /* 0x330 */ JAITempoMgr mTempo;
}; // size 0x340

extern "C" {

extern u8 lbl_804916C0[]; /* JAISeq's vtable */

void fn_80025574(JAISound* self);            /* JAISound::JAISound */
JASTrack* fn_80036188(JASTrack* self);       /* JASTrack::JASTrack */
void* fn_80086E2C(void* self, void* object); /* JSUPtrLink::JSUPtrLink */
void fn_800255A4(JAISound* self, JAISoundID id, const Vec3f* pos, void* audience); /* JAISound::start_JAISound_ */
void fn_800257D4(JAISound* self);                                                 /* JAISound::die_JAISound_ */
void fn_8002585C(JAISound* self);
bool fn_800258A8(JAISound* self);                                                 /* JAISound::calc_JAISound_ */
void fn_800225DC(JAISeq* self);

/* JAISeq::prepare_getSeqData_ */
static inline bool JAISeq_prepareGetSeqData(JAISeq* self) {
    switch (self->mSeqMgr->mSeqDataMgr->getSeqData(self->mSound.mSoundID, &self->mSeqData)) {
    case 0:
        self->mSound.mStatus.mState = 2;
        return false;
    case 1:
        fn_8002585C(&self->mSound);
        return false;
    case 2:
        return true;
    }
    return false;
}

void fn_800254FC(JAISoundParams* self, const JASSoundParams& in, JASSoundParams* out, f32 volume); /* JAISoundParams::mixOutAll */
void fn_80025BCC(JAISound* self, JASTrack* track);                   /* JAISound::initTrack_JAISound_ */
void fn_80036310(JASTrack* self, u32 count);                         /* JASTrack::setChannelMgrCount */
void fn_80036420(JASTrack* self);                                    /* JASTrack::init */
void fn_800367C4(JASTrack* self, s32 index, JASSoundParams* params); /* JASTrack::assignExtBuffer */
void fn_800367D8(JASTrack* self, void* base, u32 offset);            /* JASTrack::setSeqData */
void fn_800367F8(JASTrack* self);                                    /* JASTrack::startSeq */
void fn_80036848(JASTrack* self);                                    /* JASTrack::stopSeq */
void fn_80037F1C(JASTrack* self, bool mute);                         /* JASTrack::mute */
void fn_800383D4(JASTrack* self, bool pause);                        /* JASTrack::pause */
void fn_80038744(JASTrack* self, f32 tempo);                         /* JASTrack::updateTempo */

static inline void JAISeq_stopTrack(JAISeq* self) {
    switch (self->mTrack.mTrackStatus) {
    case 0:
        break;
    case 1:
        fn_80036848(&self->mTrack);
        break;
    case 2:
        break;
    }
}

static inline void JAISeq_startTrack(JAISeq* self, const JASSoundParams& params) {
    if (self->mTrack.mTrackStatus == 2) {
        fn_80036420(&self->mTrack);
    }

    if (self->mSound.mAudible != 0) {
        fn_80025BCC(&self->mSound, &self->mTrack);
    } else {
        fn_800254FC(&self->mSound.mSoundParams, params, &self->mParams, self->mSound.mFader.getIntensity());
        fn_80036310(&self->mTrack, 1);
        fn_800367C4(&self->mTrack, 0, &self->mParams);
    }
    self->mPlaying = TRUE;
    fn_800367D8(&self->mTrack, self->mSeqData.mBase, self->mSeqData.mOffset);
    fn_800367F8(&self->mTrack);
}

JAISeq* fn_80021F24(JAISeq* self, JAISeqMgr* seqMgr, JAISeqStrategyMgr* strategyMgr, s32 param_3) {
    fn_80086E2C(self->mLink, self);
    fn_80025574(&self->mSound);
    self->vtbl = lbl_804916C0;
    self->mSound.vtbl = lbl_804916C0 + 0x8;
    self->mParams.init();
    fn_80036188(&self->mTrack);
    self->mSeqData.mBase = 0;
    self->mSeqData.mOffset = 0;
    self->mTempo.init();
    self->mStrategyMgr = strategyMgr;
    self->mSeqMgr = seqMgr;
    self->unk_0xAC = param_3;
    return self;
}

#pragma use_lmw_stmw on
void fn_80021FF0(JAISeq* self, bool active, const JASSoundParams& params, JAISoundActivity activity) {
    fn_80038744(&self->mTrack, self->mTempo.mTempo);

    JASSoundParams mix;
    mix.init();
    fn_800254FC(&self->mSound.mSoundParams, params, &mix, self->mSound.mFader.getIntensity());
    if (self->mStrategy != 0) {
        self->mStrategy->mixOut(self, mix);
    }

    if (self->mSound.mAudible != 0) {
        s32 channelCount = self->mSound.mAudience->getMaxChannels();
        for (s32 i = 0; i < channelCount; i++) {
            self->mSound.mAudience->mixChannelOut(mix, self->mSound.mAudible, i);
        }
    } else {
        self->mParams.set(mix);
    }

    if (self->mSound.isStopping()) {
        JAISeq_stopTrack(self);
    } else if (active) {
        if (self->mSound.mStatus.mState == 5) {
            if (self->mPlaying) {
                switch (self->mTrack.mTrackStatus) {
                case 2:
                    if (self->mSound.mStatus.unk_0x1_0) {
                        JAISeq_startTrack(self, params);
                    } else {
                        self->mSound.mStatus.die();
                    }
                    break;
                case 1:
                    fn_800383D4(&self->mTrack, self->mSound.mStatus.mPaused || activity.mPaused);
                    fn_80037F1C(&self->mTrack, self->mSound.mStatus.mMute || activity.mMute);
                    break;
                }
            } else {
                JAISeq_startTrack(self, params);
            }
        }
    } else if (self->mSound.mStatus.unk_0x1_0) {
        if (self->mSound.mStatus.unk_0x1_2) {
            fn_800383D4(&self->mTrack, true);
        } else {
            JAISeq_stopTrack(self);
        }
    } else {
        JAISeq_stopTrack(self);
        self->mSound.mStatus.die();
    }
}
#pragma use_lmw_stmw reset

void fn_800223BC(JAISeq* self) {
    fn_800225DC(self);

    if (fn_800258A8(&self->mSound)) {
        self->mTempo.calc();

        if (self->mStrategy != 0) {
            self->mStrategy->calc(self);
        }
    }

    if (self->mSound.isStopping() || self->mSound.mPriority == 0xFFFFFFFF) {
        self->unk_0xB0 = -1;
    } else {
        self->unk_0xB0 = self->unk_0xAC + self->mSound.mPriority;
    }
}

s32 fn_800224B8(JAISeq* self) {
    switch (self->mTrack.mTrackStatus) {
    case 0:
    case 2:
        if (self->mStrategy != 0) {
            self->mStrategyMgr->freeStrategy(self->mStrategy);
            self->mStrategy = 0;
        }
        fn_800257D4(&self->mSound);
        return 1;
    case 1:
        break;
    }
    return 0;
}

void fn_80022540(JAISeq* self, JAISoundID id, const Vec3f* pos, void* audience) {
    fn_800255A4(&self->mSound, id, pos, audience);
    self->mPlaying = 0;

    if (self->mStrategyMgr != 0) {
        self->mStrategy = self->mStrategyMgr->getStrategy(id);
    } else {
        self->mStrategy = 0;
    }
}

s32 fn_800225C8(void) {
    return 0;
}

s32 fn_800225D0(void) {
    return 0;
}

void fn_800225D8(void) {

}

void fn_800225DC(JAISeq* self) {
    switch (self->mSound.mStatus.mState) {
    case 2:
        self->mSound.mStatus.die();
        break;
    case 0:
        if (JAISeq_prepareGetSeqData(self)) {
            self->mSound.mStatus.mState = 5;
        }
        break;
    case 1:
        if (JAISeq_prepareGetSeqData(self)) {
            self->mSound.mStatus.mState = 3;
        }
        break;
    case 4:
        self->mSound.mStatus.mState = 5;
        break;
    case 3:
    case 5:
    case 6:
        break;
    }
}

s32 fn_80022784(s32 arg0) {
    return arg0 + 0xC8;
}

JASTrack* fn_8002278C(JAISeq* self, s32 index) {
    return self->mTrack.mChildren[index];
}

void fn_8002279C(void) {

}

s32 fn_800227A0(s32 arg0) {
    return arg0 + 0x330;
}

}

#pragma cplusplus reset

