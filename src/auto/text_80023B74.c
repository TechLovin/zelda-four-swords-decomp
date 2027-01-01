/* Functions from 0x80023B74 to 0x80024A0C, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio2: JAISeq (names inferred from JAudio2). */
#pragma cplusplus on

struct JASGenericMemPool;
struct JAISe;
struct JAISeq;
struct JAIStream;

extern "C" {
BOOL OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 level);
}

struct JASCriticalSection {
    JASCriticalSection() { mInterruptState = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mInterruptState); }

    /* 0x0 */ s32 mInterruptState;
}; // size 0x4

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

    void forceOut() {
        mIntensity = 0.0f;
        mTransition.zero();
    }

    /* 0x0 */ f32 mIntensity;
    /* 0x4 */ JAITransition mTransition;
}; // size 0x10

struct JAISoundParamsMove {
    /* 0x00 */ JASSoundParams mParams;
    /* 0x14 */ JAITransition mTransitions[5];
}; // size 0x50

struct JAISoundChild {
    /* 0x00 */ JAISoundParamsMove mMove;
    /* 0x50 */ JASSoundParams mParams;
}; // size 0x64

struct JAITempoMgr {
    void init() {
        mTempo = 1.0f;
        mTransition.zero();
    }

    void calc() { mTempo = mTransition.apply(mTempo); }

    /* 0x0 */ f32 mTempo;
    /* 0x4 */ JAITransition mTransition;
}; // size 0x10

struct JASTrack {
    JASTrack* getChild(u32 index) { return mChildren[index]; }
    u32 getStatus() const { return mTrackStatus; }
    bool isStopped() const { return getStatus() == 0 || getStatus() == 2; }

    /* 0x000 */ u8 unk_0x0[0x130];
    /* 0x130 */ JASTrack* mChildren[16];
    /* 0x170 */ u8 unk_0x170[0xD0];
    /* 0x240 */ s32 mTrackStatus;
    /* 0x244 */ u8 unk_0x244[0xC];
}; // size 0x250

struct JAISoundParamsProperty {
    /* 0x0 */ f32 mVolume;
    /* 0x4 */ f32 mFxMix;
    /* 0x8 */ f32 mPitch;
}; // size 0xC

struct JAISoundParams {
    /* 0x00 */ JAISoundParamsProperty mProperty;
    /* 0x0C */ JAISoundParamsMove mMove;
}; // size 0x5C

struct JAISoundActivity {
    JAISoundActivity() {}
    JAISoundActivity(const JAISoundActivity& other) { *(u8*)this = *(const u8*)&other; }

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

struct JAISoundID {
    JAISoundID() {}
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    bool isAnonymous() const { return mId == 0xFFFFFFFF; }

    /* 0x0 */ u32 mId;
}; // size 0x4

struct JAISound {
    /* 0x08 */ virtual s32 getNumChild();
    /* 0x0C */ virtual JAISoundChild* getChild(s32 index);
    /* 0x10 */ virtual void releaseChild(s32 index);
    /* 0x14 */ virtual JAISe* asSe();
    /* 0x18 */ virtual JAISeq* asSeq();
    /* 0x1C */ virtual JAIStream* asStream();
    /* 0x20 */ virtual JASTrack* getTrack();
    /* 0x24 */ virtual JASTrack* getChildTrack(s32 index);

