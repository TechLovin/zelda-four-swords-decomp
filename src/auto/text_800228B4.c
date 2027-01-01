/* Functions from 0x800228B4 to 0x80023A68, found by decomp-toolkit. */
#include "common.h"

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

/* JSystem's JAudio2: JAISeqMgr. */
typedef struct JAISeqData {
    /* 0x00 */ u32 mAddr;
    /* 0x04 */ u32 mSize;
} JAISeqData; // size 0x8

typedef struct JAISeqDataRegion {
    /* 0x00 */ u32 mAddr;
    /* 0x04 */ u32 mSize;
} JAISeqDataRegion; // size 0x8

typedef struct JAISoundID {
    /* 0x0 */ union {
        u32 mId;
        struct {
            /* 0x0 */ u8 mSection;
            /* 0x1 */ u8 mCategory;
            /* 0x2 */ u16 mIndex;
        } mParts;
    };
} JAISoundID; // size 0x4

typedef struct JAISound {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 unk_0x4[0x14];
    /* 0x18 */ JAISoundID mSoundID;
    /* 0x1C */ u8 mStatus_0x80 : 1;
    /* 0x1C */ u8 mPaused : 1;
    /* 0x1D */ u8 unk_0x1D;
    /* 0x1E */ u8 mState;
    /* 0x1F */ u8 mDead : 1;
    /* 0x1F */ u8 unk_0x1F_1 : 3;
    /* 0x1F */ u8 mFadingOut : 1;
    /* 0x1F */ u8 unk_0x1F_5 : 3;
    /* 0x20 */ u8 unk_0x20[0x4];
    /* 0x24 */ f32 mFadeIntensity;
    /* 0x28 */ f32 mFadeIncrement;
    /* 0x2C */ f32 mFadeTarget;
    /* 0x30 */ u32 mFadeRemainingSteps;
    /* 0x34 */ u8 unk_0x34[0x64];
} JAISound; // size 0x98

typedef struct JASTrack {
    /* 0x000 */ u8 unk_0x0[0x250];
} JASTrack; // size 0x250

typedef struct JAISeq {
    /* 0x000 */ u8 unk_0x0[0x10];
    /* 0x010 */ JAISound mSound;
    /* 0x0A8 */ u8 unk_0xA8[0x8];
    /* 0x0B0 */ u32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x264];
    /* 0x318 */ JAISeqData mSeqData;
} JAISeq;

typedef struct JAISe {
    /* 0x000 */ JSUPtrLink mLink;
    /* 0x010 */ JAISound mSound;
    /* 0x0A8 */ void* vtbl;
    /* 0x0AC */ s32 unk_0xAC; /* start of the member that holds the priority and the track */
    /* 0x0B0 */ u32 mPriority;
    /* 0x0B4 */ u8 unk_0xB4[0x14];
    /* 0x0C8 */ JASTrack mTrack;
    /* 0x318 */ JAISeqData mSeqData;
    /* 0x320 */ u8 unk_0x320[0x20];
} JAISe; // size 0x340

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
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ JAISoundParamsMove mParams;
    /* 0x58 */ JSUPtrList mSeqList;
} JAISeqMgr;

typedef struct JAISeCategoryMgr {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ void* unk_0x4; /* audience, the manager's if NULL */
    /* 0x08 */ JAISoundParamsMove mParams;
    /* 0x58 */ JSUPtrList mSeList;
    /* 0x64 */ s32 unk_0x64;
    /* 0x68 */ s32 unk_0x68;
} JAISeCategoryMgr; // size 0x6C

typedef struct JAISoundActivity {
    /* 0x0 */ u8 mFlags; /* 0x80: mute, 0x40: pause */
} JAISoundActivity; // size 0x1

typedef struct JAISeMgr {
    /* 0x000 */ void* vtbl;
    /* 0x004 */ JAISoundActivity unk_0x4;
    /* 0x008 */ void* unk_0x8;
    /* 0x00C */ void* unk_0xC;
    /* 0x010 */ void* unk_0x10;
    /* 0x014 */ JAISeCategoryMgr mCategories[16];
    /* 0x6D4 */ JAISoundParamsMove mParams;
} JAISeMgr; // size 0x724

typedef struct JAISeCategoryArrangementItem {
    /* 0x0 */ u8 mMaxActiveSe;
    /* 0x1 */ u8 mMaxInactiveSe;
} JAISeCategoryArrangementItem; // size 0x2

