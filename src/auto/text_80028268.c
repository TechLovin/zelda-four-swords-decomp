/* Functions from 0x80028268 to 0x80028CA4, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio code, written in C: the class layouts below are its members. */
typedef struct JKRHeap JKRHeap;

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

typedef struct JSUTree {
    /* 0x00 */ JSUPtrList mList;
    /* 0x0C */ JSUPtrLink mLink;
} JSUTree; // size 0x1C

typedef struct JASHeap {
    /* 0x00 */ JSUTree mTree;
    /* 0x1C */ u8 mMutex[0x18];
    /* 0x34 */ void* mDisposer;
    /* 0x38 */ u8* mBase;
    /* 0x3C */ u32 mSize;
    /* 0x40 */ u32 unk_0x40;
} JASHeap;

typedef struct JASAudioThread {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 unk_0x4[0x28];
    /* 0x2C */ void* mThreadRecord;
    /* 0x30 */ u8 unk_0x30[0x44];
    /* 0x74 */ JKRHeap* mCurrentHeap;
    /* 0x78 */ u8 unk_0x78[0x10];
} JASAudioThread; // size 0x88

extern JASAudioThread* lbl_8053A2B8; /* sAudioThread */
extern JKRHeap* lbl_8053A2C0;        /* JASDram */
extern JKRHeap* lbl_8053A8A8;        /* sSystemHeap */
extern JKRHeap* lbl_8053A8AC;        /* sCurrentHeap */

JASAudioThread* fn_8002917C(JASAudioThread* self, s32 priority, s32 msgCount, u32 stackSize);
void fn_80043530(void* mutex);
s32 fn_80045D44(void* thread);
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);
void dtor_80084580(void* ptr);
void fn_80086E2C(JSUPtrLink* self, void* object);
void* fn_80086EDC(void* self, s16 flag);
void fn_80086F44(JSUPtrList* self);

static inline JSUPtrList* JSUList_ct(JSUPtrList* self) {
    fn_80086F44(self);
    return self;
}

static inline JSUTree* JSUTree_ct(JSUTree* self, void* owner) {
    JSUTree* tree = (JSUTree*)JSUList_ct(&self->mList);

    fn_80086E2C(&tree->mLink, owner);
    return tree;
}

static inline void JKRThread_setCurrentHeap(JASAudioThread* self, JKRHeap* heap) {
    self->mCurrentHeap = heap ? heap : lbl_8053A8AC;
}

void* fn_80028268(void* self, s16 flag) {
    if (self != NULL) {
        if (self != NULL) {
            fn_80086EDC(self, 0);
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JASAudioThread* fn_800282C0(void) {
    return lbl_8053A2B8;
}

s32 fn_800282C8(s32 priority, s32 msgCount, u32 stackSize) {
    JASAudioThread* thread;

    if (lbl_8053A2B8 != NULL) {
        return FALSE;
    }
    thread = fn_8008440C(sizeof(JASAudioThread), lbl_8053A2C0, 0);
    if (thread != NULL) {
        thread = fn_8002917C(thread, priority, msgCount, stackSize);
    }
    lbl_8053A2B8 = thread;
    JKRThread_setCurrentHeap(lbl_8053A2B8, lbl_8053A8A8);
    fn_80045D44(lbl_8053A2B8->mThreadRecord);
    return TRUE;
}

/* The original is C++: the inlined base constructors copy `this`, which C helpers don't reproduce. */
#pragma cplusplus on
extern "C" {
void fn_80043530(void* mutex);
void fn_80086E2C(JSUPtrLink* self, void* object);
void fn_80086F44(JSUPtrList* self);
}

inline void* operator new(unsigned long, void* ptr) { return ptr; }

class JSUListBase {
public:
    JSUListBase() { fn_80086F44(&mList); }

    /* 0x00 */ JSUPtrList mList;
};

class JSULinkBase {
public:
    JSULinkBase(void* object) { fn_80086E2C(&mLink, object); }

    /* 0x00 */ JSUPtrLink mLink;
};

class JSUTreeBase : public JSUListBase, public JSULinkBase {
public:
    JSUTreeBase(void* object) : JSUListBase(), JSULinkBase(object) {}
};

extern "C" JASHeap* fn_80028374(JASHeap* self, void* disposer) {
    new (&self->mTree) JSUTreeBase(self);
    self->mDisposer = disposer;
    self->mBase = 0;
    self->mSize = 0;
    self->unk_0x40 = 0;
    fn_80043530(self->mMutex);
    return self;
}
#pragma cplusplus reset

