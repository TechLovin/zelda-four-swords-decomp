/* Functions from 0x8003B85C to 0x8003C190, found by decomp-toolkit. */
#include "common.h"

#pragma use_lmw_stmw on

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

/* JSystem's JAudio2: the sequence data blocks of JAUSeqDataMgr. */
typedef struct JAISeqDataRegion {
    /* 0x00 */ u32 mAddr;
    /* 0x04 */ u32 mSize;
} JAISeqDataRegion; // size 0x8

typedef struct JAUSeqDataBlock {
    /* 0x00 */ JSUPtrLink mLink;
    /* 0x10 */ u32 mSoundID; /* 0xFFFFFFFF: none */
    /* 0x14 */ JAISeqDataRegion mRegion;
    /* 0x1C */ s32 mLoadStatus; /* 0: failed, 1: loading, 2: loaded */
} JAUSeqDataBlock;

typedef struct JAUDynamicSeqDataBlocks {
    /* 0x00 */ JSUPtrList mFreeBlocks;
    /* 0x0C */ JSUPtrList mLoadingBlocks;
    /* 0x18 */ JSUPtrList mLoadedBlocks;
} JAUDynamicSeqDataBlocks; // size 0x24

typedef struct JAUDynamicSeqDataMgr {
    /* 0x00 */ JAUDynamicSeqDataBlocks mBlocks;
    /* 0x24 */ void* unk_0x24;
} JAUDynamicSeqDataMgr;

JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object); /* JSUPtrLink::JSUPtrLink */
void fn_80086F44(JSUPtrList* self);                      /* JSUPtrList::initiate */

#pragma cplusplus on
class JAISeqDataUser {
public:
    /* 0x08 */ virtual ~JAISeqDataUser() = 0;
    /* 0x0C */ virtual bool isUsingSeqData(const JAISeqDataRegion& region) = 0;
    /* 0x10 */ virtual s32 releaseSeqData(const JAISeqDataRegion& region) = 0;
};

struct JAISeqData {
    void set(const void* base, u32 offset) {
        mBase = base;
        mOffset = offset;
    }

    /* 0x00 */ const void* mBase;
    /* 0x04 */ u32 mOffset;
}; // size 0x8

struct JAISoundIDInfo {
    /* 0x00 */ u8 mSectionID;
    /* 0x01 */ u8 mGroupID;
    /* 0x02 */ u16 mWaveID;
}; // size 0x4

/* The 'SC' archive: groups of sequences, by offset from its start. */
struct JAUSeqCollectionGroup {
    /* 0x00 */ u32 mNumSeqs;
    /* 0x04 */ u32 mSeqOffsets[1];
};

struct JAUSeqCollectionData {
    /* 0x00 */ u8 mMagic[2];
    /* 0x02 */ u16 mNumGroups;
    /* 0x04 */ u32 mSize;
    /* 0x08 */ u32 mGroupOffsets[1];
};

struct JAUSeqCollection {
    bool isValid() const { return mData != 0; }

    bool getSeqData(int group, int index, JAISeqData* seqData) const {
        if (group >= mNumGroups) {
            return false;
        }
        const JAUSeqCollectionGroup* seqGroup =
            (const JAUSeqCollectionGroup*)((const u8*)mData + mGroupOffsets[group]);
        if (index >= seqGroup->mNumSeqs) {
            return false;
        }
        seqData->set(mData, seqGroup->mSeqOffsets[index]);
        return true;
    }

    bool getSeqDataRegion(JAISeqDataRegion* region) const {
        if (isValid()) {
            region->mAddr = (u32)mData;
            region->mSize = mSize;
            return true;
        }
        return false;
    }

    /* 0x00 */ u16 mNumGroups;
    /* 0x04 */ const u32* mGroupOffsets;
    /* 0x08 */ const JAUSeqCollectionData* mData;
    /* 0x0C */ u32 mSize;
}; // size 0x10

