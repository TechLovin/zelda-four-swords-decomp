/* Functions from 0x800834E8 to 0x800858F8, found by decomp-toolkit. */
#include "common.h"
typedef struct HeapState {
    /* 0x0 */ u32 mUsedSize;
    /* 0x4 */ u32 mCheckCode;
} HeapState;


/* JKernel calls its own small functions (operator delete -> JKRHeap::free): built without auto-inlining. */
#pragma auto_inline off
#pragma use_lmw_stmw on

#pragma cplusplus on

class JKRHeap;
struct JSUPtrList;

struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ JSUPtrList* mList;
    /* 0x08 */ JSUPtrLink* mPrev;
    /* 0x0C */ JSUPtrLink* mNext;
}; // size 0x10

struct JSUPtrList {
    JSUPtrLink* getFirstLink() const { return mHead; }

    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
}; // size 0xC

extern "C" {
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object); /* JSUPtrLink::JSUPtrLink */
void fn_80086F44(JSUPtrList* self);                      /* JSUPtrList::initiate */
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);      /* JSUPtrList::append */
}

/* JSUTree<JKRHeap> */
struct JSUHeapTree : public JSUPtrList, public JSUPtrLink {
    /* the constructor */
    JSUHeapTree* construct(JKRHeap* owner) {
        JSUHeapTree* self = this;

        fn_80086F44(self);
        fn_80086E2C(&static_cast<JSUPtrLink&>(*self), owner);
        return self;
    }
    u8 appendChild(JSUHeapTree* child) { return fn_80086F58(this, child); }
    JKRHeap* getObject() const { return (JKRHeap*)mObject; }
    JSUHeapTree* getFirstChild() const { return static_cast<JSUHeapTree*>(mHead); }
    JSUHeapTree* getNextChild() const { return static_cast<JSUHeapTree*>(mNext); }
    JSUHeapTree* getParent() const { return static_cast<JSUHeapTree*>(mList); }
}; // size 0x1C

class JKRDisposer {
public:
    /* 0x08 */ virtual ~JKRDisposer();

    /* 0x04 */ JKRHeap* mDisposerHeap;
    /* 0x08 */ JSUPtrLink mDisposerLink;
}; // size 0x18

class JKRHeap : public JKRDisposer {
public:
    /* 0x08 */ virtual ~JKRHeap();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual bool check();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void* alloc(u32 size, int alignment);
    /* 0x28 */ virtual void free(void* ptr);
    /* 0x2C */ virtual void freeAll();
    /* 0x30 */ virtual void freeTail();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual s32 resize(void* ptr, u32 size);
    /* 0x3C */ virtual s32 getSize(void* ptr);
    /* 0x40 */ virtual s32 getFreeSize();
    /* 0x44 */ virtual void* getMaxFreeBlock();
    /* 0x48 */ virtual s32 getTotalFreeSize();
    /* 0x4C */ virtual s32 changeGroupID(u8 groupID);

    /* 0x18 */ u8 mMutex[0x18];
    /* 0x30 */ u8* mStart;
    /* 0x34 */ u8* mEnd;
    /* 0x38 */ u32 mSize;
    /* 0x3C */ u8 mDebugFill;
    /* 0x3D */ u8 mCheckMemoryFilled;
    /* 0x40 */ JSUHeapTree mChildTree;
    /* 0x5C */ JSUPtrList mDisposerList;
    /* 0x68 */ u8 mErrorFlag;
    /* 0x69 */ u8 mInitFlag;
}; // size 0x6C

extern "C" {
extern JKRHeap* lbl_8053A8A8; /* sSystemHeap */
extern JKRHeap* lbl_8053A8AC; /* sCurrentHeap */
extern void* lbl_8053A8BC;    /* mCodeStart */
extern void* lbl_8053A8C0;    /* mCodeEnd */
extern void* lbl_8053A8C4;    /* mUserRamStart */
extern void* lbl_8053A8C8;    /* mUserRamEnd */
extern u32 lbl_8053A8CC;      /* mMemorySize */

void* OSGetArenaHi(void);
void* OSGetArenaLo(void);
void OSSetArenaHi(void* newHi);
void OSSetArenaLo(void* newLo);
void* fn_80040B90(void* arenaStart, void* arenaEnd, s32 maxHeaps); /* OSInitAlloc */

void* fn_80083868(u32 size, int alignment, JKRHeap* heap);
void* fn_800838C8(JKRHeap* heap, u32 size, int alignment);
void fn_800838F4(void* ptr, JKRHeap* heap);
void fn_8008393C(JKRHeap* heap, void* ptr);
JKRHeap* fn_80083B50(void* ptr); /* JKRHeap::findFromRoot */

extern JKRHeap* lbl_8053A8B0; /* sRootHeap */
extern void (*lbl_8053A8B4)(void* heap, u32 size, int alignment); /* mErrorHandler */
extern u8 lbl_80539D80;       /* sDefaultFillFlag */
extern u8 lbl_8053A8B8;       /* sDefaultFillCheckFlag */
extern u8 lbl_80498E98[];     /* JKRHeap's vtable */

void* fn_8007E6F4(void* self);                         /* JKRDisposer::JKRDisposer */
void fn_80043530(void* mutex);                         /* OSInitMutex */
JKRHeap* fn_8008381C(JKRHeap* self);                   /* JKRHeap::becomeSystemHeap */
JKRHeap* fn_8008382C(JKRHeap* self);                   /* JKRHeap::becomeCurrentHeap */
void fn_80084338(void* heap, u32 size, int alignment); /* JKRDefaultMemoryErrorRoutine */
void dtor_80084580(void* ptr);                          /* operator delete */
JKRHeap* fn_80083BB0(JKRHeap* self, void* ptr);         /* JKRHeap::find */
JKRHeap* fn_80083EA0(JKRHeap* self, void* ptr);         /* JKRHeap::findAllHeap */
void fn_8008425C(void* self);                           /* JKRHeap::callAllDisposer */
JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 flag);    /* JSUPtrList::~JSUPtrList */
}

/* start of the OS globals in low memory */
struct OSBootInfo {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ u32 memorySize;
};

