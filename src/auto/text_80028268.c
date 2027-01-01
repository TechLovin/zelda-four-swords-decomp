/* Functions from 0x80028268 to 0x80028CA4, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio code, written in C: the class layouts below are its members. */
typedef struct JKRHeap JKRHeap;

#pragma cplusplus on
struct JSUPtrLink;
struct JSUPtrList;

extern "C" void fn_80086E2C(JSUPtrLink* self, void* object); /* JSUPtrLink::JSUPtrLink */
extern "C" void fn_80086F44(JSUPtrList* self);               /* JSUPtrList::initiate */
extern "C" void fn_80043530(void* mutex);                    /* OSInitMutex */

struct JSUPtrLink {
    JSUPtrLink(void* object) { fn_80086E2C(this, object); }

    /* 0x00 */ void* mObject;
    /* 0x04 */ JSUPtrList* mList;
    /* 0x08 */ JSUPtrLink* mPrev;
    /* 0x0C */ JSUPtrLink* mNext;
}; // size 0x10

struct JSUPtrList {
    JSUPtrList() { fn_80086F44(this); }

    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
}; // size 0xC

extern "C" u8 fn_800870C8(JSUPtrList* self, JSUPtrLink* next, JSUPtrLink* link); /* JSUPtrList::insert */
extern "C" u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);                    /* JSUPtrList::remove */

/* JSUTree<T>: a list of children and a link in the parent's list. */
struct JSUTree : public JSUPtrList, public JSUPtrLink {
    JSUTree(void* owner) : JSUPtrList(), JSUPtrLink(owner) {}
    JSUTree* getFirstChild() { return static_cast<JSUTree*>(mHead); }
    JSUTree* getLastChild() { return static_cast<JSUTree*>(mTail); }
    JSUTree* getPrevChild() { return static_cast<JSUTree*>(mPrev); }
    JSUTree* getNextChild() { return static_cast<JSUTree*>(mNext); }
    JSUTree* getParent() { return static_cast<JSUTree*>(mList); }
    void* getObject() { return mObject; }
    u8 insertChild(JSUTree* next, JSUTree* child) { return fn_800870C8(this, next, child); }
    u8 removeChild(JSUTree* child) { return fn_80087298(this, child); }
}; // size 0x1C

/* JSUTreeIterator<T> */
class JSUTreeIterator {
public:
    JSUTreeIterator() : mTree(0) {}
    JSUTreeIterator(JSUTree* tree) : mTree(tree) {}
    JSUTreeIterator& operator=(JSUTree* tree) {
        mTree = tree;
        return *this;
    }
    bool operator!=(const JSUTree* tree) const { return mTree != tree; }
    JSUTreeIterator& operator++() {
        mTree = mTree->getNextChild();
        return *this;
    }
    void* getObject() const { return mTree->getObject(); }

private:
    /* 0x00 */ JSUTree* mTree;
}; // size 0x4

/* Told when its heap is freed. */
struct JASDisposer {
    virtual ~JASDisposer();
    virtual void onDispose();
}; // size 0x4

struct JASHeap {
    JASHeap(void* disposer) : mTree(this) {
        mDisposer = disposer;
        mBase = 0;
        mSize = 0;
        unk_0x40 = 0;
        fn_80043530(mMutex);
    }

    /* 0x00 */ JSUTree mTree;
    /* 0x1C */ u8 mMutex[0x18];
    /* 0x34 */ void* mDisposer;
    /* 0x38 */ u8* mBase;
    /* 0x3C */ u32 mSize;
    /* 0x40 */ JASHeap* unk_0x40;
}; // size 0x44
#pragma cplusplus reset

typedef struct JASDisposer JASDisposer;
typedef struct JSUPtrLink JSUPtrLink;
typedef struct JSUPtrList JSUPtrList;
typedef struct JSUTree JSUTree;
typedef struct JASHeap JASHeap;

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
void* fn_80084514(u32 size, JKRHeap* heap, s32 alignment);
void dtor_80084580(void* ptr);
void fn_800845A4(void* ptr);
void fn_80086E2C(JSUPtrLink* self, void* object);
void* fn_80086EDC(void* self, s16 flag);
void fn_80086F44(JSUPtrList* self);