    /* 0x04 */ void* mHandle;
    /* 0x08 */ JAIAudible* mAudible;
    /* 0x0C */ JAIAudience* mAudience;
    /* 0x10 */ u8 unk_0x10[0x8];
    /* 0x18 */ JAISoundID mSoundID;
    /* 0x1C */ JAISoundActivity mActivity;
    /* 0x1D */ u8 unk_0x1D;
    /* 0x1E */ u8 mState;
    /* 0x1F */ u8 mDead : 1;
    /* 0x1F */ u8 unk_0x1F_1 : 3;
    /* 0x1F */ u8 unk_0x1F_4 : 1;
    /* 0x1F */ u8 unk_0x1F_5 : 3;
    /* 0x20 */ u32 mUserData;
    /* 0x24 */ JAISoundFader mFader;
    /* 0x34 */ u8 unk_0x34[0x8];
    /* 0x3C */ JAISoundParams mSoundParams;
}; // size 0x98

struct JSUPtrLink {
    /* 0x0 */ void* mObject;
    /* 0x4 */ void* mList;
    /* 0x8 */ JSUPtrLink* mPrev;
    /* 0xC */ JSUPtrLink* mNext;
}; // size 0x10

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

struct JAISeqData {
    /* 0x0 */ void* mBase;
    /* 0x4 */ u32 mOffset;
}; // size 0x8

struct JAISeqDataMgr {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual s32 getSeqData(JAISoundID id, JAISeqData* seqData);
};

struct JAISeqMgr {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JAISeqDataMgr* mSeqDataMgr;
};

/* The part of JAISeq that its constructor sets up through its own pointer */
extern "C" JASTrack* fn_80036188(JASTrack* self); /* JASTrack::JASTrack */

struct JAISeqInner {
    void init() {
        fn_80036188(&mTrack);
        mTempoMgr.init();
        mParams.init();
        mSeqData.mBase = 0;
        mSeqData.mOffset = 0;
    }

    void clearChildren() {
        for (int i = 0; i < 32; i++) {
            mChildren[i] = 0;
        }
    }