struct JAUSeqDataMgr_SeqCollection {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ JAUSeqCollection mCollection;
    /* 0x14 */ JAISeqDataUser* mUser;
}; // size 0x18

extern "C" {
extern void* lbl_80491790[]; /* JAISeqDataMgr's vtable */
extern void* lbl_804954A0[]; /* JAUSeqDataMgr_SeqCollection's vtable */

/* JAISeqDataMgr::JAISeqDataMgr */
static inline void initSeqDataMgr(void** self) {
    *self = lbl_80491790;
}

void fn_8003BEC8(JAUDynamicSeqDataBlocks* self);
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link); /* JSUPtrList::append */
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link); /* JSUPtrList::remove */
}
#pragma cplusplus reset

/* The sound manager, which owns the sound effect, sequence and stream managers. */
typedef struct JAISeMgr {
    /* 0x000 */ u8 unk_0x0[0x724];
} JAISeMgr; // size 0x724

typedef struct JAISeqMgr {
    /* 0x00 */ u8 unk_0x0[0x74];
} JAISeqMgr; // size 0x74

typedef struct JAIStreamMgr {
    /* 0x00 */ u8 unk_0x0[0x64];
} JAIStreamMgr;

typedef struct JAISoundMgr {
    /* 0x000 */ void* vtbl;
    /* 0x004 */ JAISeMgr mSeMgr;
    /* 0x728 */ JAISeqMgr mSeqMgr;
    /* 0x79C */ JAIStreamMgr mStreamMgr;
} JAISoundMgr;

extern void* lbl_804954B8[]; /* JAISoundMgr's vtable */

#pragma cplusplus on
struct JAISoundID {
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    void operator=(const JAISoundID& other) { mId = other.mId; }

    operator u32() const { return mId; }
    bool isAnonymous() const { return mId == 0xFFFFFFFF; }

    /* 0x00 */ u32 mId;
}; // size 0x4

struct JAISoundHandle;

struct JAISoundInfo;
extern "C" JAISoundInfo* lbl_8053A294; /* JASGlobalInstance<JAISoundInfo>::sInstance */

struct JAISoundInfo {
    static JAISoundInfo* getInstance() { return lbl_8053A294; }

    /* 0x08 */ virtual s32 getSoundType(JAISoundID id);
};

extern "C" {
bool fn_8003BC98(JAUDynamicSeqDataMgr* self, JAISoundID id, bool releaseIdle, JAISeqDataUser* user);
s32 fn_80023750(JAISeMgr* self, JAISoundID id, JAISoundHandle* handle, const void* pos);     /* JAISeMgr::startSound */
s32 fn_80024DEC(JAISeqMgr* self, JAISoundID id, JAISoundHandle* handle, const void* pos);    /* JAISeqMgr::startSound */
s32 fn_800270F4(JAIStreamMgr* self, JAISoundID id, JAISoundHandle* handle, const void* pos); /* JAIStreamMgr::startSound */
}

class JAUSoundInfo {
public:
    /* 0x08 */ virtual s32 getAudibleSw(JAISoundID id) = 0;
    /* 0x0C */ virtual u16 getBgmSeqResourceID(JAISoundID id) = 0;
};

extern "C" {
typedef void (*LoadResCallback)(u32 size, void* arg);

extern JAUSoundInfo* lbl_8053A28C; /* JASGlobalInstance<JAUSoundInfo>::sInstance */

u32 fn_80029050(const void* archive, u16 id); /* JASResArcLoader::getResSize */
/* JASResArcLoader::loadResourceAsync */
s32 fn_80029120(void* archive, u16 id, void* buffer, u32 bufferSize, LoadResCallback callback, void* callbackArg);
}

