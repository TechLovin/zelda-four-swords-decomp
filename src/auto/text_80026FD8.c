/* Functions from 0x80026FD8 to 0x80027548, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio2: JAIStreamMgr (names inferred from JAudio2). */
#pragma cplusplus on

struct JSUPtrList;

struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ JSUPtrList* mList;
    /* 0x08 */ JSUPtrLink* mPrev;
    /* 0x0C */ JSUPtrLink* mNext;
}; // size 0x10

struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
}; // size 0xC

struct JASGenericMemPool;

struct JAISoundID {
    /* 0x0 */ u32 mId;
}; // size 0x4

struct JAISoundActivity {
    /* 0x0 */ u8 mFlags;
}; // size 0x1

struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;

    void init() {
        mVolume = 1.0f;
        mPitch = 1.0f;
        mFxMix = 0.0f;
        mPan = 0.5f;
        mDolby = 0.0f;
    }
}; // size 0x14

struct JAISoundParamTransition {
    /* 0x0 */ f32 mStep;
    /* 0x4 */ f32 mTarget;
    /* 0x8 */ u32 mCount;

    void init() {
        mStep = 0.0f;
        mCount = 0;
        mTarget = 0.0f;
    }

    f32 apply(f32 value) {
        if (mCount > 1) {
            mCount--;
            value += mStep;
        } else if (mCount == 1) {
            mCount = 0;
            value = mTarget;
        }
        return value;
    }
}; // size 0xC

struct JAISoundParamsMove {
    /* 0x00 */ JASSoundParams mParams;
    /* 0x14 */ JAISoundParamTransition mVolume;
    /* 0x20 */ JAISoundParamTransition mPitch;
    /* 0x2C */ JAISoundParamTransition mFxMix;
    /* 0x38 */ JAISoundParamTransition mPan;
    /* 0x44 */ JAISoundParamTransition mDolby;

    void init() {
        mParams.init();
        mVolume.init();
        mPitch.init();
        mFxMix.init();
        mPan.init();
        mDolby.init();
    }

    void calc() {
        mParams.mVolume = mVolume.apply(mParams.mVolume);
        mParams.mPitch = mPitch.apply(mParams.mPitch);
        mParams.mFxMix = mFxMix.apply(mParams.mFxMix);
        mParams.mDolby = mDolby.apply(mParams.mDolby);
        mParams.mPan = mPan.apply(mParams.mPan);
    }
}; // size 0x50

struct JAISound {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 unk_0x4[0x1A];
    /* 0x1E */ u8 mState;
    /* 0x1F */ u8 unk_0x1F[0x79];
}; // size 0x98

struct JAIStream : public JAISound, public JSUPtrLink {
    /* 0x0A8 */ u8 unk_0xA8[0x1F4];
    /* 0x29C */ void* mAram;
    /* 0x2A0 */ u8 unk_0x2A0[0x28];
}; // size 0x2C8

struct JAISoundHandle {
    /* 0x0 */ JAISound* mSound;
}; // size 0x4

struct JAIStreamDataMgr {
    /* 0x08 */ virtual s32 getStreamFileEntry(JAISoundID id);
};

struct JAIStreamAramMgr {
    /* 0x08 */ virtual void* newStreamAram(u32* size);
    /* 0x0C */ virtual void deleteStreamAram(void* aram);
};

struct JAISoundInfo;
extern "C" JAISoundInfo* lbl_8053A294; /* JASGlobalInstance<JAISoundInfo>::sInstance */

struct JAISoundInfo {
    static JAISoundInfo* getInstance() { return lbl_8053A294; }

    /* 0x08 */ virtual s32 getSoundType(JAISoundID id);
    /* 0x0C */ virtual s32 getCategory(JAISoundID id);
    /* 0x10 */ virtual u32 getPriority(JAISoundID id);
    /* 0x14 */ virtual void getSeInfo(JAISoundID id, void* se);
    /* 0x18 */ virtual void getSeqInfo(JAISoundID id, void* seq);
    /* 0x1C */ virtual void getStreamInfo(JAISoundID id, JAIStream* stream);
};

struct JAIStreamMgr {
    /* 0x00 */ JAISoundActivity mActivity;
    /* 0x04 */ JAISoundParamsMove mParams;
    /* 0x54 */ void* mAudience;
    /* 0x58 */ JSUPtrList mStreamList;
    /* 0x64 */ JAIStreamDataMgr* mStreamDataMgr;
    /* 0x68 */ JAIStreamAramMgr* mStreamAramMgr;
    /* 0x6C */ void* mStrategyMgr;
}; // size 0x70

extern "C" {
extern u8 lbl_80491840[];              /* JAIStream's vtable */
extern JASGenericMemPool lbl_804B21FC; /* JAIStream's pool */
extern JAIStreamMgr* lbl_8053A290;     /* JASGlobalInstance<JAIStreamMgr>::sInstance */

void fn_80025490(JAISound* self, JAISoundHandle* handle);                                /* JAISound::attachHandle */
void fn_80025784(JAISound* self);                                                        /* JAISound::stop */
JAIStream* fn_80026590(JAIStream* self, JAIStreamMgr* mgr, void* strategyMgr);           /* JAIStream::JAIStream */
void fn_8002662C(JAIStream* self, JAISoundID id, s32 entry, const void* pos, void* audience, s32 category);
void fn_80026874(JAIStream* self, const JAISoundParamsMove& params, JAISoundActivity activity);
void fn_80026CC8(JAIStream* self);
void* fn_80028A8C(JASGenericMemPool* self, u32 size);           /* JASGenericMemPool::alloc */
void fn_80028AD8(JASGenericMemPool* self, void* ptr, u32 size); /* JASGenericMemPool::free */
JSUPtrLink* fn_80086E44(JSUPtrLink* self, s16 flag);            /* JSUPtrLink::~JSUPtrLink */
void fn_80086F44(JSUPtrList* self);                             /* JSUPtrList::initiate */
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);             /* JSUPtrList::append */
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);             /* JSUPtrList::remove */
JAIStream* fn_800274B4(JAIStreamMgr* self);
}

