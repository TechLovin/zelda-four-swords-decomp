/* Functions from 0x80024B50 to 0x80025368, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio2: JAISeqMgr (names inferred from JAudio2). */
#pragma cplusplus on
struct JAISeqDataMgr;

typedef struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ struct JSUPtrList* mList;
    /* 0x08 */ struct JSUPtrLink* mPrev;
    /* 0x0C */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

typedef struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct JAISeqData {
    /* 0x00 */ u32 mAddr;
    /* 0x04 */ u32 mSize;
} JAISeqData; // size 0x8

typedef struct JAISeqDataRegion {
    /* 0x00 */ u32 mAddr;
    /* 0x04 */ u32 mSize;
} JAISeqDataRegion; // size 0x8

typedef struct JAISound {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 unk_0x4[0x1A];
    /* 0x1E */ u8 mState;
    /* 0x1F */ u8 unk_0x1F[0x79];
} JAISound; // size 0x98

typedef struct JASTrack {
    /* 0x000 */ u8 unk_0x0[0x250];
} JASTrack; // size 0x250

typedef struct JAISeq : public JAISound, public JSUPtrLink {
    /* 0x0A8 */ JASTrack mTrack;
    /* 0x2F8 */ void* mChildren[32];
    /* 0x378 */ u8 unk_0x378[0x24];
    /* 0x39C */ JAISeqData mSeqData;
    /* 0x3A4 */ u8 unk_0x3A4[0x4];
    /* 0x3A8 */ struct JAISeqMgr* mSeqMgr;
    /* 0x3AC */ void* mStrategyMgr;
    /* 0x3B0 */ void* mStrategy;
} JAISeq; // size 0x3B4
#pragma cplusplus reset

typedef struct JAISoundActivity {
    /* 0x0 */ u8 mFlags;
} JAISoundActivity; // size 0x1

typedef struct JAISoundHandle {
    /* 0x0 */ JAISound* mSound;
} JAISoundHandle; // size 0x4

typedef struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
} JASSoundParams; // size 0x14

typedef struct JAITransition {
    /* 0x00 */ f32 mIncrement;
    /* 0x04 */ f32 mTarget;
    /* 0x08 */ u32 mRemainingSteps;
} JAITransition; // size 0xC

typedef struct JAISoundParamsMove {
    /* 0x00 */ JASSoundParams mParams;
    /* 0x14 */ JAITransition mVolume;
    /* 0x20 */ JAITransition mPitch;
    /* 0x2C */ JAITransition mFxMix;
    /* 0x38 */ JAITransition mPan;
    /* 0x44 */ JAITransition mDolby;
} JAISoundParamsMove; // size 0x50

typedef struct JAISeqMgr {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ JAISoundActivity mActivity;
    /* 0x08 */ void* unk_0x8;
    /* 0x0C */ struct JAISeqDataMgr* unk_0xC;
    /* 0x10 */ void* unk_0x10;
    /* 0x14 */ JAISoundParamsMove mParams;
    /* 0x64 */ JSUPtrList mSeqList;
    /* 0x70 */ s32 unk_0x70;
} JAISeqMgr; // size 0x74

extern u8 lbl_804917A8[];      /* the base's vtable */
extern u8 lbl_804917C0[];      /* JAISeqMgr's vtable */
extern JAISeqMgr* lbl_8053A298; /* JASGlobalInstance<JAISeqMgr>::sInstance */

JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 flag); /* JSUPtrList::~JSUPtrList */
void fn_80086F44(JSUPtrList* self);                  /* JSUPtrList::initiate */
void dtor_80084580(void* ptr);                       /* operator delete */

static inline void JASSoundParams_init(JASSoundParams* params) {
    params->mVolume = 1.0f;
    params->mPitch = 1.0f;
    params->mFxMix = 0.0f;
    params->mPan = 0.5f;
    params->mDolby = 0.0f;
}

static inline void JAITransition_init(JAITransition* transition) {
    transition->mIncrement = 0.0f;
    transition->mRemainingSteps = 0;
    transition->mTarget = 0.0f;
}