#pragma cplusplus on
static inline JSUTree* JSUTree_ct(void* ptr, void* owner) {
    JSUTree* self = (JSUTree*)ptr;

    fn_80086F44(self);
    fn_80086E2C(&static_cast<JSUPtrLink&>(*self), owner);
    return self;
}
#pragma cplusplus reset

static inline void JKRThread_setCurrentHeap(JASAudioThread* self, JKRHeap* heap) {
    self->mCurrentHeap = heap ? heap : lbl_8053A8AC;
}

typedef struct JASMemChunk {
    /* 0x00 */ struct JASMemChunk* mNext;
} JASMemChunk;

typedef struct JASGenericMemPool {
    /* 0x00 */ JASMemChunk* mFreeList;
    /* 0x04 */ s32 mFreeCount;
    /* 0x08 */ s32 mTotalCount;
    /* 0x0C */ u32 mUsedMax;
} JASGenericMemPool; // size 0x10

extern u8* lbl_8053A2C4;     /* JASKernel's ARAM base */
extern JASHeap lbl_804B24BC; /* JASKernel's ARAM heap */

void fn_80043568(void* mutex); /* OSLockMutex */
void fn_80043644(void* mutex); /* OSUnlockMutex */

#pragma cplusplus on
/* JSystem's scoped lock. */
class JASCriticalSection {
public:
    JASCriticalSection(void* mutex) {
        mMutex = mutex;
        fn_80043568(mMutex);
    }
    ~JASCriticalSection() { fn_80043644(mMutex); }

private:
    /* 0x00 */ void* mMutex;
};

inline void* operator new[](u32 size, JKRHeap* heap, s32 alignment) {
    return fn_80084514(size, heap, alignment);
}

static inline u8* JASHeap_getEnd(JASHeap* self) {
    return self->mBase + self->mSize;
}

/* JASHeap::initRootHeap */
static inline void initRootHeap(JASHeap* self, u8* base, u32 size) {
    JASCriticalSection lock(self->mMutex);
    u8* alignedBase = (u8*)(((u32)base + 0x1F) & ~0x1F);

    self->mBase = alignedBase;
    self->unk_0x40 = 0;
    self->mSize = size - (alignedBase - base);
}
#pragma cplusplus reset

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