typedef struct JAISeCategoryArrangement {
    /* 0x00 */ JAISeCategoryArrangementItem mItems[16];
} JAISeCategoryArrangement; // size 0x20

extern u8 lbl_80491718[];       /* JAISeMgr's vtable */
extern u8 lbl_8049172C[];       /* JAISeCategoryMgr's vtable */
extern u8 lbl_804917A8[];       /* their base's vtable */
extern JAISeMgr* lbl_8053A29C;  /* JASGlobalInstance<JAISeMgr>::sInstance */

void* fn_80024B50(void* self, s16 flag);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 flag);                         /* JSUPtrList::~JSUPtrList */
void dtor_80084580(void* ptr);                                               /* operator delete */
JAISeCategoryMgr* fn_80022D44(JAISeCategoryMgr* self, s16 flag);
JAISeCategoryMgr* fn_80022DBC(JAISeCategoryMgr* self);
void fn_800223BC(JAISeq* self);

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

/* Moves the value one step closer to the transition's target */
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

static inline void JAISoundParamsMove_init(JAISoundParamsMove* move) {
    JASSoundParams_init(&move->mParams);
    JAITransition_init(&move->mVolume);
    JAITransition_init(&move->mPitch);
    JAITransition_init(&move->mFxMix);
    JAITransition_init(&move->mPan);
    JAITransition_init(&move->mDolby);
}

static inline void JAISoundParamsMove_calc(JAISoundParamsMove* move) {
    move->mParams.mVolume = JAITransition_apply(&move->mVolume, move->mParams.mVolume);
    move->mParams.mPitch = JAITransition_apply(&move->mPitch, move->mParams.mPitch);
    move->mParams.mFxMix = JAITransition_apply(&move->mFxMix, move->mParams.mFxMix);
    move->mParams.mDolby = JAITransition_apply(&move->mDolby, move->mParams.mDolby);
    move->mParams.mPan = JAITransition_apply(&move->mPan, move->mParams.mPan);
}

s32 fn_800224B8(JAISeq* self);
void fn_80025784(void* self);
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);

static inline void JAISeCategoryMgr_stop(JAISeCategoryMgr* self) {
    JSUPtrLink* link;

    for (link = self->mSeList.mHead; link != NULL; link = link->mNext) {
        fn_80025784(&((JAISe*)link->mObject)->mSound);
    }
}

void fn_800256C8(JAISound* self, u32 fadeCount); /* JAISound::stop */

static inline void JAISeCategoryMgr_stopFade(JAISeCategoryMgr* self, u32 fadeCount) {
    JSUPtrLink* link;

    for (link = self->mSeList.mHead; link != NULL; link = link->mNext) {
        fn_800256C8(&((JAISe*)link->mObject)->mSound, fadeCount);
    }
}

static inline void JAISeCategoryMgr_stopSoundID(JAISeCategoryMgr* self, u32 id) {
    if (id != 0xFFFFFFFF) {
        JSUPtrLink* link;

        for (link = self->mSeList.mHead; link != NULL; link = link->mNext) {
            JAISe* se = link->mObject;

            if (se->mSound.mSoundID.mId == id) {
                fn_80025784(&se->mSound);
            }
        }
    }
}

void fn_80021FF0(JAISe* self, u8 active, const JASSoundParams* params, JAISoundActivity activity); /* JAISe::mixOut_ */
void fn_8002DC74(JASSoundParams* self, const JASSoundParams* a, const JASSoundParams* b); /* JASSoundParams::combine */

/* Mixes the category's sounds: only the first mMaxActiveSe ones are active, if there's a limit */
static inline void JAISeCategoryMgr_mixOut(JAISeCategoryMgr* self, const JASSoundParams* params, JAISoundActivity activity) {
    s32 count = self->unk_0x68;
    JSUPtrLink* link = self->mSeList.mHead;

    if (count > 0) {
        while (link != NULL && count > 0 && ((JAISe*)link->mObject)->mPriority != 0xFFFFFFFF) {
            fn_80021FF0(link->mObject, TRUE, params, activity);
            link = link->mNext;
            count--;
        }
        while (link != NULL) {
            fn_80021FF0(link->mObject, FALSE, params, activity);
            link = link->mNext;
        }
    } else {
        while (link != NULL && ((JAISe*)link->mObject)->mPriority != 0xFFFFFFFF) {
            fn_80021FF0(link->mObject, TRUE, params, activity);
            link = link->mNext;
        }
        while (link != NULL) {
            fn_80021FF0(link->mObject, FALSE, params, activity);
            link = link->mNext;
        }
    }
}