static inline void JAISoundParamsMove_init(JAISoundParamsMove* move) {
    JASSoundParams_init(&move->mParams);
    JAITransition_init(&move->mVolume);
    JAITransition_init(&move->mPitch);
    JAITransition_init(&move->mFxMix);
    JAITransition_init(&move->mPan);
    JAITransition_init(&move->mDolby);
}

#pragma cplusplus on
extern "C" void fn_80025784(JAISound* self); /* JAISound::stop */

struct JASGenericMemPool;
struct Vec3f;

struct JAISoundID {
    /* 0x0 */ u32 mId;
}; // size 0x4

struct JAISeqDataMgr {
    /* 0x08 */ virtual void unk_vt_0x8();
    /* 0x0C */ virtual s32 getSeqData(JAISoundID id, JAISeqData* seqData);
};

struct JAISoundInfo;
extern "C" JAISoundInfo* lbl_8053A294; /* JASGlobalInstance<JAISoundInfo>::sInstance */

struct JAISoundInfo {
    static JAISoundInfo* getInstance() { return lbl_8053A294; }

    /* 0x08 */ virtual s32 getSoundType(JAISoundID id);
    /* 0x0C */ virtual s32 getCategory(JAISoundID id);
    /* 0x10 */ virtual u32 getPriority(JAISoundID id);
    /* 0x14 */ virtual void getSeInfo(JAISoundID id, void* se);
    /* 0x18 */ virtual void getSeqInfo(JAISoundID id, JAISeq* seq);
    /* 0x1C */ virtual void getStreamInfo(JAISoundID id, void* stream);
};

extern "C" {
void fn_80023CD4(JAISeq* self, JAISoundID id, const Vec3f* pos, void* audience, s32 category, s32 trackCount); /* JAISeq::start */
JAISeq* fn_800251B4(JAISeqMgr* self);                                                                          /* JAISeqMgr::beginStartSeq_ */
bool fn_80025208(JAISeqMgr* self, JAISeq* newSeq, JAISoundHandle* handle);                                     /* JAISeqMgr::endStartSeq_ */
extern u8 lbl_8049175C[];              /* JAISeq's vtable */
extern JASGenericMemPool lbl_804B221C; /* JAISeq's pool */

JAISeq* fn_80023B74(JAISeq* self, JAISeqMgr* mgr, void* strategyMgr); /* JAISeq::JAISeq */
void fn_800246A8(JAISeq* self, const JAISoundParamsMove& params, JAISoundActivity activity);
void fn_80025490(JAISound* self, JAISoundHandle* handle);       /* JAISound::attachHandle */
void* fn_80028A8C(JASGenericMemPool* self, u32 size);           /* JASGenericMemPool::alloc */
void fn_80028AD8(JASGenericMemPool* self, void* ptr, u32 size); /* JASGenericMemPool::free */
JASTrack* fn_8003626C(JASTrack* self, s16 flag);                /* JASTrack::~JASTrack */
JSUPtrLink* fn_80086E44(JSUPtrLink* self, s16 flag);            /* JSUPtrLink::~JSUPtrLink */
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);             /* JSUPtrList::append */
}

static inline void JAISeq_delete(JAISeq* seq) {
    if (seq != NULL) {
        seq->vtbl = lbl_8049175C;
        if (&seq->mTrack != NULL) {
            fn_8003626C(&seq->mTrack, -1);
        }
        if ((JSUPtrLink*)&seq->mObject != NULL) {
            fn_80086E44((JSUPtrLink*)&seq->mObject, 0);
        }
        fn_80028AD8(&lbl_804B221C, seq, sizeof(JAISeq));
    }
}

static inline f32 JAITransition_apply(JAITransition* transition, f32 value) {
    if (transition->mRemainingSteps > 1) {
        transition->mRemainingSteps--;
        value += transition->mIncrement;
    } else if (transition->mRemainingSteps == 1) {
        transition->mRemainingSteps = 0;
        value = transition->mTarget;
    }
    return value;
}