/* A block that holds no sequence and has room for one of the given size. */
static inline JSUPtrLink* getFreeBlock(JSUPtrList* blocks, u32 size) {
    for (JSUPtrLink* link = blocks->mHead; link != 0; link = link->mNext) {
        if (((JAUSeqDataBlock*)link->mObject)->mSoundID == 0xFFFFFFFF &&
            ((JAUSeqDataBlock*)link->mObject)->mRegion.mSize >= size) {
            return link;
        }
    }
    return 0;
}

/* Whether loading the sequence failed; its block is free to use again. */
static inline bool hasFailedBlock(JSUPtrList* blocks, JAISoundID id) {
    for (JSUPtrLink* link = blocks->mHead; link != 0; link = link->mNext) {
        JAUSeqDataBlock* block = (JAUSeqDataBlock*)link->mObject;
        if (block->mSoundID == id.mId) {
            block->mSoundID = 0xFFFFFFFF;
            return true;
        }
    }
    return false;
}

static inline u32 getBlockSeqData(JSUPtrList* blocks, u32 id) {
    if (id == 0xFFFFFFFF) {
        return 0;
    }
    for (JSUPtrLink* link = blocks->mHead; link != 0; link = link->mNext) {
        if (((JAUSeqDataBlock*)link->mObject)->mSoundID == id) {
            return ((JAUSeqDataBlock*)link->mObject)->mRegion.mAddr;
        }
    }
    return 0;
}
#pragma cplusplus reset

JAISeMgr* fn_80022C50(JAISeMgr* self, u8 setInstance);
void fn_8002339C(JAISeMgr* self);
JAISeqMgr* fn_80024CF8(JAISeqMgr* self, u8 setInstance);
void fn_80024F2C(JAISeqMgr* self);
void* fn_8002640C(void* self, u8 setInstance);
JAIStreamMgr* fn_80027020(JAIStreamMgr* self, u8 setInstance);
void fn_80027220(JAIStreamMgr* self);
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link); /* JSUPtrList::append */
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link); /* JSUPtrList::remove */

#pragma cplusplus on
extern "C" void fn_8003B85C(JAUSeqCollection* self, const void* data) {
    self->mData = (const JAUSeqCollectionData*)data;
    if (self->mData->mMagic[0] != 'S' || self->mData->mMagic[1] != 'C') {
        self->mData = 0;
        return;
    }
    self->mNumGroups = self->mData->mNumGroups;
    self->mSize = self->mData->mSize;
    self->mGroupOffsets = self->mData->mGroupOffsets;
}

#pragma cplusplus on
extern "C" void fn_8003B8AC(JAUSeqDataMgr_SeqCollection* self) {
    JAUSeqCollection* collection = &self->mCollection;

    initSeqDataMgr(&self->vtbl);
    collection->mData = 0;
    self->vtbl = lbl_804954A0;
    self->mUser = 0;
}
#pragma cplusplus reset

#pragma cplusplus reset

s32 fn_8003B8D4(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x14) = arg1;
    return 1;
}

#pragma cplusplus on
extern "C" s32 fn_8003B8E0(JAUSeqDataMgr_SeqCollection* self) {
    if (self->mUser != 0) {
        JAISeqDataRegion region;
        self->mCollection.getSeqDataRegion(&region);
        return self->mUser->releaseSeqData(region);
    }
    return 2;
}

#pragma cplusplus on
extern "C" s32 fn_8003B940(JAUSeqDataMgr_SeqCollection* self, const JAISoundIDInfo* soundID, JAISeqData* seqData) {
    if (!self->mCollection.isValid()) {
        return 0;
    }
    bool found = self->mCollection.getSeqData(soundID->mGroupID, soundID->mWaveID, seqData);
    s32 result = 0;
    if (found) {
        result = 2;
    }
    return result;
}
#pragma cplusplus reset

#pragma cplusplus reset