JASHeap* fn_80028374(JASHeap* self, void* disposer) {
    void* ptr = self;
    JSUTree* tree = ptr;

    fn_80086F44((JSUPtrList*)tree);
    fn_80086E2C((JSUPtrLink*)((u8*)tree + sizeof(JSUPtrList)), self);
    self->mDisposer = disposer;
    self->mBase = NULL;
    self->mSize = 0;
    self->unk_0x40 = 0;
    fn_80043530(self->mMutex);
    return self;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800286DC(JSUTree* tree, JASHeap* heap, JASHeap* next, u8* base, u32 size, bool noTailUpdate);
extern "C" JASHeap* fn_800287BC(JASHeap* self);
extern "C" u32 fn_80028848(JASHeap* self);
extern "C" u32 fn_8002890C(JASHeap* self);
#pragma use_lmw_stmw on
extern "C" u32 fn_800283E8(JASHeap* self, JASHeap* mother, u32 size) {
    JASCriticalSection lock(self->mMutex);

    if (self->mBase != 0) {
        return FALSE;
    }
    if (mother->mBase == 0) {
        return FALSE;
    }

    size = (size + 0x1F) & ~0x1F;
    u32 tailOffset = fn_8002890C(mother);
    u32 curOffset = fn_80028848(mother);
    if (tailOffset + size <= curOffset) {
        JASHeap* tail = fn_800287BC(mother);
        fn_800286DC(&mother->mTree, self, tail, mother->mBase + tailOffset, size, false);
        return TRUE;
    }

    u8* base = mother->mBase;
    u32 bestSize = -1;
    u8* bestBase;
    bool found = false;
    JASHeap* next = 0;
    JSUTreeIterator it;
    for (it = mother->mTree.getFirstChild(); it != 0; ++it) {
        if (base >= mother->mBase + curOffset) {
            break;
        }
        u32 freeSize = ((JASHeap*)it.getObject())->mBase - base;
        if (freeSize >= size && freeSize < bestSize) {
            next = (JASHeap*)it.getObject();
            bestBase = base;
            bestSize = freeSize;
            found = true;
        }
        base = JASHeap_getEnd((JASHeap*)it.getObject());
    }
    if (base != mother->mBase && base < mother->mBase + curOffset) {
        u32 freeSize = JASHeap_getEnd(mother) - base;
        if (freeSize >= size && freeSize < bestSize) {
            bestBase = base;
            next = 0;
            found = true;
        }
    }
    if (!found) {
        return FALSE;
    }
    fn_800286DC(&mother->mTree, self, next, bestBase, size, false);
    return TRUE;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
/* JASHeap::free */
extern "C" u32 fn_800285B8(JASHeap* self) {
    JASCriticalSection lock(self->mMutex);

    if (self->mBase == 0) {
        return FALSE;
    }

    JSUTreeIterator it;
    JSUTreeIterator next;
    for (it = self->mTree.getFirstChild(); it != 0; it = next) {
        next = it;
        ++next;
        fn_800285B8((JASHeap*)it.getObject());
    }

    JSUTree* parentTree = self->mTree.getParent();
    if (parentTree != 0) {
        if (((JASHeap*)parentTree->getObject())->unk_0x40 == self) {
            JSUTree* prev = self->mTree.getPrevChild();
            if (prev != 0) {
                ((JASHeap*)parentTree->getObject())->unk_0x40 = (JASHeap*)prev->getObject();
            } else {
                ((JASHeap*)parentTree->getObject())->unk_0x40 = 0;
            }
        }
        parentTree->removeChild(&self->mTree);
    }

    self->mBase = 0;
    self->unk_0x40 = 0;
    self->mSize = 0;
    if (self->mDisposer != 0) {
        ((JASDisposer*)self->mDisposer)->onDispose();
    }
    return TRUE;
}

#pragma use_lmw_stmw on
/* JASHeap::insertChild. The original's first parameter is `this`; taking it as another type than JASHeap*
 * is only known to be needed for the register allocation (self in r31). */
extern "C" void fn_800286DC(JSUTree* tree, JASHeap* heap, JASHeap* next, u8* base, u32 size, bool noTailUpdate) {
    JASHeap* self = (JASHeap*)tree;
    JASCriticalSection lock(self->mMutex);

    if (!noTailUpdate) {
        JSUTree* prev = next == 0 ? self->mTree.getLastChild() : next->mTree.getPrevChild();

        if (self->unk_0x40 == (prev != 0 ? (JASHeap*)prev->getObject() : 0)) {
            self->unk_0x40 = heap;
        }
    }
    heap->mBase = base;
    heap->mSize = size;
    heap->unk_0x40 = 0;
    self->mTree.insertChild(&next->mTree, &heap->mTree);
}
#pragma use_lmw_stmw reset

/* JASHeap::getTailHeap */
extern "C" JASHeap* fn_800287BC(JASHeap* self) {
    JASCriticalSection lock(self->mMutex);
    JSUTree* tail;

    if (self->unk_0x40 == 0) {
        tail = self->mTree.getFirstChild();
    } else {
        tail = self->unk_0x40->mTree.getNextChild();
    }
    if (tail == 0) {
        return 0;
    }
    return (JASHeap*)tail->getObject();
}

/* JASHeap::getCurOffset */
extern "C" u32 fn_80028848(JASHeap* self) {
    JASCriticalSection lock(self->mMutex);
    JASHeap* tail = fn_800287BC(self);
    u32 offset;

    if (tail == 0) {
        offset = self->mSize;
    } else {
        offset = tail->mBase - self->mBase;
    }
    return offset;
}

extern "C" u32 fn_8002890C(JASHeap* self) {
    JASCriticalSection lock(self->mMutex);
    u32 size;

    if (self->unk_0x40 == 0) {
        size = 0;
    } else {
        size = (u32)self->unk_0x40->mBase + self->unk_0x40->mSize - (u32)self->mBase;
    }
    return size;
}
#pragma cplusplus reset

void fn_80028974(JASGenericMemPool* self) {
    self->mFreeList = NULL;
    self->mFreeCount = 0;
    self->mTotalCount = 0;
    self->mUsedMax = 0;
}

JASGenericMemPool* fn_8002898C(JASGenericMemPool* self, s16 flag) {
    if (self != NULL) {
        JASMemChunk* chunk = self->mFreeList;

        while (chunk != NULL) {
            JASMemChunk* next = chunk->mNext;
            fn_800845A4(chunk);
            chunk = next;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" void fn_800289FC(JASGenericMemPool* self, u32 size, s32 count) {
    for (s32 i = 0; i < count; i++) {
        JASMemChunk* chunk = (JASMemChunk*)new (lbl_8053A2C0, 0) u8[size];
        chunk->mNext = self->mFreeList;
        self->mFreeList = chunk;
    }
    self->mFreeCount += count;
    self->mTotalCount += count;
}
#pragma cplusplus reset
void* fn_80028A8C(JASGenericMemPool* self, u32 size) {
    JASMemChunk* chunk = self->mFreeList;

    if (chunk == NULL) {
        return NULL;
    }
    self->mFreeList = chunk->mNext;
    self->mFreeCount--;
    if (self->mUsedMax < self->mTotalCount - self->mFreeCount) {
        self->mUsedMax = self->mTotalCount - self->mFreeCount;
    }
    return chunk;
}

JKRHeap* fn_80028C0C(void);

#pragma cplusplus on
extern "C" JKRHeap* fn_800814D4(u32 size, JKRHeap* parent, bool errorFlag); /* JKRExpHeap::create */

inline void* operator new(u32 size, JKRHeap* heap, s32 alignment) {
    return fn_8008440C(size, heap, alignment);
}

/* JASMemChunkPool<1024, JASThreadingModel::ObjectLevelLockable> */
struct JASMemChunkPool {
    struct MemoryChunk {
        MemoryChunk(MemoryChunk* next) {
            mNextChunk = next;
            mUsedSize = 0;
            mChunks = 0;
        }
        bool isEmpty() { return mChunks == 0; }
        void revive() { mUsedSize = 0; }

        /* 0x00 */ MemoryChunk* mNextChunk;
        /* 0x04 */ u32 mUsedSize;
        /* 0x08 */ u32 mChunks;
        /* 0x0C */ u8 mBuffer[0x400];
    }; // size 0x40C

    JASMemChunkPool() {
        fn_80043530(mMutex);
        mChunk = 0;
        createNewChunk();
    }

    bool createNewChunk() {
        if (mChunk != 0 && mChunk->isEmpty()) {
            mChunk->revive();
            return true;
        }
        MemoryChunk* chunk = mChunk;
        mChunk = new (fn_80028C0C(), 0) MemoryChunk(chunk);
        if (mChunk != 0) {
            return true;
        }
        mChunk = new (lbl_8053A8A8, 0) MemoryChunk(chunk);
        if (mChunk != 0) {
            return true;
        }
        mChunk = chunk;
        return false;
    }

    /* 0x00 */ u8 mMutex[0x18];
    /* 0x18 */ MemoryChunk* mChunk;
}; // size 0x1C
#pragma cplusplus reset

typedef struct JASMemChunkPool JASMemChunkPool;

extern JKRHeap* lbl_8053A2C8;         /* JASKernel's system heap */
extern JASMemChunkPool* lbl_8053A2CC; /* JASKernel's command heap */

/* JASGenericMemPool::free */
void fn_80028AD8(JASGenericMemPool* self, void* ptr, u32 size) {
    JASMemChunk* chunk = (JASMemChunk*)ptr;

    if (chunk != NULL) {
        chunk->mNext = self->mFreeList;
        self->mFreeList = chunk;
        self->mFreeCount++;
    }
}

#pragma cplusplus on
extern "C" void fn_80028AFC(JKRHeap* heap, u32 size) {
    lbl_8053A2C8 = fn_800814D4(size, heap, false);
    lbl_8053A2CC = new (heap, 0) JASMemChunkPool();
    lbl_8053A2C0 = heap;
}
#pragma cplusplus reset

/* JASKernel::getSystemHeap */
JKRHeap* fn_80028C0C(void) {
    return lbl_8053A2C8;
}

/* JASKernel::getCommandHeap */
JASMemChunkPool* fn_80028C14(void) {
    return lbl_8053A2CC;
}

#pragma cplusplus on
/* JASKernel::setupAramHeap */
extern "C" void fn_80028C1C(u8* base, u32 size) {
    lbl_8053A2C4 = base;
    initRootHeap(&lbl_804B24BC, base, size);
}
#pragma cplusplus reset

/* JASKernel::getAramHeap */
JASHeap* fn_80028C98(void) {
    return &lbl_804B24BC;
}