struct JASGenericMemPool;

extern u8 lbl_804916C0[];                    /* JAISe's vtables */
extern struct JASGenericMemPool lbl_804B222C; /* JAISe's pool */

JASTrack* fn_8003626C(JASTrack* self, s16 flag);                       /* JASTrack::~JASTrack */
JSUPtrLink* fn_80086E44(JSUPtrLink* self, s16 flag);                   /* JSUPtrLink::~JSUPtrLink */
void fn_80028AD8(struct JASGenericMemPool* self, void* ptr, u32 size); /* JASGenericMemPool::free */

static inline void JAISe_delete(JAISe* se) {
    if (se != NULL) {
        se->vtbl = lbl_804916C0;
        se->mSound.vtbl = lbl_804916C0 + 0x8;
        if (&se->unk_0xAC != NULL) {
            fn_8003626C(&se->mTrack, -1);
        }
        if (&se->mLink != NULL) {
            fn_80086E44(&se->mLink, 0);
        }
        fn_80028AD8(&lbl_804B222C, se, sizeof(JAISe));
    }
}

/* JAISeCategoryMgr::freeDeadSe_ */
static inline void JAISeCategoryMgr_freeDeadSe(JAISeCategoryMgr* self) {
    JSUPtrLink* next;
    JSUPtrLink* link;

    for (link = self->mSeList.mHead; link != NULL; link = next) {
        next = link->mNext;
        if (((JAISe*)link->mObject)->mSound.mState == 6) {
            fn_80087298(&self->mSeList, link);
            JAISe_delete((JAISe*)link->mObject);
        }
    }
}

struct UnkStruct_800232F8;

#pragma cplusplus on
struct UnkClass_800232F8 {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14(UnkStruct_800232F8* owner);
};
#pragma cplusplus reset

typedef struct UnkStruct_800232F8 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ struct UnkClass_800232F8* unk_0xC;
} UnkStruct_800232F8;

void fn_8002334C(UnkStruct_800232F8* self);

s32 fn_800228B4(void* self) {
    return fn_800224B8((JAISeq*)((u8*)self - 0x10));
}

#pragma cplusplus on