/* JKRHeap::alloc(size, alignment, heap) */
extern "C" JSUPtrList* fn_800834E8(JSUPtrList* self, s16 flag) {
    if (self != 0) {
        fn_80086EDC(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" JKRHeap* fn_8008353C(JKRHeap* self, void* data, u32 size, JKRHeap* parent, u8 errorFlag) {
    fn_8007E6F4(self);
    *(void**)self = lbl_80498E98;
    self->mChildTree.construct(self);
    fn_80086F44(&self->mDisposerList);
    fn_80043530(self->mMutex);
    self->mSize = size;
    self->mStart = (u8*)data;
    self->mEnd = (u8*)data + size;

    if (parent == 0) {
        fn_8008381C(self);
        fn_8008382C(self);
    } else {
        parent->mChildTree.appendChild(&self->mChildTree);
        if (lbl_8053A8A8 == lbl_8053A8B0) {
            fn_8008381C(self);
        }
        if (lbl_8053A8AC == lbl_8053A8B0) {
            fn_8008382C(self);
        }
    }

    self->mErrorFlag = errorFlag;
    if (self->mErrorFlag == TRUE && lbl_8053A8B4 == 0) {
        lbl_8053A8B4 = fn_80084338;
    }

    self->mDebugFill = lbl_80539D80;
    self->mCheckMemoryFilled = lbl_8053A8B8;
    self->mInitFlag = FALSE;
    return self;
}

extern "C" {
extern u8 lbl_80498E98[]; /* JKRHeap's vtable */

u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link); /* JSUPtrList::remove */
void* fn_80086E44(JSUPtrLink* self, s16 flag);      /* JSUPtrLink::~JSUPtrLink */
void* fn_8007E75C(void* self, s16 flag);            /* JKRDisposer::~JKRDisposer */
}

/* JSUTree<JKRHeap>::removeChild */
static inline u8 JSUHeapTree_removeChild(JSUHeapTree* self, JSUHeapTree* child) {
    return fn_80087298(self, child);
}

/* JKRHeap::~JKRHeap */
extern "C" JKRHeap* fn_80083660(JKRHeap* self, s16 flag) {
    if (self != 0) {
        *(void**)self = lbl_80498E98;
        JSUHeapTree_removeChild(self->mChildTree.getParent(), &self->mChildTree);

        JSUHeapTree* nextRootHeap = lbl_8053A8B0->mChildTree.getFirstChild();

        if (lbl_8053A8AC == self) {
            lbl_8053A8AC = nextRootHeap == 0 ? lbl_8053A8B0 : nextRootHeap->getObject();
        }
        if (lbl_8053A8A8 == self) {
            lbl_8053A8A8 = nextRootHeap == 0 ? lbl_8053A8B0 : nextRootHeap->getObject();
        }

        if (&self->mDisposerList != 0) {
            fn_80086EDC(&self->mDisposerList, 0);
        }
        if (&self->mChildTree != 0) {
            if ((JSUPtrLink*)&self->mChildTree != 0) {
                fn_80086E44(&self->mChildTree, 0);
            }
            if ((JSUPtrList*)&self->mChildTree != 0) {
                fn_80086EDC(&self->mChildTree, 0);
            }
        }
        fn_8007E75C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" BOOL fn_80083774(char** memory, u32* size, int maxHeaps) {
    void* arenaLo = OSGetArenaLo();
    void* arenaHi = OSGetArenaHi();
    void* arenaStart;
    OSBootInfo* codeStart;

    if (arenaLo == arenaHi) {
        return FALSE;
    }

    arenaStart = fn_80040B90(arenaLo, arenaHi, maxHeaps);
    arenaHi = (void*)((u32)arenaHi & ~0x1F);
    arenaLo = (void*)(((u32)arenaStart + 0x1F) & ~0x1F);
    codeStart = (OSBootInfo*)0x80000000;
    lbl_8053A8BC = codeStart;
    lbl_8053A8C0 = arenaLo;
    lbl_8053A8C4 = arenaLo;
    lbl_8053A8C8 = arenaHi;
    lbl_8053A8CC = codeStart->memorySize;
    OSSetArenaLo(arenaHi);
    OSSetArenaHi(arenaHi);
    *memory = (char*)arenaLo;
    *size = (u32)arenaHi - (u32)arenaLo;
    return TRUE;
}

extern "C" JKRHeap* fn_8008381C(JKRHeap* self) {
    JKRHeap* prev = lbl_8053A8A8;

    lbl_8053A8A8 = self;
    return prev;
}

extern "C" JKRHeap* fn_8008382C(JKRHeap* self) {
    JKRHeap* prev = lbl_8053A8AC;

    lbl_8053A8AC = self;
    return prev;
}

extern "C" void fn_8008383C(JKRHeap* heap) {
    heap->unkVirtual_0x20();
}

extern "C" void* fn_80083868(u32 size, int alignment, JKRHeap* heap) {
    if (heap != 0) {
        return fn_800838C8(heap, size, alignment);
    }

    if (lbl_8053A8AC != 0) {
        return fn_800838C8(lbl_8053A8AC, size, alignment);
    }

    return 0;
}

/* JKRHeap::alloc(size, alignment) */
extern "C" void* fn_800838C8(JKRHeap* heap, u32 size, int alignment) {
    return heap->alloc(size, alignment);
}

/* JKRHeap::free(ptr, heap) */
extern "C" void fn_800838F4(void* ptr, JKRHeap* heap) {
    if (heap == 0) {
        heap = fn_80083B50(ptr);
        if (heap == 0) {
            return;
        }
    }

    fn_8008393C(heap, ptr);
}

/* JKRHeap::free(ptr) */
extern "C" void fn_8008393C(JKRHeap* heap, void* ptr) {
    heap->free(ptr);
}

/* JKRHeap::callAllDisposer() */
extern "C" void fn_80083968(void* self) {
    JKRHeap* heap = (JKRHeap*)self;

    while (heap->mDisposerList.mHead != 0) {
        ((JKRDisposer*)heap->mDisposerList.mHead->mObject)->~JKRDisposer();
    }
}

/* JKRHeap::freeAll() */
extern "C" void fn_800839B8(JKRHeap* heap) {
    heap->freeAll();
}

/* JKRHeap::resize(ptr, size) */
extern "C" s32 fn_800839E4(JKRHeap* heap, void* ptr, u32 size) {
    return heap->resize(ptr, size);
}

/* JKRHeap::getSize(ptr) */
extern "C" s32 fn_80083A10(JKRHeap* heap, void* ptr) {
    return heap->getSize(ptr);
}

/* JKRHeap::getFreeSize() */
extern "C" s32 fn_80083A3C(JKRHeap* heap) {
    return heap->getFreeSize();
}

/* JKRHeap::getTotalFreeSize() */
extern "C" s32 fn_80083A68(JKRHeap* heap) {
    return heap->getTotalFreeSize();
}

/* JKRHeap::changeGroupID(groupID) */
extern "C" s32 fn_80083A94(JKRHeap* heap, u8 groupID) {
    return heap->changeGroupID(groupID);
}

/* JSUTreeIterator<JKRHeap> */
struct JSUHeapTreeIterator {
    /* 0x00 */ JSUHeapTree* mTree;
};

extern "C" s32 fn_80083AC0(void) {
    return 0;
}

extern "C" s32 fn_80083AC8(void) {
    return 0;
}

/* JKRHeap::getMaxAllocatableSize(alignment) */
extern "C" s32 fn_80083AD0(JKRHeap* heap, int alignment) {
    u32 maxFreeBlock = (u32)heap->getMaxFreeBlock();
    s32 freeSize = heap->getFreeSize();
    s32 ptrOffset = (alignment - 1) & (alignment - (maxFreeBlock & 0xF));

    return (freeSize - ptrOffset) & ~(alignment - 1);
}

extern "C" JKRHeap* fn_80083B50(void* ptr) {
    if (lbl_8053A8B0 == 0) {
        return 0;
    }
    if (lbl_8053A8B0->mStart <= (u8*)ptr && (u8*)ptr < lbl_8053A8B0->mEnd) {
        return fn_80083BB0(lbl_8053A8B0, ptr);
    }
    return fn_80083EA0(lbl_8053A8B0, ptr);
}

/* JSUPtrList::getFirstLink */
extern "C" inline JSUPtrLink* fn_80028DA0(const JSUPtrList* self) {
    return self->mHead;
}

/* JSUTree<JKRHeap>::getNextChild */
extern "C" inline JSUHeapTree* fn_80083E20(const JSUHeapTree* self) {
    return static_cast<JSUHeapTree*>(self->mNext);
}

/* JSUTreeIterator<JKRHeap>::operator!= */
extern "C" inline bool fn_80083E34(const JSUHeapTreeIterator* self, const JSUHeapTree* tree) {
    return self->mTree != tree;
}

/* JSUTree<JKRHeap>::getEndChild */
extern "C" inline JSUHeapTree* fn_80083E4C(const JSUHeapTree* self) {
    return 0;
}

/* JSUTreeIterator<JKRHeap>::operator++ */
extern "C" inline void fn_80083E54(JSUHeapTreeIterator* self) {
    self->mTree = fn_80083E20(self->mTree);
}

/* JSUTreeIterator<JKRHeap>::operator-> */
extern "C" inline JKRHeap* fn_80083E70(const JSUHeapTreeIterator* self) {
    return self->mTree->getObject();
}

/* JSUTreeIterator<JKRHeap>::operator= */
extern "C" inline void fn_80083E7C(JSUHeapTreeIterator* self, JSUHeapTree* tree) {
    self->mTree = tree;
}

/* JSUTree<JKRHeap>::getNumChildren */
extern "C" inline u32 fn_80083E84(const JSUHeapTree* self) {
    return self->mLength;
}

/* JSUTree<JKRHeap>::getFirstChild */
extern "C" inline JSUHeapTree* fn_80083E8C(const JSUHeapTree* self) {
    return static_cast<JSUHeapTree*>(fn_80028DA0(self));
}

/* find and findAllHeap are inlined into themselves */
#pragma auto_inline on

/* JKRHeap::find */
extern "C" JKRHeap* fn_80083BB0(JKRHeap* self, void* ptr) {
    if (self->mStart <= (u8*)ptr && (u8*)ptr < self->mEnd) {
        if (fn_80083E84(&self->mChildTree) != 0) {
            JSUHeapTreeIterator iterator;

            for (fn_80083E7C(&iterator, fn_80083E8C(&self->mChildTree));
                 fn_80083E34(&iterator, fn_80083E4C(&self->mChildTree)); fn_80083E54(&iterator)) {
                JKRHeap* result = fn_80083BB0(fn_80083E70(&iterator), ptr);

                if (result != 0) {
                    return result;
                }
            }
        }
        return self;
    }
    return 0;
}

/* JKRHeap::findAllHeap */
extern "C" JKRHeap* fn_80083EA0(JKRHeap* self, void* ptr) {
    if (fn_80083E84(&self->mChildTree) != 0) {
        JSUHeapTreeIterator iterator;

        for (fn_80083E7C(&iterator, fn_80083E8C(&self->mChildTree));
             fn_80083E34(&iterator, fn_80083E4C(&self->mChildTree)); fn_80083E54(&iterator)) {
            JKRHeap* result = fn_80083EA0(fn_80083E70(&iterator), ptr);

            if (result != 0) {
                return result;
            }
        }
    }
    if (self->mStart <= (u8*)ptr && (u8*)ptr < self->mEnd) {
        return self;
    }
    return 0;
}

#pragma auto_inline off

extern "C" s32 fn_80084110(JKRHeap* self, void* ptr, u32 size) {
    JSUPtrLink* last = 0;
    u8* begin = (u8*)ptr;
    u8* end = begin + size;
    JSUPtrLink* link = self->mDisposerList.getFirstLink();

    while (link != 0) {
        JKRDisposer* disposer = (JKRDisposer*)link->mObject;

        if (begin <= (u8*)disposer && (u8*)disposer < end) {
            disposer->~JKRDisposer();
            if (last == 0) {
                link = self->mDisposerList.getFirstLink();
            } else {
                link = last->mNext;
            }
        } else {
            last = link;
            link = link->mNext;
        }
    }
    return 0;
}

extern "C" void fn_800841B8(void* self, void* begin, void* end) {
    JKRHeap* heap = (JKRHeap*)self;
    JSUPtrLink* last = 0;
    JSUPtrLink* link = heap->mDisposerList.getFirstLink();

    while (link != 0) {
        JKRDisposer* disposer = (JKRDisposer*)link->mObject;

        if ((u8*)begin <= (u8*)disposer && (u8*)disposer < (u8*)end) {
            disposer->~JKRDisposer();
            if (last == 0) {
                link = heap->mDisposerList.getFirstLink();
            } else {
                link = last->mNext;
            }
        } else {
            last = link;
            link = link->mNext;
        }
    }
}

extern "C" void fn_8008425C(void* self) {
    JKRHeap* heap = (JKRHeap*)self;

    while (heap->mDisposerList.mHead != 0) {
        ((JKRDisposer*)heap->mDisposerList.mHead->mObject)->~JKRDisposer();
    }
}

extern "C" void fn_800842AC(void* dst, void* src, u32 size) {
    u32 count = (size + 3) / 4;
    u32* dst32 = (u32*)dst;
    u32* src32 = (u32*)src;

    while (count > 0) {
        *dst32 = *src32;
        dst32++;
        src32++;
        count--;
    }
}

extern "C" {
extern const char lbl_8045E678[];  /* "JKRHeap.cpp" */
extern const char lbl_8053B740[3]; /* "%s" */
extern const char lbl_8053B744[7]; /* "abort\n" */

void fn_8008A324(const char* file, int line, const char* fmt, ...); /* JUTAssertion::showAssert_f */
}

/* JKRDefaultMemoryErrorRoutine */
extern "C" void fn_80084338(void* heap, u32 size, int alignment) {
    fn_8008A324(lbl_8045E678, 831, lbl_8053B740, lbl_8053B744);
}

/* operator new(size) */
extern "C" void* fn_80084370(u32 size) {
    JKRHeap* heap = lbl_8053A8AC;

    if (heap != 0) {
        return heap->alloc(size, 4);
    }
    return 0;
}

/* operator new(size, alignment) */
extern "C" void* fn_800843BC(u32 size, int alignment) {
    JKRHeap* heap = lbl_8053A8AC;

    if (heap != 0) {
        return heap->alloc(size, alignment);
    }
    return 0;
}

/* operator new(size, heap, alignment) */
extern "C" void* fn_8008440C(u32 size, JKRHeap* heap, int alignment) {
    if (heap != 0) {
        return heap->alloc(size, alignment);
    }

    if (lbl_8053A8AC != 0) {
        return lbl_8053A8AC->alloc(size, alignment);
    }
    return 0;
}

extern "C" void* fn_80084478(u32 size) {
    JKRHeap* heap = lbl_8053A8AC;

    if (heap != 0) {
        return heap->alloc(size, 4);
    }
    return 0;
}

extern "C" void* fn_800844C4(u32 size, int alignment) {
    JKRHeap* heap = lbl_8053A8AC;

    if (heap != 0) {
        return heap->alloc(size, alignment);
    }
    return 0;
}

extern "C" void* fn_80084514(u32 size, JKRHeap* heap, int alignment) {
    if (heap != 0) {
        return heap->alloc(size, alignment);
    }

    if (lbl_8053A8AC != 0) {
        return lbl_8053A8AC->alloc(size, alignment);
    }
    return 0;
}

extern "C" void dtor_80084580(void* ptr) {
    fn_800838F4(ptr, 0);
}

extern "C" void fn_800845A4(void* ptr) {
    fn_800838F4(ptr, 0);
}

/* JKRHeap::TState */
typedef struct JKRHeapState {
    /* 0x00 */ u32 mUsedSize;
    /* 0x04 */ u32 mCheckCode;
    /* 0x08 */ u8 unk_0x8[0xC];
    /* 0x14 */ u32 mId;
} JKRHeapState; // size 0x18

struct SDIDirEntry {
    /* 0x00 */ u32 type;
    /* 0x04 */ u32 nameOffset;
    /* 0x08 */ u16 unk_0x8;
    /* 0x0A */ u16 numEntries;
    /* 0x0C */ u32 firstFileIndex;
};

struct SDIFileEntry {
    /* 0x00 */ u16 fileID;
    /* 0x02 */ u16 hash;
    /* 0x04 */ u32 typeFlagsAndNameOffset;
    /* 0x08 */ u32 dataOffset;
    /* 0x0C */ u32 dataSize;
    /* 0x10 */ void* data;
};

struct SArcHeader {
    /* 0x00 */ u32 signature;
    /* 0x04 */ u32 fileLength;
    /* 0x08 */ u32 headerLength;
    /* 0x0C */ u32 fileDataOffset;
};

struct SArcDataInfo {
    /* 0x00 */ u32 numNodes;
    /* 0x04 */ u32 nodeOffset;
    /* 0x08 */ u32 numFileEntries;
    /* 0x0C */ u32 fileEntryOffset;
    /* 0x10 */ u32 stringTableLength;
    /* 0x14 */ u32 stringTableOffset;
};

struct JKRMemArchive {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 unk_0x4[0x14];
    /* 0x18 */ JSUPtrLink mFileLoaderLink;
    /* 0x28 */ const char* mVolumeName;
    /* 0x2C */ u32 mVolumeType;
    /* 0x30 */ u8 mIsMounted;
    /* 0x34 */ s32 mMountCount;
    /* 0x38 */ JKRHeap* mHeap;
    /* 0x3C */ u8 mMountMode;
    /* 0x40 */ s32 mEntryNum;
    /* 0x44 */ SArcDataInfo* mArcInfoBlock;
    /* 0x48 */ SDIDirEntry* mNodes;
    /* 0x4C */ SDIFileEntry* mFiles;
    /* 0x50 */ s32* mExpandedSize;
    /* 0x54 */ const char* mStringTable;
    /* 0x58 */ u32 unk_0x58;
    /* 0x5C */ s32 mCompression;
    /* 0x60 */ s32 mMountDirection;
    /* 0x64 */ SArcHeader* mArcHeader;
    /* 0x68 */ u8* mArchiveData;
    /* 0x6C */ u8 mIsOpen;
}; // size 0x70

extern "C" {
extern u8 lbl_80498EF8[];       /* JKRMemArchive's vtable */
extern JSUPtrList lbl_8052E844; /* sVolumeList */

void* fn_8007BC7C(JKRMemArchive* self, s32 entryNum, s32 mountMode); /* JKRArchive::JKRArchive */
void* fn_8007BD24(JKRMemArchive* self, s16 flag);                    /* JKRArchive::~JKRArchive */
u8 fn_80087010(JSUPtrList* self, JSUPtrLink* link);                  /* JSUPtrList::append */
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);                  /* JSUPtrList::remove */

void dtor_80084580(void* ptr);
void fn_800845C8(void);
void fn_800845E4(void);
JKRMemArchive* fn_800845F0(JKRMemArchive* self, s32 entryNum, s32 mountDirection);
JKRMemArchive* fn_800846AC(JKRMemArchive* self, s16 flag);
bool fn_80084754(JKRMemArchive* self, s32 entryNum, s32 mountDirection);
void* memcpy(void* dst, const void* src, u32 n);
u32 fn_80084A44(u8* src, u32 srcLength, u8* dst, u32 dstLength, int compression); /* JKRMemArchive::fetchResource_subroutine */
}

/* SDIFileEntry attributes (top byte of typeFlagsAndNameOffset) */
#define JKRARCHIVE_ATTR_COMPRESSION 0x04
#define JKRARCHIVE_ATTR_YAZ0 0x80

enum JKRCompression {
    JKRCOMPRESSION_NONE = 0,
    JKRCOMPRESSION_YAY0 = 1,
    JKRCOMPRESSION_YAZ0 = 2
};

static inline int JKRConvertAttrToCompressionType(u32 attr) {
    int compression;

    if (!(attr & JKRARCHIVE_ATTR_COMPRESSION)) {
        compression = JKRCOMPRESSION_NONE;
    } else if (attr & JKRARCHIVE_ATTR_YAZ0) {
        compression = JKRCOMPRESSION_YAZ0;
    } else {
        compression = JKRCOMPRESSION_YAY0;
    }
    return compression;
}

/* Size of the data once expanded, from the header of a SZP / SZS file */
static inline u32 JKRDecompExpandSize(const u8* src) {
    return (src[4] << 24) | (src[5] << 16) | (src[6] << 8) | src[7];
}

/* JKRFileLoader's virtual functions, for calls through the vtable. */
class JKRFileLoader {
public:
    /* 0x08 */ virtual ~JKRFileLoader();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual u8 becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
    /* 0x1C */ virtual u32 readResource(void* buffer, u32 bufferSize, const char* path);
    /* 0x20 */ virtual u32 readResource(void* buffer, u32 bufferSize, u32 type, const char* name);
    /* 0x24 */ virtual void removeResourceAll();
    /* 0x28 */ virtual u8 removeResource(void* resource);
    /* 0x2C */ virtual u8 detachResource(void* resource);
    /* 0x30 */ virtual s32 getResSize(const void* resource) const;
};

extern "C" {
extern const char lbl_8045E688[];  /* "JKRMemArchive.cpp" */
extern const char lbl_8045E69C[];
extern const char lbl_8053B750[3]; /* "%s" */

SDIFileEntry* fn_8007C640(const JKRMemArchive* self, const void* resource); /* JKRArchive::findPtrResource */
s32 fn_8007E23C(u8* src, u8* dst, u32 srcLength, u32 dstLength);            /* JKRDecomp::orderSync */
}

void fn_800845C8(void) {

}

extern "C" bool fn_800845CC(JKRHeap* self, const JKRHeapState* a, const JKRHeapState* b) {
    return a->mCheckCode == b->mCheckCode;
}

void fn_800845E4(void) {

}

extern "C" s32 fn_800845E8(void) {
    return 1;
}

JKRMemArchive* fn_800845F0(JKRMemArchive* self, s32 entryNum, s32 mountDirection) {
    fn_8007BC7C(self, entryNum, 1);
    self->vtbl = lbl_80498EF8;
    self->mIsMounted = FALSE;
    self->mMountDirection = mountDirection;
    if (!fn_80084754(self, entryNum, self->mMountDirection)) {
        return self;
    }
    self->mVolumeType = 'RARC';
    self->mVolumeName = self->mStringTable + self->mNodes->nameOffset;
    fn_80087010(&lbl_8052E844, &self->mFileLoaderLink);
    self->mIsMounted = TRUE;
    return self;
}

typedef struct OSMutex {
    /* 0x00 */ u8 unk_0x0[0x18];
} OSMutex; // size 0x18

/* JKRSolidHeap::Unknown: saved heap states */
typedef struct JKRSolidHeapState JKRSolidHeapState;
struct JKRSolidHeapState {
    /* 0x00 */ u32 mName;
    /* 0x04 */ u32 mFreeSize;
    /* 0x08 */ u8* mSolidHead;
    /* 0x0C */ u8* mSolidTail;
    /* 0x10 */ JKRSolidHeapState* mNext;
};

typedef struct JKRSolidHeap {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 unk_0x4[0x14];
    /* 0x18 */ OSMutex mMutex;
    /* 0x30 */ u8* mStart;
    /* 0x34 */ u8* mEnd;
    /* 0x38 */ u32 mSize;
    /* 0x3C */ u8 unk_0x3C[0x2C];
    /* 0x68 */ u8 mErrorFlag;
    /* 0x6C */ u32 mFreeSize;
    /* 0x70 */ u8* mSolidHead;
    /* 0x74 */ u8* mSolidTail;
    /* 0x78 */ JKRSolidHeapState* mStates;
} JKRSolidHeap; // size 0x7C

/* The heap's data starts at the next 0x10 boundary after the JKRSolidHeap itself */
#define JKR_SOLID_HEAP_SIZE ((sizeof(JKRSolidHeap) + 0xF) & ~0xF)

extern "C" {
void* fn_80084E48(JKRSolidHeap* self, u32 size, int alignment); /* JKRSolidHeap::alloc */
void* fn_80084EF8(JKRSolidHeap* self, u32 size, int alignment); /* JKRSolidHeap::allocFromHead */

/* JKRSolidHeap's strings: defined here because fn_800852A8 addresses its three from the start of the pool */
extern const char lbl_8045E6B0[] = "allocFromHead: cannot alloc memory (0x%x byte).\n";
extern const char lbl_8045E6E4[] = "allocFromTail: cannot alloc memory (0x%x byte).\n";
extern const char lbl_8045E718[] = "free: cannot free memory block (%08x)\n";
extern const char lbl_8045E740[] = "resize: cannot resize memory block (%08x: %d)\n";
extern const char lbl_8045E770[] = "getSize: cannot get memory block size (%08x)\n";
extern const char lbl_8045E7A0[] = "check: bad total memory block size (%08X, %08X)\n";
extern const char lbl_8045E7D4[] = "head %08x: %08x\n";
extern const char lbl_8045E7E8[] = "tail %08x: %08x\n";
extern const char lbl_8045E7FC[] = "%d / %d bytes (%6.2f%%) used\n";

void fn_80043568(OSMutex* mutex);                     /* OSLockMutex */
void fn_80043644(OSMutex* mutex);                     /* OSUnlockMutex */
void fn_80083968(void* self);                         /* JKRHeap::callAllDisposer */
void fn_800841B8(void* self, void* begin, void* end); /* JKRHeap::dispose(begin, end) */
void fn_800890B0(const char* fmt, ...);               /* JUTWarningConsole_f */

extern u8 lbl_80498F48[];     /* JKRSolidHeap's vtable */
extern JKRHeap* lbl_8053A8B0; /* sRootHeap */
extern void (*lbl_8053A8B4)(void* heap, u32 size, int alignment); /* mErrorHandler */

void* fn_80084FD0(JKRSolidHeap* self, u32 size, int alignment);
void fn_800850A0(JKRSolidHeap* self, void* ptr);

s32 fn_800839E4(JKRHeap* heap, void* ptr, u32 size);                                /* JKRHeap::resize */
s32 fn_80083AD0(JKRHeap* heap, int alignment);                                      /* JKRHeap::getMaxAllocatableSize */

JKRSolidHeap* fn_80084BAC(u32 size, JKRHeap* parent, u8 errorFlag);
void fn_80084C60(JKRSolidHeap* self);
JKRSolidHeap* fn_80084CC0(JKRSolidHeap* self, void* data, u32 size, JKRHeap* parent, u8 errorFlag);
s32 fn_80084D84(JKRSolidHeap* self);
void fn_800850CC(JKRSolidHeap* self);
void fn_8008512C(JKRSolidHeap* self);
}

static inline void* JKRAllocFromHeap(JKRHeap* heap, u32 size, int alignment) {
    return fn_80083868(size, alignment, heap);
}

JKRMemArchive* fn_800846AC(JKRMemArchive* self, s16 flag) {
    if (self != 0) {
        self->vtbl = lbl_80498EF8;
        if (self->mIsMounted == TRUE) {
            if (self->mIsOpen && self->mArcHeader != 0) {
                fn_800838F4(self->mArcHeader, self->mHeap);
            }
            fn_80087298(&lbl_8052E844, &self->mFileLoaderLink);
            self->mIsMounted = FALSE;
        }
        fn_8007BD24(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" {
void* fn_80080828(s32 entryNum, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap, s32 allocDirection,
                  u32 startOffset, s32* compression, u32* returnSize); /* JKRDvdRipper::loadToMainRAM */
void DCInvalidateRange(void* addr, u32 length);
}

/* JKRMemArchive::open(entryNum, mountDirection) */
extern "C" bool fn_80084754(JKRMemArchive* self, s32 entryNum, s32 mountDirection) {
    self->mArcHeader = 0;
    self->mArcInfoBlock = 0;
    self->mArchiveData = 0;
    self->mNodes = 0;
    self->mFiles = 0;
    self->mStringTable = 0;
    self->mIsOpen = FALSE;
    self->mMountDirection = mountDirection;

    if (self->mMountDirection == 1) {
        u32 loadedSize;
        self->mArcHeader = (SArcHeader*)fn_80080828(entryNum, 0, 1, 0, self->mHeap, 1, 0, &self->mCompression, &loadedSize);
        if (self->mArcHeader != 0) {
            DCInvalidateRange(self->mArcHeader, loadedSize);
        }
    } else {
        u32 loadedSize;
        self->mArcHeader = (SArcHeader*)fn_80080828(entryNum, 0, 1, 0, self->mHeap, 2, 0, &self->mCompression, &loadedSize);
        if (self->mArcHeader != 0) {
            DCInvalidateRange(self->mArcHeader, loadedSize);
        }
    }

    if (self->mArcHeader == 0) {
        self->mMountMode = 0;
    } else {
        self->mArcInfoBlock = (SArcDataInfo*)((u8*)self->mArcHeader + self->mArcHeader->headerLength);
        self->mNodes = (SDIDirEntry*)((u8*)self->mArcInfoBlock + self->mArcInfoBlock->nodeOffset);
        self->mFiles = (SDIFileEntry*)((u8*)self->mArcInfoBlock + self->mArcInfoBlock->fileEntryOffset);
        self->mStringTable = (const char*)((u8*)self->mArcInfoBlock + self->mArcInfoBlock->stringTableOffset);
        self->mArchiveData = (u8*)((u32)self->mArcHeader + self->mArcHeader->headerLength + self->mArcHeader->fileDataOffset);
        self->mIsOpen = TRUE;
    }
    return self->mMountMode != 0;
}

extern "C" void* fn_800848BC(JKRMemArchive* self, SDIFileEntry* fileEntry, u32* resourceSize) {
    if (fileEntry->data == 0) {
        fileEntry->data = self->mArchiveData + fileEntry->dataOffset;
    }
    if (resourceSize != 0) {
        *resourceSize = fileEntry->dataSize;
    }
    return fileEntry->data;
}

extern "C" void* fn_800848F0(JKRMemArchive* self, void* buffer, u32 bufferSize, SDIFileEntry* fileEntry, u32* resourceSize) {
    u32 srcLength = fileEntry->dataSize;

    if (srcLength > bufferSize) {
        srcLength = bufferSize;
    }
    if (fileEntry->data != 0) {
        memcpy(buffer, fileEntry->data, srcLength);
    } else {
        int compression = JKRConvertAttrToCompressionType(fileEntry->typeFlagsAndNameOffset >> 24);
        srcLength = fn_80084A44(self->mArchiveData + fileEntry->dataOffset, srcLength, (u8*)buffer, bufferSize, compression);
    }
    if (resourceSize != 0) {
        *resourceSize = srcLength;
    }
    return buffer;
}

extern "C" void fn_800849B8(JKRMemArchive* self) {
    if (self->mArcInfoBlock == 0) {
        return;
    }
    if (self->mMountMode == 1) {
        return;
    }

    /* fileEntry is never advanced: only the first file is cleared */
    SDIFileEntry* fileEntry = self->mFiles;
    for (u32 i = 0; i < self->mArcInfoBlock->numFileEntries; i++) {
        if (fileEntry->data != 0) {
            fileEntry->data = 0;
        }
    }
}

extern "C" BOOL fn_80084A08(JKRMemArchive* self, void* resource) {
    SDIFileEntry* fileEntry = fn_8007C640(self, resource);

    if (fileEntry == 0) {
        return FALSE;
    }
    fileEntry->data = 0;
    return TRUE;
}

u32 fn_80084A44(u8* src, u32 srcLength, u8* dst, u32 dstLength, int compression) {
    switch (compression) {
    case JKRCOMPRESSION_NONE:
        if (srcLength > dstLength) {
            srcLength = dstLength;
        }
        memcpy(dst, src, srcLength);
        return srcLength;
    case JKRCOMPRESSION_YAY0:
    case JKRCOMPRESSION_YAZ0: {
        u32 expandSize = JKRDecompExpandSize(src);
        if (expandSize > dstLength) {
            expandSize = dstLength;
        }
        fn_8007E23C(src, dst, expandSize, 0);
        return expandSize;
    }
    default:
        fn_8008A324(lbl_8045E688, 723, lbl_8053B750, lbl_8045E69C);
        return 0;
    }
}

extern "C" s32 fn_80084B1C(const JKRMemArchive* self, const void* resource) {
    SDIFileEntry* fileEntry = fn_8007C640(self, resource);

    if (fileEntry == 0) {
        return -1;
    }
    if (((fileEntry->typeFlagsAndNameOffset >> 24) & JKRARCHIVE_ATTR_COMPRESSION) == 0) {
        return ((const JKRFileLoader*)self)->getResSize(resource);
    } else {
        return JKRDecompExpandSize((const u8*)resource);
    }
}

JKRSolidHeap* fn_80084BAC(u32 size, JKRHeap* parent, u8 errorFlag) {
    JKRSolidHeap* heap;
    u32 alignedSize;
    u8* memory;
    u8* data;

    if (parent == 0) {
        parent = lbl_8053A8B0;
    }
    if (size == 0xFFFFFFFF) {
        size = fn_80083AD0(parent, 0x10);
    }
    alignedSize = size & ~0xF;
    if (alignedSize < JKR_SOLID_HEAP_SIZE) {
        return 0;
    }
    memory = (u8*)JKRAllocFromHeap(parent, alignedSize, 0x10);
    data = memory + JKR_SOLID_HEAP_SIZE;
    if (memory == 0) {
        return 0;
    }
    heap = (JKRSolidHeap*)memory;
    if (heap != 0) {
        heap = fn_80084CC0(heap, data, alignedSize - JKR_SOLID_HEAP_SIZE, parent, errorFlag);
    }
    return heap;
}

void fn_80084C60(JKRSolidHeap* self) {
    JKRHeap* parent = ((JKRHeap*)self)->mChildTree.getParent()->getObject();

    if (parent != 0) {
        ((JKRHeap*)self)->~JKRHeap();
        fn_800838F4(self, parent);
    }
}

JKRSolidHeap* fn_80084CC0(JKRSolidHeap* self, void* data, u32 size, JKRHeap* parent, u8 errorFlag) {
    fn_8008353C((JKRHeap*)self, data, size, parent, errorFlag);
    self->vtbl = lbl_80498F48;
    self->mFreeSize = self->mSize;
    self->mSolidHead = self->mStart;
    self->mSolidTail = self->mEnd;
    self->mStates = 0;
    return self;
}

extern "C" JKRSolidHeap* fn_80084D1C(JKRSolidHeap* self, s16 flag) {
    if (self != 0) {
        self->vtbl = lbl_80498F48;
        fn_8008425C(self);
        fn_80083660((JKRHeap*)self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_80084D84(JKRSolidHeap* self) {
    JKRHeap* parent = ((JKRHeap*)self)->mChildTree.getParent()->getObject();

    if (parent != 0) {
        fn_80043568(&self->mMutex);
        u32 headerSize = self->mStart - (u8*)self;
        u32 newSize = ((self->mSolidHead - self->mStart) + 0x1F) & ~0x1F;
        if (fn_800839E4(parent, self, headerSize + newSize) != -1) {
            self->mFreeSize = 0;
            self->mSize = newSize;
            self->mEnd = self->mStart + self->mSize;
            self->mSolidHead = self->mEnd;
            self->mSolidTail = self->mEnd;
        }
        fn_80043644(&self->mMutex);
        return headerSize + newSize;
    }
    return -1;
}

void* fn_80084E48(JKRSolidHeap* self, u32 size, int alignment) {
    void* ptr;

    fn_80043568(&self->mMutex);
    if (size < 4) {
        size = 4;
    }
    if (alignment >= 0) {
        ptr = fn_80084EF8(self, size, alignment < 4 ? 4 : alignment);
    } else {
        ptr = fn_80084FD0(self, size, -alignment < 4 ? 4 : -alignment);
    }
    fn_80043644(&self->mMutex);
    return ptr;
}

void* fn_80084EF8(JKRSolidHeap* self, u32 size, int alignment) {
    void* ptr;
    u32 start;
    u32 totalSize;

    size = (size + 3) & ~3;
    ptr = 0;
    start = (alignment - 1 + (u32)self->mSolidHead) & ~(alignment - 1);
    totalSize = size + (start - (u32)self->mSolidHead);
    if (totalSize <= self->mFreeSize) {
        ptr = (void*)start;
        self->mSolidHead += totalSize;
        self->mFreeSize -= totalSize;
    } else {
        fn_800890B0(lbl_8045E6B0, totalSize);
        if (self->mErrorFlag == TRUE && lbl_8053A8B4 != 0) {
            lbl_8053A8B4(self, size, alignment);
        }
    }
    return ptr;
}

void* fn_80084FD0(JKRSolidHeap* self, u32 size, int alignment) {
    void* ptr;
    u32 start;
    u32 totalSize;

    size = (size + 3) & ~3;
    ptr = 0;
    start = ((u32)self->mSolidTail - size) & ~(alignment - 1);
    totalSize = (u32)self->mSolidTail - start;
    if (totalSize <= self->mFreeSize) {
        ptr = (void*)start;
        self->mSolidTail -= totalSize;
        self->mFreeSize -= totalSize;
    } else {
        fn_800890B0(lbl_8045E6E4, totalSize);
        if (self->mErrorFlag == TRUE && lbl_8053A8B4 != 0) {
            lbl_8053A8B4(self, size, alignment);
        }
    }
    return ptr;
}

void fn_800850A0(JKRSolidHeap* self, void* ptr) {
    fn_800890B0(lbl_8045E718, ptr);
}

void fn_800850CC(JKRSolidHeap* self) {
    fn_80043568(&self->mMutex);
    fn_80083968(self);
    self->mFreeSize = self->mSize;
    self->mSolidHead = self->mStart;
    self->mSolidTail = self->mEnd;
    self->mStates = 0;
    fn_80043644(&self->mMutex);
}

void fn_8008512C(JKRSolidHeap* self) {
    JKRSolidHeapState* state;

    fn_80043568(&self->mMutex);
    if (self->mSolidTail != self->mEnd) {
        fn_800841B8(self, self->mSolidTail, self->mEnd);
    }
    self->mFreeSize += self->mEnd - self->mSolidTail;
    self->mSolidTail = self->mEnd;
    for (state = self->mStates; state != NULL; state = state->mNext) {
        state->mSolidTail = self->mEnd;
    }
    fn_80043644(&self->mMutex);
}

#pragma cplusplus reset

void fn_800851B8(void) {

}

s32 fn_800851BC(JKRSolidHeap* self, void* ptr, u32 size) {
    fn_800890B0(lbl_8045E740, ptr, size);
    return -1;
}

s32 fn_800851EC(JKRSolidHeap* self, void* ptr) {
    fn_800890B0(lbl_8045E770, ptr);
    return -1;
}

s32 fn_8008521C(JKRSolidHeap* self) {
    s32 result;
    u32 totalSize;

    fn_80043568(&self->mMutex);
    result = TRUE;
    totalSize = self->mFreeSize + ((u32)self->mSolidHead - (u32)self->mStart) + ((u32)self->mEnd - (u32)self->mSolidTail);
    if (totalSize != self->mSize) {
        result = FALSE;
        fn_800890B0(lbl_8045E7A0, self->mSize, totalSize);
    }
    fn_80043644(&self->mMutex);
    return result;
}

#pragma cplusplus on
extern "C" void fn_80088FA8(const char* format, ...); /* JUTReportConsole_f */
extern "C" bool fn_800852A8(JKRSolidHeap* self) {
    bool result = ((JKRHeap*)self)->check();

    fn_80043568(&self->mMutex);
    s32 used = (self->mSolidHead - self->mStart) + (self->mEnd - self->mSolidTail);
    fn_80088FA8(lbl_8045E7D4, self->mStart, self->mSolidHead - self->mStart);
    fn_80088FA8(lbl_8045E7E8, self->mSolidTail, self->mEnd - self->mSolidTail);
    fn_80088FA8(lbl_8045E7FC, used, self->mSize, (f32)used / (f32)self->mSize * 100.0f);
    fn_80043644(&self->mMutex);
    return result;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800853AC(JKRSolidHeap* self, JKRHeapState* state, u32 id) {
    u32 checkCode;

    state->mId = id;
    state->mUsedSize = self->mSize - fn_80083A68((JKRHeap*)self);
    checkCode = (u32)self->mSolidHead;
    checkCode += (u32)self->mSolidTail * 3;
    state->mCheckCode = checkCode;
}
#pragma cplusplus reset

BOOL fn_80085408(void* self, HeapState* a, HeapState* b) {
    BOOL result = TRUE;
    if (a->mCheckCode != b->mCheckCode) {
        result = FALSE;
    }
    if (a->mUsedSize != b->mUsedSize) {
        result = FALSE;
    }
    return result;
}

s32 fn_80085438(void) {
    return 0x534C4944;
}

s32 fn_80085444(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x6C);
}

s32 fn_8008544C(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x70);
}

#pragma cplusplus on

extern "C" s32 fn_80083A3C(JKRHeap* heap); /* JKRHeap::getFreeSize */

/* JKRSolidHeap::getTotalFreeSize */
extern "C" s32 fn_80085454(JKRHeap* self) {
    return fn_80083A3C(self);
}

typedef void* OSMessage;

struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x0[0x20];
}; // size 0x20

struct OSThread {
    /* 0x000 */ u8 unk_0x000[0x304];
    /* 0x304 */ u8* stackBase;
    /* 0x308 */ u32* stackEnd;
    /* 0x30C */ u8 unk_0x30C[0xC];
}; // size 0x318

class JKRThread : public JKRDisposer {
public:
    /* JKRThread::TLoad */
    struct TLoad {
        /* 0x00 */ u8 mValid;
        /* 0x04 */ u32 mSwitchCount;
        /* 0x08 */ u32 mCost;
        /* 0x0C */ u32 mLastTick;
        /* 0x10 */ s32 mThreadId;

        void clear() {
            mCost = 0;
            mSwitchCount = 0;
            mLastTick = 0;
        }
    }; // size 0x14

    /* 0x08 */ virtual ~JKRThread();
    /* 0x0C */ virtual void* run();

    /* 0x18 */ JSUPtrLink mThreadListLink;
    /* 0x28 */ JKRHeap* mHeap;
    /* 0x2C */ OSThread* mThreadRecord;
    /* 0x30 */ OSMessageQueue mMessageQueue;
    /* 0x50 */ OSMessage* mMessages;
    /* 0x54 */ s32 mMessageCount;
    /* 0x58 */ void* mStackMemory;
    /* 0x5C */ u32 mStackSize;
    /* 0x60 */ TLoad mLoadInfo;
    /* 0x74 */ JKRHeap* mCurrentHeap;
    /* 0x78 */ JKRHeap* mCurrentHeapError;
}; // size 0x7C

extern "C" {
extern JSUPtrList lbl_8052E850; /* JKRThread::sThreadList */

void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count); /* OSInitMessageQueue */
BOOL fn_8004581C(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, s32 priority,
                 u16 attribute);                                       /* OSCreateThread */
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);                    /* JSUPtrList::append */
void* fn_8008584C(void* param);

extern u8 lbl_80498FA8[]; /* JKRThread's vtable */

BOOL fn_80045220(OSThread* thread);                     /* OSIsThreadTerminated */
void fn_80045CA4(OSThread* thread);                     /* OSDetachThread */
void OSCancelThread(OSThread* thread);
void* fn_8007E6F4(void* self);                          /* JKRDisposer::JKRDisposer */
void* fn_8007E75C(void* self, s16 flag);                /* JKRDisposer::~JKRDisposer */
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object); /* JSUPtrLink::JSUPtrLink */
void* fn_80086E44(JSUPtrLink* self, s16 flag);          /* JSUPtrLink::~JSUPtrLink */

void fn_8008574C(JKRThread* self, JKRHeap* heap, s32 messageCount);
void fn_800857BC(JKRThread* self, JKRHeap* heap, u32 stackSize, s32 priority);
}

/* JSUListIterator<JKRThread> */
struct JSUThreadListIterator {
    /* 0x00 */ JSUPtrLink* mLink;

    JSUThreadListIterator& operator=(JSUPtrLink* link) {
        mLink = link;
        return *this;
    }
    bool operator!=(const JSUPtrLink* link) const { return mLink != link; }
    JSUThreadListIterator& operator++() {
        mLink = mLink->mNext;
        return *this;
    }
    JKRThread* getObject() const { return (JKRThread*)mLink->mObject; }
    JKRThread* operator->() const { return (JKRThread*)mLink->mObject; }
};

/* JKRThread::searchThread */
static inline JKRThread* JKRThread_searchThread(OSThread* record) {
    JSUPtrList& threadList = lbl_8052E850;
    JSUThreadListIterator iterator;

    for (iterator = threadList.getFirstLink(); iterator != 0; ++iterator) {
        if (iterator->mThreadRecord == record) {
            return iterator.getObject();
        }
    }
    return 0;
}

/* JKRThread::JKRThread(stackSize, messageCount, priority) */
extern "C" JKRThread* fn_80085474(JKRThread* self, u32 stackSize, s32 messageCount, s32 priority) {
    JKRHeap* heap;

    fn_8007E6F4(self);
    *(void**)self = lbl_80498FA8;
    fn_80086E2C(&self->mThreadListLink, self);
    self->mLoadInfo.clear();
    self->mLoadInfo.mValid = FALSE;
    self->mLoadInfo.mThreadId = 0;

    heap = fn_80083B50(self);
    if (heap == 0) {
        heap = lbl_8053A8A8;
    }
    fn_800857BC(self, heap, stackSize, priority);
    fn_8008574C(self, self->mHeap, messageCount);
    return self;
}

/* JKRThread::JKRThread(heap, stackSize, messageCount, priority) */
extern "C" JKRThread* fn_8008552C(JKRThread* self, JKRHeap* heap, u32 stackSize, s32 messageCount, s32 priority) {
    fn_8007E6F4(self);
    *(void**)self = lbl_80498FA8;
    fn_80086E2C(&self->mThreadListLink, self);
    self->mLoadInfo.clear();
    self->mLoadInfo.mValid = FALSE;
    self->mLoadInfo.mThreadId = 0;

    if (heap == 0) {
        heap = lbl_8053A8AC;
    }
    fn_800857BC(self, heap, stackSize, priority);
    fn_8008574C(self, self->mHeap, messageCount);
    return self;
}

/* JKRThread::JKRThread(threadRecord, messageCount) */
extern "C" JKRThread* fn_800855CC(JKRThread* self, OSThread* threadRecord, s32 messageCount) {
    fn_8007E6F4(self);
    *(void**)self = lbl_80498FA8;
    fn_80086E2C(&self->mThreadListLink, self);
    self->mLoadInfo.clear();
    self->mLoadInfo.mValid = FALSE;
    self->mLoadInfo.mThreadId = 0;

    self->mHeap = 0;
    self->mThreadRecord = threadRecord;
    self->mStackSize = (u32)threadRecord->stackEnd - (u32)threadRecord->stackBase;
    self->mStackMemory = threadRecord->stackBase;
    fn_8008574C(self, lbl_8053A8A8, messageCount);
    return self;
}

/* JKRThread::~JKRThread */
extern "C" JKRThread* fn_80085674(JKRThread* self, s16 flag) {
    if (self != 0) {
        *(void**)self = lbl_80498FA8;
        fn_80087298(&lbl_8052E850, &self->mThreadListLink);
        if (self->mHeap != 0) {
            if (!fn_80045220(self->mThreadRecord)) {
                fn_80045CA4(self->mThreadRecord);
                OSCancelThread(self->mThreadRecord);
            }
            fn_800838F4(self->mStackMemory, self->mHeap);
            fn_800838F4(self->mThreadRecord, self->mHeap);
        }
        fn_800838F4(self->mMessages, 0);
        if (&self->mThreadListLink != 0) {
            fn_80086E44(&self->mThreadListLink, 0);
        }
        fn_8007E75C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* JKRThread::setCommon_mesgQueue */
extern "C" void fn_8008574C(JKRThread* self, JKRHeap* heap, s32 messageCount) {
    self->mMessageCount = messageCount;
    self->mMessages = (OSMessage*)fn_80083868(self->mMessageCount * sizeof(OSMessage), 0, heap);
    fn_80042EBC(&self->mMessageQueue, self->mMessages, self->mMessageCount);
    fn_80086F58(&lbl_8052E850, &self->mThreadListLink);
    self->mCurrentHeap = 0;
    self->mCurrentHeapError = 0;
}

/* JKRThread::setCommon_heapSpecified */
extern "C" void fn_800857BC(JKRThread* self, JKRHeap* heap, u32 stackSize, s32 priority) {
    self->mHeap = heap;
    self->mStackSize = stackSize & ~0x1F;
    self->mStackMemory = fn_80083868(self->mStackSize, 0x20, self->mHeap);
    self->mThreadRecord = (OSThread*)fn_80083868(sizeof(OSThread), 0x20, self->mHeap);
    fn_8004581C(self->mThreadRecord, fn_8008584C, self, (u8*)self->mStackMemory + self->mStackSize, self->mStackSize,
                priority, 1);
}

/* JKRThread::start */
extern "C" void* fn_8008584C(void* param) {
    return ((JKRThread*)param)->run();
}

#pragma cplusplus reset

s32 fn_80085878(void) {
    return 0;
}

#pragma cplusplus on

/* JKRThreadSwitch::enter */
extern "C" JKRThread* fn_80085880(void* self, JKRThread* thread, s32 threadId) {
    if (thread == 0) {
        return 0;
    }

    JKRThread* found = JKRThread_searchThread(thread->mThreadRecord);
    if (found != 0) {
        thread = found;
    }

    thread->mLoadInfo.clear();
    thread->mLoadInfo.mValid = TRUE;
    thread->mLoadInfo.mThreadId = threadId;
    return thread;
}
#pragma cplusplus reset