static inline void JAISoundParamsMove_calc(JAISoundParamsMove* move) {
    move->mParams.mVolume = JAITransition_apply(&move->mVolume, move->mParams.mVolume);
    move->mParams.mPitch = JAITransition_apply(&move->mPitch, move->mParams.mPitch);
    move->mParams.mFxMix = JAITransition_apply(&move->mFxMix, move->mParams.mFxMix);
    move->mParams.mDolby = JAITransition_apply(&move->mDolby, move->mParams.mDolby);
    move->mParams.mPan = JAITransition_apply(&move->mPan, move->mParams.mPan);
}

extern "C" {
void fn_80024150(JAISeq* self);
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link); /* JSUPtrList::remove */
}

/* JAISeqMgr::freeDeadSeq_ */
static inline void JAISeqMgr_freeDeadSeq(JAISeqMgr* self) {
    JSUPtrLink* link = self->mSeqList.mHead;
    while (link != NULL) {
        JSUPtrLink* next = link->mNext;
        JAISeq* seq = (JAISeq*)link->mObject;
        if (seq->mState == 6) {
            fn_80087298(&self->mSeqList, link);
            JAISeq_delete(seq);
        }
        link = next;
    }
}

/* JAISeqDataRegion::intersects */
static inline bool intersects(const JAISeqDataRegion& region, const JAISeqData& seqData) {
    if (region.mAddr + region.mSize < seqData.mAddr) {
        return false;
    }
    if (seqData.mAddr + seqData.mSize < region.mAddr) {
        return false;
    }
    return true;
}

static inline bool intersectsRange(u32 start, u32 end, const JAISeqData& seqData) {
    if (end < seqData.mAddr) {
        return false;
    }
    if (seqData.mAddr + seqData.mSize < start) {
        return false;
    }
    return true;
}

/* JSUListIterator<JAISeq> */
struct JAISeqIterator {
    /* 0x0 */ JSUPtrLink* mLink;

    JAISeqIterator(JSUPtrLink* link) : mLink(link) {}
    JAISeq* getObject() const { return (JAISeq*)mLink->mObject; }
    void next() { mLink = mLink->mNext; }
}; // size 0x4

static inline s32 releaseSeqList(JSUPtrList* list, u32 size, u32 addr) {
    bool found = false;

    for (JAISeqIterator it(list->mHead); it.mLink != 0; it.next()) {
        JAISeq* seq = it.getObject();
        if (intersectsRange(addr, addr + size, seq->mSeqData)) {
            fn_80025784(seq);
            found = true;
        }
    }
    s32 result = 2;
    if (found) {
        result = 1;
    }
    return result;
}

static inline bool intersectsLink(u32 addr, u32 size, const JSUPtrLink* link) {
    if (addr + size < ((JAISeq*)link->mObject)->mSeqData.mAddr) {
        return false;
    }
    if (((JAISeq*)link->mObject)->mSeqData.mAddr + ((JAISeq*)link->mObject)->mSeqData.mSize < addr) {
        return false;
    }
    return true;
}
#pragma cplusplus reset