static inline void JAIStream_delete(JAIStream* stream) {
    if (stream != NULL) {
        stream->vtbl = lbl_80491840;
        if ((JSUPtrLink*)&stream->mObject != NULL) {
            fn_80086E44((JSUPtrLink*)&stream->mObject, 0);
        }
        fn_80028AD8(&lbl_804B21FC, stream, sizeof(JAIStream));
    }
}

/* JAIStreamMgr::freeDeadStream_ */
static inline void JAIStreamMgr_freeDeadStream(JAIStreamMgr* self) {
    JSUPtrLink* link = self->mStreamList.mHead;
    while (link != NULL) {
        JAIStream* stream = (JAIStream*)link->mObject;
        JSUPtrLink* next = link->mNext;
        if (stream->mState == 6) {
            fn_80087298(&self->mStreamList, link);
            if (stream->mAram != NULL) {
                self->mStreamAramMgr->deleteStreamAram(stream->mAram);
            }
            JAIStream_delete(stream);
        }
        link = next;
    }
}

#pragma cplusplus reset

extern u8 lbl_80491870[];
void dtor_80084580(void* ptr);

void* fn_80026FD8(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80491870;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" JAIStreamMgr* fn_80027020(JAIStreamMgr* self, u8 setInstance) {
    if (setInstance) {
        lbl_8053A290 = self;
    }
    self->mParams.mParams.init();
    fn_80086F44(&self->mStreamList);
    self->mStreamDataMgr = 0;
    self->mStreamAramMgr = 0;
    self->mStrategyMgr = 0;
    self->mAudience = 0;
    self->mParams.init();
    self->mActivity.mFlags = 0;
    return self;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" s32 fn_800270F4(JAIStreamMgr* self, JAISoundID id, JAISoundHandle* handle, const void* pos) {
    if (handle != 0 && handle->mSound != 0) {
        fn_80025784(handle->mSound);
    }
    s32 entry = self->mStreamDataMgr->getStreamFileEntry(id);
    if (entry < 0) {
        return 0;
    }
    JAIStream* stream = fn_800274B4(self);
    JAISoundInfo* soundInfo = JAISoundInfo::getInstance();
    s32 category = -1;
    if (soundInfo != 0) {
        category = soundInfo->getCategory(id);
    }
    if (stream == 0) {
        return 0;
    }
    fn_8002662C(stream, id, entry, pos, self->mAudience, category);
    if (soundInfo != 0) {
        soundInfo->getStreamInfo(id, stream);
    }
    if (handle != 0) {
        fn_80025490(stream, handle);
    }
    return 0;
}

#pragma cplusplus on
extern "C" void fn_80027220(JAIStreamMgr* self) {
    self->mParams.calc();
    JSUPtrLink* link;
    for (link = self->mStreamList.mHead; link != NULL; link = link->mNext) {
        fn_80026CC8((JAIStream*)link->mObject);
    }
    JSUPtrLink* next;
    for (link = self->mStreamList.mHead; link != NULL; link = next) {
        JAIStream* stream = (JAIStream*)link->mObject;
        next = link->mNext;
        if (stream->mState == 6) {
            fn_80087298(&self->mStreamList, link);
            if (stream->mAram != NULL) {
                self->mStreamAramMgr->deleteStreamAram(stream->mAram);
            }
            JAIStream_delete(stream);
        }
    }
}
#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset
#pragma cplusplus on

#pragma cplusplus on
#pragma cplusplus on
extern "C" void fn_80027418(JAIStreamMgr* self) {
    for (JSUPtrLink* link = self->mStreamList.mHead; link != NULL; link = link->mNext) {
        fn_80025784((JAIStream*)link->mObject);
    }
}

#pragma cplusplus on
#pragma cplusplus on
#pragma cplusplus on
extern "C" void fn_80027458(JAIStreamMgr* self) {
    for (JSUPtrLink* link = self->mStreamList.mHead; link != NULL; link = link->mNext) {
        fn_80026874((JAIStream*)link->mObject, self->mParams, self->mActivity);
    }
}

#pragma cplusplus on
#pragma cplusplus on
extern "C" JAIStream* fn_800274B4(JAIStreamMgr* self) {
    if (self->mStreamAramMgr == 0) {
        return 0;
    }
    JAIStream* stream = (JAIStream*)fn_80028A8C(&lbl_804B21FC, sizeof(JAIStream));
    if (stream != 0) {
        stream = fn_80026590(stream, self, self->mStrategyMgr);
    }
    if (stream == 0) {
        return 0;
    }
    fn_80086F58(&self->mStreamList, stream);
    return stream;
}
#pragma cplusplus reset

#pragma cplusplus reset
#pragma cplusplus on

#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus on

