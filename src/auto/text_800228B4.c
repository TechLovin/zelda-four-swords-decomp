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

typedef struct UnkRange {
    /* 0x00 */ u32 mStart;
    /* 0x04 */ u32 mSize;
} UnkRange;

/* The objects a UnkSoundMgr keeps in its list. */
typedef struct UnkSound {
    /* 0x000 */ u8 unk_0x0[0x10];
    /* 0x010 */ u8 unk_0x10[0xA0];
    /* 0x0B0 */ u32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x264];
    /* 0x318 */ UnkRange unk_0x318;
} UnkSound;

typedef struct UnkSoundMgr {
    /* 0x00 */ u8 unk_0x0[0x58];
    /* 0x58 */ JSUPtrList mList;
} UnkSoundMgr;

s32 fn_800224B8(UnkSound* self);
void fn_80025784(void* self);
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);

static inline u8 UnkRange_isOverlapped(u32 start, u32 end, UnkRange* other) {
    if (end < other->mStart) {
        return FALSE;
    }
    if (other->mStart + other->mSize < start) {
        return FALSE;
    }
    return TRUE;
}

static inline u8 UnkRange_overlaps(UnkRange* self, u32 start, u32 end) {
    if (end < self->mStart) {
        return FALSE;
    }
    if (self->mStart + self->mSize < start) {
        return FALSE;
    }
    return TRUE;
}

s32 fn_800228B4(void* self) {
    return fn_800224B8((UnkSound*)((u8*)self - 0x10));
}

s32 fn_800228F4(UnkSoundMgr* self, UnkRange* range) {
    u32 size = range->mSize;
    u32 start = range->mStart;
    JSUPtrLink* link;

    for (link = self->mList.mHead; link != NULL; link = link->mNext) {
        if (UnkRange_overlaps(&((UnkSound*)link->mObject)->unk_0x318, start, start + size)) {
            return 1;
        }
    }
    return 0;
}

s32 fn_80022960(UnkSoundMgr* self, UnkRange* range) {
    u32 size = range->mSize;
    u32 start = range->mStart;
    JSUPtrLink* link;
    u8 found = FALSE;
    s32 result;

    for (link = self->mList.mHead; link != NULL; link = link->mNext) {
        UnkSound* sound = link->mObject;
        if (UnkRange_overlaps(&sound->unk_0x318, start, start + size)) {
            fn_80025784(sound->unk_0x10);
            found = TRUE;
        }
    }
    result = 2;
    if (found) {
        result = 1;
    }
    return result;
}

void fn_80022B7C(UnkSoundMgr* self) {
    u32 count;

    for (count = self->mList.mLength; count != 0; count--) {
        JSUPtrLink* first = self->mList.mHead;
        JSUPtrLink* lowest = first;
        u32 value = ((UnkSound*)first->mObject)->unk_0xB0;
        JSUPtrLink* link = first->mNext;
        u32 i;

        for (i = 1; i < count; i++) {
            u32 other = ((UnkSound*)link->mObject)->unk_0xB0;
            if (other < value) {
                value = other;
                lowest = link;
            }
            link = link->mNext;
        }
        fn_80087298(&self->mList, lowest);
        fn_80086F58(&self->mList, lowest);
    }
}