    /* 0x000 */ JASTrack mTrack;
    /* 0x250 */ JAISoundChild* mChildren[32];
    /* 0x2D0 */ JAITempoMgr mTempoMgr;
    /* 0x2E0 */ JASSoundParams mParams;
    /* 0x2F4 */ JAISeqData mSeqData;
}; // size 0x2FC

struct JAISeq : public JAISound, public JSUPtrLink, public JAISeqInner {
    /* 0x3A4 */ s32 unk_0x3A4;
    /* 0x3A8 */ struct JAISeqMgr* mSeqMgr;
    /* 0x3AC */ JAISeqStrategyMgr* mStrategyMgr;
    /* 0x3B0 */ JAISeqStrategy* mStrategy;
}; // size 0x3B4

extern "C" {
extern JASGenericMemPool lbl_804B220C; /* JAISoundChild's pool */

s32 OSRestoreInterrupts(s32 level);
void dtor_80084580(void* ptr);                                            /* operator delete */
void fn_800255A4(JAISound* self, JAISoundID id, const struct Vec3f* pos, void* audience); /* JAISound::start_JAISound_ */
void fn_800257D4(JAISound* self);                                         /* JAISound::die_JAISound_ */
bool fn_800258A8(JAISound* self);                                         /* JAISound::calc_JAISound_ */
void fn_80025D68(JAISoundChild* self);                                    /* JAISoundChild::init */
void fn_80025E38(JAISoundChild* self);                                    /* JAISoundChild::calc */
JASTrack* fn_8003626C(JASTrack* self, s16 shouldDelete);                  /* JASTrack::~JASTrack */
void fn_80023D84(JAISeq* self, s32 trackCount);                           /* JAISeq::reserveChildTracks_ */
void fn_80024244(JAISeq* self);                                           /* JAISeq::die_JAISeq_ */
void* fn_80028A8C(JASGenericMemPool* self, u32 size);                     /* JASGenericMemPool::alloc */
void fn_80028AD8(JASGenericMemPool* self, void* ptr, u32 size);           /* JASGenericMemPool::free */
void fn_800367C4(JASTrack* self, s32 index, JASSoundParams* params);      /* JASTrack::assignExtBuffer */

void fn_800254FC(JAISoundParams* self, const JASSoundParams& in, JASSoundParams* out, f32 volume); /* JAISoundParams::mixOutAll */
void fn_80025DE0(JAISoundChild* self, JASTrack* track);                   /* JAISoundChild::mixOut */
void fn_80037F1C(JASTrack* self, bool mute);                              /* JASTrack::mute */
void fn_800383D4(JASTrack* self, bool pause);                             /* JASTrack::pause */
void fn_80038744(JASTrack* self, f32 tempo);                              /* JASTrack::updateTempo */

JASCriticalSection* dtor_8002449C(JASCriticalSection* self, s16 shouldDelete);
void fn_800244F0(JAISeq* self, const JASSoundParams& params, JAISoundActivity activity); /* JAISeq::mixOut_ */
s32 fn_8002488C(void);
JAISoundChild* fn_80024894(JAISeq* self, s32 index);
void fn_8002493C(JAISeq* self, s32 index);
JASTrack* fn_800249C0(JAISeq* self);
JASTrack* fn_800249C8(JAISeq* self, u32 index);
void fn_80024A00(void);
JAITempoMgr* fn_80024A04(JAISeq* self);
}

extern "C" {
extern JASGenericMemPool lbl_804B21BC;                     /* JASTrack's pool */
JASTrack* fn_80036188(JASTrack* self);                     /* JASTrack::JASTrack */
BOOL fn_80036BA8(JASTrack* self, s32 index, JASTrack* child); /* JASTrack::connectChild */
}

/* JASMemPool::alloc, with interrupts disabled */
static inline void* JASMemPool_alloc(JASGenericMemPool* pool, u32 size) {
    JASCriticalSection cs;
    return fn_80028A8C(pool, size);
}

/* JASTrack::operator new */
static inline void* JASTrack_alloc() {
    return JASMemPool_alloc(&lbl_804B21BC, sizeof(JASTrack));
}

/* the constructor call of new JASTrack */
static inline JASTrack* JASTrack_construct(JASTrack* track) {
    if (track != 0) {
        track = fn_80036188(track);
    }
    return track;
}

extern "C" {
extern u8 lbl_8049175C[];                    /* JAISeq's vtable */
void fn_80025574(JAISound* self);            /* JAISound::JAISound */
void* fn_80086E2C(void* self, void* object); /* JSUPtrLink::JSUPtrLink */
}

/* JAISeq::releaseChildTracks_ (name inferred) */
static inline void JAISeq_releaseChildTracks(JAISeq* self) {
    JASTrack* track;
    u32 group;
    u32 index;

    for (group = 0; group < 2; group++) {
        track = self->mTrack.mChildren[group];
        if (track != 0) {
            for (index = 0; index < 16; index++) {
                if (track->mChildren[index] != 0) {
                    fn_8003626C(track->mChildren[index], 1);
                }
            }
            fn_8003626C(track, 1);
        }
    }
}

extern "C" JAISeq* fn_80023B74(JAISeq* self, JAISeqMgr* seqMgr, JAISeqStrategyMgr* strategyMgr) {
    fn_80025574(self);
    fn_80086E2C(&self->mObject, self);
    *(void**)self = lbl_8049175C;
    self->init();
    self->mSeqMgr = seqMgr;
    self->mStrategyMgr = strategyMgr;
    self->mParams.init();
    self->clearChildren();
    return self;
}

extern "C" void fn_80023CD4(JAISeq* self, JAISoundID id, const struct Vec3f* pos, void* audience, s32 param_4, s32 trackCount) {
    self->unk_0x3A4 = param_4;
    fn_80023D84(self, trackCount);
    fn_800255A4(self, id, pos, audience);

    if (self->mStrategyMgr != 0) {
        self->mStrategy = self->mStrategyMgr->getStrategy(id);
    } else {
        self->mStrategy = 0;
    }
}

#pragma use_lmw_stmw on
extern "C" void fn_80023D84(JAISeq* self, s32 trackCount) {
    for (s32 group = 0; group < 2; group++) {
        JASTrack* track;
        {
            JASCriticalSection cs;
            track = (JASTrack*)fn_80028A8C(&lbl_804B21BC, sizeof(JASTrack));
        }
        if (track != 0) {
            track = fn_80036188(track);
        }
        if (track != 0) {
            fn_80036BA8(&self->mTrack, group, track);
            for (s32 index = 0; index < 16; index++) {
                if (group * 16 + index < trackCount) {
                    JASTrack* child;
                    {
                        JASCriticalSection cs;
                        child = (JASTrack*)fn_80028A8C(&lbl_804B21BC, sizeof(JASTrack));
                    }
                    if (child != 0) {
                        child = fn_80036188(child);
                    }
                    if (child != 0) {
                        fn_80036BA8(track, index, child);
                    }
                }
            }
        }
    }
}
#pragma use_lmw_stmw reset

extern "C" {
void fn_8002585C(JAISound* self);                            /* JAISound::stop_JAISound_ */
void fn_80025BCC(JAISound* self, JASTrack* track);           /* JAISound::initTrack_JAISound_ */
void fn_80036310(JASTrack* self, u32 count);                 /* JASTrack::setChannelMgrCount */
void fn_800367D8(JASTrack* self, void* base, u32 offset);    /* JASTrack::setSeqData */
void fn_800367F8(JASTrack* self);                            /* JASTrack::startSeq */
}

/* JAISeq::prepare_getSeqData_ (name inferred) */
static inline bool JAISeq_prepareGetSeqData(JAISeq* self) {
    if (self->mSoundID.isAnonymous()) {
        return true;
    }

    JAISeqDataMgr* dataMgr = self->mSeqMgr->mSeqDataMgr;
    switch (dataMgr->getSeqData(self->mSoundID, &self->mSeqData)) {
        case 0:
            self->mState = 2;
            break;
        case 1:
            fn_8002585C(self);
            return false;
        case 2:
            return true;
    }
    return false;
}

/* JAISeq::playSeqData_ (name inferred) */
static inline void JAISeq_playSeqData(JAISeq* self, const JASSoundParams& params, JAISoundActivity activity) {
    fn_800367D8(&self->mTrack, self->mSeqData.mBase, self->mSeqData.mOffset);
    if (self->mAudible != 0) {
        fn_80025BCC(self, &self->mTrack);
    } else {
        fn_80036310(&self->mTrack, 1);
        fn_800367C4(&self->mTrack, 0, &self->mParams);
    }
    fn_800244F0(self, params, activity);
    fn_800367F8(&self->mTrack);
}

static inline void JAISeq_startSeqData(JAISeq* self, const JASSoundParams& params, JAISoundActivity activity) {
    self->mState = 5;
    fn_800367D8(&self->mTrack, self->mSeqData.mBase, self->mSeqData.mOffset);
    if (self->mAudible != 0) {
        fn_80025BCC(self, &self->mTrack);
    } else {
        fn_80036310(&self->mTrack, 1);
        fn_800367C4(&self->mTrack, 0, &self->mParams);
    }
    fn_800244F0(self, params, activity);
    fn_800367F8(&self->mTrack);
}

extern "C" bool fn_80023E8C(JAISeq* self, const JASSoundParams& params, JAISoundActivity activity) {
    switch (self->mState) {
        case 2:
            self->unk_0x1F_4 = 0;
            self->mDead = 1;
            break;
        case 0:
            if (JAISeq_prepareGetSeqData(self)) {
                self->mState = 5;
                JAISeq_playSeqData(self, params, activity);
                return true;
            }
            break;
        case 1:
            if (JAISeq_prepareGetSeqData(self)) {
                self->mState = 3;
            }
            return false;
        case 4:
            JAISeq_startSeqData(self, params, activity);
            return true;
        case 5:
            return true;
        case 3:
        case 6:
            break;
    }
    return false;
}

extern "C" void fn_80024150(JAISeq* self) {
    if (self->mTrack.mTrackStatus == 2 || (self->mTrack.mTrackStatus == 0 && self->mState == 2)) {
        fn_80024244(self);
        return;
    }

    if (fn_800258A8(self)) {
        self->mTempoMgr.calc();
        for (s32 i = 0; i < 32; i++) {
            if (self->mChildren[i] != 0) {
                fn_80025E38(self->mChildren[i]);
            }
        }
        if (self->mStrategy != 0) {
            self->mStrategy->calc(self);
        }
    }
}

#pragma use_lmw_stmw on
extern "C" void fn_80024244(JAISeq* self) {
    for (s32 i = 0; i < 32; i++) {
        if (self->mChildren[i] != 0) {
            fn_80028AD8(&lbl_804B220C, self->mChildren[i], sizeof(JAISoundChild));
            self->mChildren[i] = 0;
        }
    }

    if (self->mStrategy != 0) {
        self->mStrategyMgr->freeStrategy(self->mStrategy);
        self->mStrategy = 0;
    }

    JAISeq_releaseChildTracks(self);
    fn_800257D4(self);
}

extern "C" void fn_80036848(JASTrack* self); /* JASTrack::stopSeq */
#pragma use_lmw_stmw on
extern "C" bool fn_80024338(JAISeq* self) {
    if (self->mTrack.isStopped()) {
        fn_80024244(self);
        return true;
    }

    self->mFader.forceOut();
    self->mDead = 1;
    {
        JASCriticalSection cs;
        fn_80036848(&self->mTrack);
    }
    return false;
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset
JASCriticalSection* dtor_8002449C(JASCriticalSection* self, s16 shouldDelete) {
    if (self != NULL) {
        OSRestoreInterrupts(self->mInterruptState);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800244F0(JAISeq* self, const JASSoundParams& params, JAISoundActivity activity) {
    fn_80038744(&self->mTrack, self->mTempoMgr.mTempo);
    fn_80037F1C(&self->mTrack, activity.mMute || self->mActivity.mMute);
    fn_800383D4(&self->mTrack, activity.mPaused || self->mActivity.mPaused);

    JASSoundParams mix;
    mix.init();
    fn_800254FC(&self->mSoundParams, params, &mix, self->mFader.getIntensity());
    if (self->mStrategy != 0) {
        self->mStrategy->mixOut(self, mix);
    }

    if (self->mAudible != 0) {
        s32 channelCount = self->mAudience->getMaxChannels();
        for (s32 i = 0; i < channelCount; i++) {
            self->mAudience->mixChannelOut(mix, self->mAudible, i);
        }
    } else {
        self->mParams.set(mix);
        for (s32 i = 0; i < 32; i++) {
            if (self->mChildren[i] != 0) {
                JASTrack* track = fn_800249C8(self, i);
                if (track != 0) {
                    fn_80025DE0(self->mChildren[i], track);
                }
            }
        }
    }
}

extern "C" bool fn_80023E8C(JAISeq* self, const JASSoundParams& params, JAISoundActivity activity); /* JAISeq::prepare_ */
extern "C" void fn_800246A8(JAISeq* self, const JASSoundParams& params, JAISoundActivity activity) {
    if (fn_80023E8C(self, params, activity) && self->mTrack.mTrackStatus == 1) {
        fn_800244F0(self, params, activity);
    }
}

s32 fn_8002488C(void) {
    return 32;
}

JAISoundChild* fn_80024894(JAISeq* self, s32 index) {
    if (self->mChildren[index] != 0) {
        return self->mChildren[index];
    }

    JAISoundChild* child = (JAISoundChild*)fn_80028A8C(&lbl_804B220C, sizeof(JAISoundChild));
    if (child != 0) {
        child->mMove.mParams.init();
        child->mParams.init();
        fn_80025D68(child);
    }
    self->mChildren[index] = child;
    if (self->mChildren[index] == 0) {
        return 0;
    }
    return self->mChildren[index];
}

void fn_8002493C(JAISeq* self, s32 index) {
    if (self->mTrack.mTrackStatus == 1 && self->mChildren[index] != 0) {
        JASTrack* track = self->getChildTrack(index);
        if (track != 0) {
            fn_800367C4(track, 0, 0);
        }
        fn_80028AD8(&lbl_804B220C, self->mChildren[index], sizeof(JAISoundChild));
        self->mChildren[index] = 0;
    }
}

JASTrack* fn_800249C0(JAISeq* self) {
    return &self->mTrack;
}

JASTrack* fn_800249C8(JAISeq* self, u32 index) {
    u32 group = index / 16;
    JASTrack* track = self->mTrack.mChildren[group];
    if (track != 0) {
        return track->mChildren[index - group * 16];
    }
    return 0;
}

void fn_80024A00(void) {

}

JAITempoMgr* fn_80024A04(JAISeq* self) {
    return &self->mTempoMgr;
}