void* fn_80024B50(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_804917A8;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_80491790[];
void* fn_80024B98(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80491790;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" bool fn_80024BE0(JAISeqMgr* self, const JAISeqDataRegion& region) {
    u32 size = region.mSize;
    u32 addr = region.mAddr;

    for (JSUPtrLink* link = self->mSeqList.mHead; link != 0; link = link->mNext) {
        if (intersectsLink(addr, size, link)) {
            return true;
        }
    }
    return false;
}

#pragma cplusplus on
extern "C" s32 fn_80024C4C(JAISeqMgr* self, const JAISeqDataRegion region) {
    u32 size = region.mSize;
    u32 addr = region.mAddr;
    bool found = false;
    s32 result;

    for (JSUPtrLink* link = self->mSeqList.mHead; link != 0; link = link->mNext) {
        JAISeq* seq = (JAISeq*)link->mObject;
        if (intersectsRange(addr, addr + size, seq->mSeqData)) {
            fn_80025784(seq);
            found = true;
        }
    }
    result = 2;
    if (found) {
        result = 1;
    }
    return result;
}
#pragma cplusplus reset
extern "C" JAISeqMgr* fn_80024CF8(JAISeqMgr* self, u8 setInstance) {
    if (setInstance) {
        lbl_8053A298 = self;
    }
    self->vtbl = lbl_804917A8;
    self->vtbl = lbl_804917C0;
    self->unk_0x8 = NULL;
    JASSoundParams_init(&self->mParams.mParams);
    fn_80086F44(&self->mSeqList);
    self->unk_0xC = 0;
    self->unk_0x10 = NULL;
    self->unk_0x70 = 0x10;
    JAISoundParamsMove_init(&self->mParams);
    self->mActivity.mFlags = 0;
    return self;
}

#pragma use_lmw_stmw on
extern "C" bool fn_80024DEC(JAISeqMgr* self, JAISoundID id, JAISoundHandle* handle, const Vec3f* pos) {
    if (handle != 0 && handle->mSound != 0) {
        fn_80025784(handle->mSound);
    }
    JAISoundInfo* soundInfo = JAISoundInfo::getInstance();
    s32 category = soundInfo != 0 ? soundInfo->getCategory(id) : -1;
    JAISeqData seqData;
    seqData.mAddr = 0;
    seqData.mSize = 0;
    if (self->unk_0xC->getSeqData(id, &seqData) == 0) {
        return false;
    }
    JAISeq* seq = fn_800251B4(self);
    if (seq != 0) {
        fn_80023CD4(seq, id, pos, self->unk_0x8, category, self->unk_0x70);
        if (fn_80025208(self, seq, handle)) {
            if (soundInfo != 0) {
                soundInfo->getSeqInfo(id, seq);
            }
            return true;
        }
    }
    return false;
}

extern "C" void fn_80024F2C(JAISeqMgr* self) {
    JAISoundParamsMove_calc(&self->mParams);
    for (JSUPtrLink* link = self->mSeqList.mHead; link != NULL; link = link->mNext) {
        fn_80024150((JAISeq*)link->mObject);
    }
    JAISeqMgr_freeDeadSeq(self);
}

#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80025118(JAISeqMgr* self) {
    for (JSUPtrLink* link = self->mSeqList.mHead; link != 0; link = link->mNext) {
        fn_80025784((JAISound*)link->mObject);
    }
}
#pragma cplusplus reset

extern "C" void fn_80025158(JAISeqMgr* self) {
    for (JSUPtrLink* link = self->mSeqList.mHead; link != NULL; link = link->mNext) {
        fn_800246A8((JAISeq*)link->mObject, self->mParams, self->mActivity);
    }
}

extern "C" JAISeq* fn_800251B4(JAISeqMgr* self) {
    JAISeq* seq = (JAISeq*)fn_80028A8C(&lbl_804B221C, sizeof(JAISeq));
    if (seq != 0) {
        seq = fn_80023B74(seq, self, self->unk_0x10);
    }
    return seq;
}

#pragma cplusplus on
extern "C" bool fn_80025208(JAISeqMgr* self, JAISeq* newSeq, JAISoundHandle* handle) {
    JAISeq* seq = (JAISeq*)newSeq->mObject;
    if (seq != 0) {
        if (seq->mState != 6) {
            fn_80086F58(&self->mSeqList, newSeq);
            if (handle != 0) {
                fn_80025490(seq, handle);
            }
            return 1;
        }
        JAISeq_delete(seq);
    }
    return 0;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma dont_inline on
JAISeqMgr* fn_800252D4(JAISeqMgr* self, s16 flag) {
    if (self != NULL) {
        self->vtbl = lbl_804917C0;
        if (&self->mSeqList != NULL) {
            fn_80086EDC(&self->mSeqList, 0);
        }
        fn_80024B50(self, 0);
        if (self != NULL) {
            if (lbl_8053A298 == self) {
                lbl_8053A298 = NULL;
            }
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma dont_inline reset
