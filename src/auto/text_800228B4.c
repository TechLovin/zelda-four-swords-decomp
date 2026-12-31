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

typedef struct JAISound {
    /* 0x00 */ u8 unk_0x0[0x1C];
    /* 0x1C */ u8 mStatus_0x80 : 1;
    /* 0x1C */ u8 mPaused : 1;
    /* 0x1D */ u8 unk_0x1D[0x83];
} JAISound; // size 0xA0

typedef struct JAISeq {
    /* 0x000 */ u8 unk_0x0[0x10];
    /* 0x010 */ JAISound mSound;
    /* 0x0B0 */ u32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x264];
    /* 0x318 */ JAISeqData mSeqData;
} JAISeq;

typedef struct JAISeqMgr {
    /* 0x00 */ u8 unk_0x0[0x58];
    /* 0x58 */ JSUPtrList mSeqList;
} JAISeqMgr;

s32 fn_800224B8(JAISeq* self);
void fn_80025784(void* self);
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);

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

void fn_800232F0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 8) = arg1;
}