extern void* lbl_804954A0[];
void* fn_80024B98(void* self, s16 flag);
void dtor_80084580(void* ptr);
void* fn_8003B9C0(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_804954A0;
        fn_80024B98(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JAUSeqDataBlock* fn_8003BA20(JAUSeqDataBlock* self) {
    fn_80086E2C(&self->mLink, self);
    return self;
}

JAUDynamicSeqDataMgr* fn_8003BA54(JAUDynamicSeqDataMgr* self) {
    fn_80086F44(&self->mBlocks.mFreeBlocks);
    fn_80086F44(&self->mBlocks.mLoadingBlocks);
    fn_80086F44(&self->mBlocks.mLoadedBlocks);
    self->unk_0x24 = NULL;
    return self;
}

void fn_8003BA9C(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x24) = arg1;
}

#pragma cplusplus on
extern "C" s32 fn_8003BAA4(JAUDynamicSeqDataMgr* self, JAISoundID id, JAISeqDataUser* user, JAISeqData* seqData, bool releaseIdle) {
    fn_8003BEC8(&self->mBlocks);
    if (hasFailedBlock(&self->mBlocks.mFreeBlocks, id)) {
        return 0;
    }
    if (getBlockSeqData(&self->mBlocks.mLoadingBlocks, id) != 0) {
        return 1;
    }
    u32 addr = getBlockSeqData(&self->mBlocks.mLoadedBlocks, id);
    if (addr != 0) {
        seqData->set((const void*)addr, 0);
        return 2;
    }
    return fn_8003BC98(self, id, releaseIdle, user) ? 1 : 0;
}
#pragma cplusplus reset

BOOL fn_8003BC0C(JAUDynamicSeqDataBlocks* self, JAUSeqDataBlock* block) {
    fn_8003BEC8(self);
    if (block->mSoundID == 0xFFFFFFFF) {
        fn_80086F58(&self->mFreeBlocks, &block->mLink);
    } else {
        fn_80086F58(&self->mLoadedBlocks, &block->mLink);
    }
    return TRUE;
}

void fn_8003BC74(u32 size, JAUSeqDataBlock** arg) {
    JAUSeqDataBlock* block = *arg;

    if (size != 0) {
        block->mLoadStatus = 2;
    } else {
        block->mLoadStatus = 0;
    }
}

#pragma cplusplus on
extern "C" JAUSeqDataBlock* fn_8003BDF4(JAUDynamicSeqDataBlocks* self, JAISeqDataUser* user, u32 size);
extern "C" bool fn_8003BC98(JAUDynamicSeqDataMgr* self, JAISoundID id, bool releaseIdle, JAISeqDataUser* user) {
    if (self->unk_0x24 == 0) {
        return false;
    }
    JAUSoundInfo* soundInfo = lbl_8053A28C;
    if (soundInfo == 0) {
        return false;
    }
    u16 resourceId = soundInfo->getBgmSeqResourceID(id);
    u32 size = fn_80029050(self->unk_0x24, resourceId);
    JSUPtrLink* link = getFreeBlock(&self->mBlocks.mFreeBlocks, size);
    if (link == 0) {
        if (releaseIdle) {
            link = (JSUPtrLink*)fn_8003BDF4(&self->mBlocks, user, size);
            if (link == 0) {
                return false;
            }
        } else {
            return false;
        }
    }
    fn_80087298(&self->mBlocks.mFreeBlocks, link);
    JAUSeqDataBlock* block = (JAUSeqDataBlock*)link->mObject;
    block->mSoundID = id.mId;
    ((JAUSeqDataBlock*)link->mObject)->mLoadStatus = 1;
    fn_80086F58(&self->mBlocks.mLoadingBlocks, link);
    block = (JAUSeqDataBlock*)link->mObject;
    fn_80029120(self->unk_0x24, resourceId, (void*)block->mRegion.mAddr, block->mRegion.mSize,
                (LoadResCallback)fn_8003BC74, link);
    return true;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" JAUSeqDataBlock* fn_8003BDF4(JAUDynamicSeqDataBlocks* self, JAISeqDataUser* user, u32 size) {
    JSUPtrLink* next;
    JAUSeqDataBlock* block;
    u32 bestSize;
    JSUPtrLink* best;
    JSUPtrLink* link;

    fn_8003BEC8(self);
    link = self->mLoadedBlocks.mHead;
    bestSize = 0xFFFFFFFF;
    best = 0;
    for (; link != 0; link = next) {
        next = link->mNext;
        block = (JAUSeqDataBlock*)link->mObject;
        if (user == 0 || !user->isUsingSeqData(block->mRegion)) {
            u32 blockSize = block->mRegion.mSize;
            if (blockSize >= size && blockSize < bestSize) {
                best = link;
                bestSize = blockSize;
            }
        }
    }
    if (best != 0) {
        fn_80087298(&self->mLoadedBlocks, best);
        ((JAUSeqDataBlock*)best->mObject)->mSoundID = -1;
        fn_80086F58(&self->mFreeBlocks, best);
        return (JAUSeqDataBlock*)best->mObject;
    }
    return 0;
}
#pragma cplusplus reset

void fn_8003BEC8(JAUDynamicSeqDataBlocks* self) {
    JSUPtrLink* next;
    JSUPtrLink* link;

    for (link = self->mLoadingBlocks.mHead; link != NULL; link = next) {
        s32 status = ((JAUSeqDataBlock*)link->mObject)->mLoadStatus;
        next = link->mNext;
        if (status == 0) {
            fn_80087298(&self->mLoadingBlocks, link);
            fn_80086F58(&self->mFreeBlocks, link);
        } else if (status == 2) {
            fn_80087298(&self->mLoadingBlocks, link);
            fn_80086F58(&self->mLoadedBlocks, link);
        }
    }
}

JAISoundMgr* fn_8003BF64(JAISoundMgr* self) {
    fn_8002640C(self, 1);
    self->vtbl = lbl_804954B8;
    fn_80022C50(&self->mSeMgr, 1);
    fn_80024CF8(&self->mSeqMgr, 1);
    fn_80027020(&self->mStreamMgr, 1);
    return self;
}

#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" s32 fn_8003BFC8(JAISoundMgr* self, JAISoundID id, JAISoundHandle* handle, const void* pos) {
    JAISoundInfo* soundInfo = JAISoundInfo::getInstance();
    s32 type;

    if (soundInfo != 0) {
        type = soundInfo->getSoundType(id);
    } else {
        type = ((const JAISoundIDInfo*)&id)->mSectionID;
    }
    switch (type) {
    case 0:
        return fn_80023750(&self->mSeMgr, id, handle, pos);
    case 1:
        return fn_80024DEC(&self->mSeqMgr, id, handle, pos);
    case 2:
        return fn_800270F4(&self->mStreamMgr, id, handle, pos);
    }
    return 0;
}
#pragma use_lmw_stmw on
#pragma cplusplus reset

void fn_8003C0D0(JAISoundMgr* self) {
    fn_8002339C(&self->mSeMgr);
    fn_80024F2C(&self->mSeqMgr);
    fn_80027220(&self->mStreamMgr);
}

void fn_800235B0(JAISeMgr* self);
void fn_80025158(JAISeqMgr* self);
void fn_80027458(JAIStreamMgr* self);
void fn_8003C110(JAISoundMgr* self) {
    fn_800235B0(&self->mSeMgr);
    fn_80025158(&self->mSeqMgr);
    fn_80027458(&self->mStreamMgr);
}

void fn_8002318C(JAISeMgr* self);
void fn_80025118(JAISeqMgr* self);
void fn_80027418(JAIStreamMgr* self);
void fn_8003C150(JAISoundMgr* self) {
    fn_8002318C(&self->mSeMgr);
    fn_80025118(&self->mSeqMgr);
    fn_80027418(&self->mStreamMgr);
}