extern "C" {
void fn_80025784(void* self);
bool fn_800228F4(JAISeqMgr* self, const JAISeqDataRegion& region);
s32 fn_80022960(JAISeqMgr* self, const JAISeqDataRegion& region);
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

static inline bool intersectsLink(u32 addr, u32 size, const JSUPtrLink* link) {
    if (addr + size < ((JAISeq*)link->mObject)->mSeqData.mAddr) {
        return false;
    }
    if (((JAISeq*)link->mObject)->mSeqData.mAddr + ((JAISeq*)link->mObject)->mSeqData.mSize < addr) {
        return false;
    }
    return true;
}

static inline bool intersectsRange(u32 addr, u32 size, const JAISeqData& seqData) {
    if (addr + size < seqData.mAddr) {
        return false;
    }
    if (seqData.mAddr + seqData.mSize < addr) {
        return false;
    }
    return true;
}

/* Stops the category's sounds that use the region: 1 if there were any, 2 if not. */
static inline s32 releaseCategorySeqData(JAISeCategoryMgr* category, u32 addr, u32 size) {
    bool found = false;
    s32 result;

    for (JSUPtrLink* link = category->mSeList.mHead; link != 0; link = link->mNext) {
        JAISe* se = (JAISe*)link->mObject;
        if (intersectsRange(addr, size, se->mSeqData)) {
            fn_80025784(&se->mSound);
            found = true;
        }
    }
    result = 2;
    if (found) {
        result = 1;
    }
    return result;
}

static inline bool isUsingCategorySeqData(const JAISeCategoryMgr* category, u32 addr, u32 size) {
    for (JSUPtrLink* link = category->mSeList.mHead; link != 0; link = link->mNext) {
        JAISe* se = (JAISe*)link->mObject;
        if (intersectsRange(addr, size, se->mSeqData)) {
            return true;
        }
    }
    return false;
}

struct JAISoundHandle {
    /* 0x0 */ JAISound* mSound;
}; // size 0x4

struct JAISoundInfo;
extern "C" JAISoundInfo* lbl_8053A294; /* JASGlobalInstance<JAISoundInfo>::sInstance */

struct JAISoundInfo {
    static JAISoundInfo* getInstance() { return lbl_8053A294; }

    /* 0x08 */ virtual s32 getSoundType(JAISoundID id);
    /* 0x0C */ virtual s32 getCategory(JAISoundID id);
    /* 0x10 */ virtual u32 getPriority(JAISoundID id);
    /* 0x14 */ virtual void getSeInfo(JAISoundID id, JAISe* se);
    /* 0x18 */ virtual void getSeqInfo(JAISoundID id, void* seq);
    /* 0x1C */ virtual void getStreamInfo(JAISoundID id, void* stream);
};

extern "C" {
extern const char lbl_8045C660[];  /* "cannot new Se %08x." */

JAISe* fn_80021F24(JAISe* self, JAISeMgr* seMgr, void* strategyMgr, u32 priority); /* JAISe::JAISe */
void fn_80022540(JAISe* self, JAISoundID id, const void* pos, void* audience);     /* JAISe::startTrack_ */
void fn_80025490(JAISound* self, JAISoundHandle* handle);                          /* JAISound::attachHandle */
void* fn_80028A8C(JASGenericMemPool* self, u32 size);                              /* JASGenericMemPool::alloc */
void fn_80028F54(const char* format, ...);
}

/* JAISound::isStopping */
static inline bool JAISound_isStopping(const JAISound* sound) {
    return sound->mDead &&
           (!sound->mFadingOut || (sound->mFadeRemainingSteps == 0 && sound->mFadeIntensity < 0.01f));
}

static inline s32 JAISeCategoryMgr_getMaxSe(const JAISeCategoryMgr* self) {
    return self->unk_0x68 == 0 ? 0 : self->unk_0x68 + self->unk_0x64;
}

/* JAISeCategoryMgr::isAcceptable: is there room for a sound of this priority? */
static inline bool JAISeCategoryMgr_isAcceptable(const JAISeCategoryMgr* self, u32 priority) {
    s32 maxSe = JAISeCategoryMgr_getMaxSe(self);
    if (maxSe <= 0) {
        return true;
    }
    s32 count = 0;
    for (JSUPtrLink* link = self->mSeList.mHead; link != 0; link = link->mNext) {
        if (priority < (u32)((JAISe*)link->mObject)->unk_0xAC) {
            return true;
        }
        if (!JAISound_isStopping(&((JAISe*)link->mObject)->mSound)) {
            count++;
        }
    }
    if (count < maxSe) {
        return true;
    }
    return false;
}

/* JAISeMgr::getCategory: sounds without a category go to the first one */
static inline JAISeCategoryMgr* JAISeMgr_getCategory(JAISeMgr* self, s32 category) {
    s32 index = category;
    if (category < 0) {
        index = 0;
    }
    return &self->mCategories[index];
}

static inline void JSUPtrList_append(JSUPtrList* self, JSUPtrLink* link) {
    fn_80086F58(self, link);
}

static inline void JAISound_attachHandle(JAISound* self, JAISoundHandle* handle) {
    fn_80025490(self, handle);
}

/* new JAISe(self, strategyMgr, priority) */
static inline JAISe* JAISe_new(JAISeMgr* self, u32 priority) {
    JAISe* se = (JAISe*)fn_80028A8C(&lbl_804B222C, sizeof(JAISe));
    return se != 0 ? fn_80021F24(se, self, self->unk_0x10, priority) : se;
}

/* JAISeMgr::newSe_ */
static inline JAISe* JAISeMgr_newSe(JAISeMgr* self, s32 category, u32 priority) {
    if (category < 0) {
        category = 0;
    }
    JAISeCategoryMgr* categoryMgr = &self->mCategories[category];
    if (!JAISeCategoryMgr_isAcceptable(categoryMgr, priority)) {
        return 0;
    }
    JAISe* se = (JAISe*)fn_80028A8C(&lbl_804B222C, sizeof(JAISe));
    if (se != 0) {
        se = fn_80021F24(se, self, self->unk_0x10, priority);
    }
    if (se == 0) {
        return 0;
    }
    fn_80086F58(&categoryMgr->mSeList, &se->mLink);
    return se;
}

static inline void* JAISeMgr_getAudience(JAISeMgr* self, s32 category) {
    if (category >= 0 && category < 16) {
        void* audience = self->mCategories[category].unk_0x4;
        if (audience != 0) {
            return audience;
        }
    }
    return self->unk_0x8;
}

/* JAISeqMgr::isUsingSeqData */
bool fn_800228F4(JAISeqMgr* self, const JAISeqDataRegion& region) {
    u32 size = region.mSize;
    u32 addr = region.mAddr;

    for (JSUPtrLink* link = self->mSeqList.mHead; link != 0; link = link->mNext) {
        if (intersectsLink(addr, size, link)) {
            return true;
        }
    }
    return false;
}

/* JAISeqMgr::releaseSeqData */
s32 fn_80022960(JAISeqMgr* self, const JAISeqDataRegion& region) {
    JAISeqDataRegion range = region;
    bool found = false;
    s32 result;

    for (JSUPtrLink* link = self->mSeqList.mHead; link != 0; link = link->mNext) {
        JAISeq* seq = (JAISeq*)link->mObject;
        if (intersects(range, seq->mSeqData)) {
            fn_80025784(&seq->mSound);
            found = true;
        }
    }
    result = 2;
    if (found) {
        result = 1;
    }
    return result;
}

extern "C" void fn_80022B7C(JAISeqMgr* self);
extern "C" void fn_80022A10(JAISeqMgr* self) {
    JAISoundParamsMove_calc(&self->mParams);
    for (JSUPtrLink* link = self->mSeqList.mHead; link != 0; link = link->mNext) {
        fn_800223BC((JAISeq*)link->mObject);
    }
    fn_80022B7C(self);
}

#pragma cplusplus reset

void fn_80022B7C(JAISeqMgr* self) {
    u32 count;

    for (count = self->mSeqList.mLength; count != 0; count--) {
        JSUPtrLink* first = self->mSeqList.mHead;
        JSUPtrLink* lowest = first;
        u32 value = ((JAISeq*)first->mObject)->unk_0xB0;
        JSUPtrLink* link = first->mNext;
        u32 i;

        for (i = 1; i < count; i++) {
            u32 other = ((JAISeq*)link->mObject)->unk_0xB0;
            if (other < value) {
                value = other;
                lowest = link;
            }
            link = link->mNext;
        }
        fn_80087298(&self->mSeqList, lowest);
        fn_80086F58(&self->mSeqList, lowest);
    }
}

#pragma cplusplus on
extern "C" void fn_80022C24(JAISeqMgr* self, bool paused) {
    for (JSUPtrLink* link = self->mSeqList.mHead; link != 0; link = link->mNext) {
        ((JAISeq*)link->mObject)->mSound.mPaused = paused;
    }
}
#pragma cplusplus reset
JAISeMgr* fn_80022C50(JAISeMgr* self, u8 setInstance) {
    if (setInstance) {
        lbl_8053A29C = self;
    }
    self->vtbl = lbl_804917A8;
    self->vtbl = lbl_80491718;
    fn_80066FFC(self->mCategories, fn_80022DBC, fn_80022D44, sizeof(JAISeCategoryMgr), 16);
    JASSoundParams_init(&self->mParams.mParams);
    self->unk_0x8 = NULL;
    self->unk_0xC = NULL;
    self->unk_0x10 = NULL;
    JAISoundParamsMove_init(&self->mParams);
    self->unk_0x4.mFlags = 0;
    return self;
}

JAISeCategoryMgr* fn_80022D44(JAISeCategoryMgr* self, s16 flag) {
    if (self != NULL) {
        self->vtbl = lbl_8049172C;
        if (&self->mSeList != NULL) {
            fn_80086EDC(&self->mSeList, 0);
        }
        fn_80024B50(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_80086F44(JSUPtrList* self);
JAISeCategoryMgr* fn_80022DBC(JAISeCategoryMgr* self) {
    self->vtbl = lbl_804917A8;
    self->vtbl = lbl_8049172C;
    JASSoundParams_init(&self->mParams.mParams);
    fn_80086F44(&self->mSeList);
    JAISoundParamsMove_init(&self->mParams);
    self->unk_0x68 = 0;
    self->unk_0x64 = 0;
    self->unk_0x4 = 0;
    return self;
}

#pragma cplusplus on
extern "C" s32 fn_80022E94(JAISeMgr* self, const JAISeqDataRegion& region) {
    u32 size = region.mSize;
    u32 addr = region.mAddr;

    for (s32 i = 0; i < 16; i++) {
        if (isUsingCategorySeqData(&self->mCategories[i], addr, size)) {
            return true;
        }
    }
    return false;
}
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" s32 fn_80022F98(JAISeMgr* self, const JAISeqDataRegion& region) {
    u32 size = region.mSize;
    u32 addr = region.mAddr;
    u8 found = false;

    for (s32 i = 0; i < 16; i++) {
        switch (releaseCategorySeqData(&self->mCategories[i], addr, size)) {
            case 0:
                return 0;
            case 1:
                found = true;
                break;
        }
    }
    return found != 0;
}

extern "C" void fn_80023088(JAISeMgr* __restrict self, const JAISeCategoryArrangement& arrangement) {
    for (int i = 0; i < 16; i++) {
        self->mCategories[i].unk_0x68 = arrangement.mItems[i].mMaxActiveSe;
        self->mCategories[i].unk_0x64 = arrangement.mItems[i].mMaxInactiveSe;
    }
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_8002318C(JAISeMgr* self) {
    s32 i;

    for (i = 0; i < 16; i++) {
        JAISeCategoryMgr_stop(&self->mCategories[i]);
    }
}

void fn_800231F8(JAISeMgr* self, u32 fadeCount) {
    s32 i;

    for (i = 0; i < 16; i++) {
        JAISeCategoryMgr_stopFade(&self->mCategories[i], fadeCount);
    }
}

#pragma use_lmw_stmw on
void fn_80023274(JAISeMgr* self, const JAISoundID* id) {
    s32 i;

    for (i = 0; i < 16; i++) {
        JAISeCategoryMgr_stopSoundID(&self->mCategories[i], id->mId);
    }
}
#pragma use_lmw_stmw reset

void fn_800232F0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 8) = arg1;
}

#pragma cplusplus on
extern "C" void fn_800232F8(UnkStruct_800232F8* self, UnkClass_800232F8* arg1) {
    fn_8002334C(self);
    self->unk_0xC = arg1;
    self->unk_0xC->unkVirtual_0x14(self);
}

extern "C" void fn_8002334C(UnkStruct_800232F8* self) {
    if (self->unk_0xC != 0) {
        self->unk_0xC->unkVirtual_0x14(0);
        self->unk_0xC = 0;
    }
}

#pragma use_lmw_stmw on
/* JAISeMgr::calc */
extern "C" void fn_8002339C(JAISeMgr* self) {
    JAISoundParamsMove_calc(&self->mParams);
    for (s32 i = 0; i < 16; i++) {
        fn_80022A10((JAISeqMgr*)&self->mCategories[i]);
    }
    for (s32 i = 0; i < 16; i++) {
        JAISeCategoryMgr_freeDeadSe(&self->mCategories[i]);
    }
}

extern "C" void fn_800235B0(JAISeMgr* self) {
    for (s32 i = 0; i < 16; i++) {
        JASSoundParams params;
        JAISoundActivity activity = self->unk_0x4;

        JASSoundParams_init(&params);
        fn_8002DC74(&params, &self->mParams.mParams, &self->mCategories[i].mParams.mParams);
        JAISeCategoryMgr_mixOut(&self->mCategories[i], &params, activity);
    }
}

extern "C" bool fn_80023750(JAISeMgr* self, JAISoundID id, JAISoundHandle* handle, const void* pos) {
    if (handle != 0 && handle->mSound != 0) {
        fn_80025784(handle->mSound);
    }
    JAISoundInfo* soundInfo = JAISoundInfo::getInstance();
    s32 category;
    u32 priority;
    if (soundInfo != 0) {
        category = soundInfo->getCategory(id);
        priority = soundInfo->getPriority(id);
    } else {
        category = id.mParts.mCategory;
        priority = 0;
    }
    JAISe* se = JAISeMgr_newSe(self, category, priority);
    if (se == 0) {
        fn_80028F54(lbl_8045C660, id.mId);
        return false;
    }
    void* audience = JAISeMgr_getAudience(self, category);
    fn_80022540(se, id, pos, audience);
    if (soundInfo != 0) {
        soundInfo->getSeInfo(id, se);
    }
    if (handle != 0) {
        fn_80025490(&se->mSound, handle);
    }
    return true;
}

#pragma use_lmw_stmw reset

#pragma cplusplus reset

void fn_80066F84(void* array, void* dtor, u32 size, u32 count); /* __destroy_arr */

/* JAISeMgr::~JAISeMgr */
JAISeMgr* fn_800239D0(JAISeMgr* self, s16 flag) {
    if (self != NULL) {
        self->vtbl = lbl_80491718;
        fn_80066F84(self->mCategories, fn_80022D44, sizeof(JAISeCategoryMgr), 16);
        fn_80024B50(self, 0);
        if (self != NULL) {
            if (lbl_8053A29C == self) {
                lbl_8053A29C = NULL;
            }
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

