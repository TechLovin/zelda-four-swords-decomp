/* Functions from 0x80081400 to 0x800834A4, found by decomp-toolkit. */
#include "common.h"

#pragma use_lmw_stmw on

typedef struct HeapState {
    /* 0x0 */ u32 mUsedSize;
    /* 0x4 */ u32 mCheckCode;
    /* 0x8 */ u8 unk_0x8[0xC];
    /* 0x14 */ u32 mId;
} HeapState;

typedef struct JKRArchive JKRArchive;

/* JKRArchive::SDirEntry */
typedef struct SDirEntry {
    /* 0x0 */ u8 mFlags;
    /* 0x2 */ u16 mId;
    /* 0x4 */ const char* mName;
} SDirEntry;

/* JKRArcFinder; the first 0x14 bytes are its base class, JKRFileFinder */
typedef struct JKRArcFinder {
    /* 0x00 */ const char* mEntryName;
    /* 0x04 */ s32 mEntryFileIndex;
    /* 0x08 */ u16 mEntryId;
    /* 0x0A */ u16 mEntryTypeFlags;
    /* 0x0C */ void* vtable;
    /* 0x10 */ u8 mIsAvailable;
    /* 0x11 */ u8 mIsFileOrDirectory;
    /* 0x14 */ JKRArchive* mArchive;
    /* 0x18 */ s32 mStartIndex;
    /* 0x1C */ s32 mEndIndex;
    /* 0x20 */ s32 mNextIndex;
} JKRArcFinder;

/* The original is C++: findNextFile is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on
class JKRFileFinderBase {
public:
    /* 0x00 */ u8 unk_0x0[0xC];

    /* 0x08 */ virtual ~JKRFileFinderBase();
    /* 0x0C */ virtual bool findNextFile();
};
#pragma cplusplus reset

u8 fn_8007CC20(JKRArchive* self, SDirEntry* entry, u32 index); /* JKRArchive::getDirEntry */

extern void* lbl_80498E38[4]; /* JKRFileFinder vtable */
extern void* lbl_80498E48[4]; /* JKRArcFinder vtable */

#pragma cplusplus on
struct JKRHeap {
    /* 0x08 */ virtual ~JKRHeap();
    /* 0x0C */ virtual void callAllDisposer();
    /* 0x10 */ virtual u32 getHeapType();
    /* 0x14 */ virtual bool check();
    /* 0x18 */ virtual bool dump_sort();
    /* 0x1C */ virtual bool dump();
};

#pragma cplusplus reset

typedef struct JKRHeap JKRHeap;
typedef struct JKRHeapTree JKRHeapTree;

/* JSUTree<JKRHeap>: a JSUPtrList followed by a JSUPtrLink */
struct JKRHeapTree {
    /* 0x00 */ void* mHead;
    /* 0x04 */ void* mTail;
    /* 0x08 */ u32 mLength;
    /* 0x0C */ JKRHeap* mObject;
    /* 0x10 */ JKRHeapTree* mList;
    /* 0x14 */ void* mPrev;
    /* 0x18 */ void* mNext;
};

/* JKRExpHeap::CMemBlock */
typedef struct CMemBlock CMemBlock;
struct CMemBlock {
    /* 0x0 */ u16 mMagic;
    /* 0x2 */ u8 mFlags;
    /* 0x3 */ u8 mGroupId;
    /* 0x4 */ u32 mSize;
    /* 0x8 */ CMemBlock* mPrev;
    /* 0xC */ CMemBlock* mNext;
};

typedef struct JKRExpHeap JKRExpHeap;

typedef struct JKRExpHeapVtbl {
    /* 0x0 */ void* rtti;
    /* 0x4 */ void* unk_0x4;
    /* 0x8 */ JKRExpHeap* (*dtor)(JKRExpHeap* self, s16 shouldDelete);
} JKRExpHeapVtbl;

struct JKRExpHeap {
    /* 0x00 */ JKRExpHeapVtbl* vtable;
    /* 0x04 */ u8 unk_0x4[0x18 - 0x4];
    /* 0x18 */ u8 mMutex[0x18]; /* OSMutex */
    /* 0x30 */ u8* mStart;
    /* 0x34 */ u8* mEnd;
    /* 0x38 */ u32 mSize;
    /* 0x3C */ u8 unk_0x3C[0x4];
    /* 0x40 */ JKRHeapTree mChildTree;
    /* 0x5C */ u8 unk_0x5C[0xC];
    /* 0x68 */ u8 mErrorFlag;
    /* 0x69 */ u8 unk_0x69[0x3];
    /* 0x6C */ u8 mAllocMode;
    /* 0x6D */ u8 mCurrentGroupId;
    /* 0x6E */ u8 unk_0x6E;
    /* 0x70 */ void* unk_0x70;
    /* 0x74 */ u32 unk_0x74;
    /* 0x78 */ CMemBlock* mHead;
    /* 0x7C */ CMemBlock* mTail;
    /* 0x80 */ CMemBlock* mHeadUsedList;
    /* 0x84 */ CMemBlock* mTailUsedList;
    /* 0x88 */ u8 unk_0x88[0x8];
}; /* size = 0x90 */

extern JKRExpHeapVtbl lbl_80498DD8; /* JKRExpHeap vtable */
extern JKRHeap* lbl_8053A8B0;       /* sRootHeap */

void dtor_80084580(void* ptr); /* operator delete */
JKRExpHeap* fn_8008163C(JKRExpHeap* self, void* data, u32 size, JKRHeap* parent, u8 errorFlag);
void fn_80082CD4(CMemBlock* self, CMemBlock* prev, CMemBlock* next, u32 size, u8 groupId, u8 flags);
void* fn_8008353C(void* self, void* data, u32 size, JKRHeap* parent, u8 errorFlag); /* JKRHeap::JKRHeap */
void* fn_80083660(void* self, s16 shouldDelete);                                    /* JKRHeap::~JKRHeap */
void* fn_80083868(u32 size, int alignment, JKRHeap* heap);                          /* JKRHeap::alloc */
void fn_800838F4(void* ptr, JKRHeap* heap);                                         /* JKRHeap::free */
s32 fn_80083AD0(JKRHeap* heap, int alignment); /* JKRHeap::getMaxAllocatableSize */
void fn_8008425C(void* self);                  /* JKRHeap::dispose */
BOOL fn_80083774(char** memory, u32* size, int maxHeaps); /* JKRHeap::initArena */
void* fn_80086EDC(void* self, s16 flag);                  /* JSUPtrList::~JSUPtrList */

void fn_8008232C(JKRExpHeap* self, CMemBlock* block);                                   /* JKRExpHeap::appendUsedList */
void fn_800823C8(JKRExpHeap* self, CMemBlock* block, CMemBlock* prev, CMemBlock* next); /* JKRExpHeap::setFreeBlock */
void fn_80082414(JKRExpHeap* self, CMemBlock* block);                                   /* JKRExpHeap::removeFreeBlock */
/* JKRExpHeap::CMemBlock::allocFore */
CMemBlock* fn_80082CF4(CMemBlock* self, u32 size, u8 groupId1, u8 flags1, u8 groupId2, u8 flags2);
/* JKRExpHeap::CMemBlock::allocBack */
CMemBlock* fn_80082D38(CMemBlock* self, u32 size, u8 groupId1, u8 flags1, u8 groupId2, u8 flags2);

void fn_80043568(void* mutex);                            /* OSLockMutex */
void fn_80043644(void* mutex);                            /* OSUnlockMutex */
s32 fn_80083A68(JKRHeap* heap);                           /* JKRHeap::getTotalFreeSize */
void fn_80082448(JKRExpHeap* self, CMemBlock* block);     /* JKRExpHeap::recycleFreeBlock */
void fn_8008262C(JKRExpHeap* self, CMemBlock* block);     /* JKRExpHeap::joinTwoBlocks */

/* JKRExpHeap.cpp's strings */
extern const char lbl_8045E300[] = ":::cannot alloc memory (0x%x byte).\n";
extern const char lbl_8045E328[] = "JKRExpHeap.cpp";
extern const char lbl_8045E338[] = "bad appendUsedList\n";
extern const char lbl_8045E34C[] = ":::Heap may be broken. (block = %x)";
extern const char lbl_8045E370[] = "Bad Block\n";
extern const char lbl_8045E37C[] = ":::addr %08x: bad heap signature. (%c%c)\n";
extern const char lbl_8045E3A8[] = ":::addr %08x: bad next pointer (%08x)\nabort\n";
extern const char lbl_8045E3D8[] = ":::addr %08x: bad previous pointer (%08x)\n";
extern const char lbl_8045E404[] = ":::addr %08x: bad used list(REV) (%08x)\n";
extern const char lbl_8045E430[] = ":::addr %08x: bad block size (%08x)\n";
extern const char lbl_8045E458[] = ":::bad total memory block size (%08X, %08X)\n";
extern const char lbl_8045E488[] = ":::there is some error in this heap!\n";
extern const char lbl_8045E4B0[] = " attr  address:   size    gid aln   prev_ptr next_ptr\n";
extern const char lbl_8045E4E8[] = "(Used Blocks)\n";
extern const char lbl_8045E4F8[] = "xxxxx %08x: --------  --- ---  (-------- --------)\nabort\n";
extern const char lbl_8045E534[] = "%s %08x: %08x  %3d %3d  (%08x %08x)\n";
extern const char lbl_8045E55C[] = "(Free Blocks)\n";
extern const char lbl_8045E56C[] = "%d / %d bytes (%6.2f%%) used (U:%d F:%d)\n";
extern const char lbl_8053B70C[7]; /* " NONE\n" */
extern const char lbl_8053B714[6]; /* " temp" */
extern const char lbl_8053B71C[6]; /* "alloc" */
extern const char lbl_8053B724[6]; /* " free" */
void fn_80088FA8(const char* format, ...); /* JUTReportConsole_f */
void fn_80089084(const char* message);     /* JUTReportConsole */
extern const char lbl_8053B708[3];                                     /* "%s" */
void fn_8008A324(const char* file, int line, const char* format, ...); /* JUTException::panic_f */

typedef struct JSUPtrLink JSUPtrLink;
struct JSUPtrLink {
    /* 0x0 */ void* mObject;
    /* 0x4 */ void* mList;
    /* 0x8 */ JSUPtrLink* mPrev;
    /* 0xC */ JSUPtrLink* mNext;
};

typedef struct JSUPtrList {
    /* 0x0 */ JSUPtrLink* mHead;
    /* 0x4 */ JSUPtrLink* mTail;
    /* 0x8 */ u32 mLength;
} JSUPtrList;

/* JKRFileLoader's virtual functions, for calls through the vtable. */
#pragma cplusplus on
class JKRFileLoaderBase {
public:
    /* 0x08 */ virtual ~JKRFileLoaderBase();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getTypeResource(u32 type, const char* name);
};
#pragma cplusplus reset

typedef struct JKRFileLoader {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x4[0x14]; /* rest of JKRDisposer */
    /* 0x18 */ JSUPtrLink mFileLoaderLink;
    /* 0x28 */ const char* mVolumeName;
    /* 0x2C */ u32 mVolumeType;
    /* 0x30 */ u8 mIsMounted;
    /* 0x34 */ u32 mMountCount;
} JKRFileLoader;

extern u8 lbl_80498E58[];            /* JKRFileLoader's vtable */
extern JSUPtrList lbl_8052E844;      /* sVolumeList */
extern JKRFileLoader* lbl_8053A8A0;  /* sCurrentVolume */

void* fn_8007E75C(void* self, s16 flag);                    /* JKRDisposer::~JKRDisposer */
void* fn_80086E44(JSUPtrLink* self, s16 flag);              /* JSUPtrLink::~JSUPtrLink */
JKRFileLoader* fn_80083338(const char** path);              /* JKRFileLoader::findVolume */

void* fn_8007E6F4(void* self);                           /* JKRDisposer::JKRDisposer */
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object); /* JSUPtrLink::JSUPtrLink */
s32 fn_8006D828(const char* a, const char* b);           /* strcmp */
char* fn_8006D9C0(char* dst, const char* src);           /* strcpy */
/* JKRFileLoader::fetchVolumeName */
const char* fn_800833C4(char* buffer, s32 bufferSize, const char* path);

extern u8 lbl_80497DF0[];          /* MSL's lower case map */
extern char lbl_80539D78[2];       /* rootPath: "/" */
extern const char lbl_8053B738[2]; /* "/" */

/* MSL's tolower */
static inline int tolower(int c) {
    return c == -1 ? -1 : lbl_80497DF0[(u8)c];
}

/* JKRExpHeap::getUsedSize */
static inline s32 JKRExpHeap_getUsedSize(JKRExpHeap* self, u8 groupId) {
    CMemBlock* block;
    u32 size;

    fn_80043568(self->mMutex);
    size = 0;
    for (block = self->mHeadUsedList; block != NULL; block = block->mNext) {
        if (block->mGroupId == groupId) {
            size += block->mSize + sizeof(CMemBlock);
        }
    }
    fn_80043644(self->mMutex);
    return size;
}

/* JKRExpHeap::removeUsedBlock */
static inline void JKRExpHeap_removeUsedBlock(JKRExpHeap* self, CMemBlock* block) {
    CMemBlock* prev = block->mPrev;
    CMemBlock* next = block->mNext;

    if (prev == NULL) {
        self->mHeadUsedList = next;
    } else {
        prev->mNext = next;
    }
    if (next == NULL) {
        self->mTailUsedList = prev;
    } else {
        next->mPrev = prev;
    }
}

static inline u8 JSUHiByte(u16 value) {
    return value >> 8;
}

static inline u8 JSULoByte(u16 value) {
    return value & 0xFF;
}

static inline void* JKRAllocFromHeap(JKRHeap* heap, u32 size, int alignment) {
    return fn_80083868(size, alignment, heap);
}

/* JSUList destructor */
void* fn_80081400(void* self, s16 flag) {
    if (self != NULL) {
        fn_80086EDC(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* JKRExpHeap::createRoot */
JKRExpHeap* fn_80081454(int maxHeaps, u8 errorFlag) {
    JKRExpHeap* heap = NULL;

    if (lbl_8053A8B0 == NULL) {
        char* memory;
        u32 memorySize;
        u8* start;
        u32 alignedSize;
        JKRExpHeap* rootHeap;

        fn_80083774(&memory, &memorySize, maxHeaps);
        start = (u8*)memory + sizeof(JKRExpHeap);
        alignedSize = memorySize - sizeof(JKRExpHeap);
        rootHeap = (JKRExpHeap*)memory;
        if (rootHeap != NULL) {
            rootHeap = fn_8008163C(rootHeap, start, alignedSize, NULL, errorFlag);
        }
        heap = rootHeap;
        lbl_8053A8B0 = (JKRHeap*)rootHeap;
    }
    heap->unk_0x6E = TRUE;
    return heap;
}

#pragma cplusplus on
extern "C" JKRExpHeap* fn_800814D4(u32 size, JKRHeap* parent, u8 errorFlag) {
    JKRExpHeap* heap;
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
    if (alignedSize < sizeof(JKRExpHeap) + sizeof(CMemBlock)) {
        return 0;
    }
    memory = (u8*)JKRAllocFromHeap(parent, alignedSize, 0x10);
    data = memory + sizeof(JKRExpHeap);
    if (memory == 0) {
        return 0;
    }
    heap = (JKRExpHeap*)memory;
    if (heap != 0) {
        heap = fn_8008163C(heap, data, alignedSize - sizeof(JKRExpHeap), parent, errorFlag);
    }
    if (heap == 0) {
        fn_800838F4(memory, 0);
        return 0;
    }
    heap->unk_0x6E = false;
    return heap;
}
#pragma cplusplus reset

/* JKRExpHeap::do_destroy() */
#pragma cplusplus on
extern "C" void fn_800815B8(JKRExpHeap* self) {
    if (!self->unk_0x6E) {
        JKRHeap* parent = self->mChildTree.mList->mObject;
        if (parent != 0) {
            ((JKRHeap*)self)->~JKRHeap();
            fn_800838F4(self, parent);
        }
    } else {
        ((JKRHeap*)self)->~JKRHeap();
    }
}
#pragma cplusplus reset

JKRExpHeap* fn_8008163C(JKRExpHeap* self, void* data, u32 size, JKRHeap* parent, u8 errorFlag) {
    fn_8008353C(self, data, size, parent, errorFlag);
    self->vtable = &lbl_80498DD8;
    self->mAllocMode = 0;
    self->mCurrentGroupId = 0xFF;
    self->mHead = (CMemBlock*)data;
    self->mTail = self->mHead;
    fn_80082CD4(self->mHead, NULL, NULL, size - sizeof(CMemBlock), 0, 0);
    self->mHeadUsedList = NULL;
    self->mTailUsedList = NULL;
    return self;
}

JKRExpHeap* fn_800816D4(JKRExpHeap* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = &lbl_80498DD8;
        fn_8008425C(self);
        fn_80083660(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern const char lbl_8045E300[];
extern void (*lbl_8053A8B4)(void* heap, u32 size, int alignment); /* mErrorHandler */
void fn_800890B0(const char* fmt, ...);                           /* JUTWarningConsole_f */
void* fn_80081858(JKRExpHeap* self, u32 size, int alignment);     /* JKRExpHeap::allocFromHead(size, alignment) */
void* fn_80081AAC(JKRExpHeap* self, u32 size);                    /* JKRExpHeap::allocFromHead(size) */
void* fn_80081B90(JKRExpHeap* self, u32 size, int alignment);     /* JKRExpHeap::allocFromTail(size, alignment) */
void* fn_80081CE8(JKRExpHeap* self, u32 size);                    /* JKRExpHeap::allocFromTail(size) */
void* fn_8008173C(JKRExpHeap* self, u32 size, int alignment) {
    void* ptr;

    fn_80043568(self->mMutex);
    if (size < 4) {
        size = 4;
    }
    if (alignment >= 0) {
        if (alignment <= 4) {
            ptr = fn_80081AAC(self, size);
        } else {
            ptr = fn_80081858(self, size, alignment);
        }
    } else {
        if (-alignment <= 4) {
            ptr = fn_80081CE8(self, size);
        } else {
            ptr = fn_80081B90(self, size, -alignment);
        }
    }
    if (ptr == NULL) {
        fn_800890B0(lbl_8045E300, size);
        if (self->mErrorFlag == TRUE && lbl_8053A8B4 != NULL) {
            lbl_8053A8B4(self, size, alignment);
        }
    }
    fn_80043644(self->mMutex);
    return ptr;
}

extern u32 lbl_8053A888;        /* DBfoundSize */
extern u32 lbl_8053A88C;        /* DBfoundOffset */
extern CMemBlock* lbl_8053A890; /* DBfoundBlock */
extern CMemBlock* lbl_8053A894; /* DBnewFreeBlock */
extern CMemBlock* lbl_8053A898; /* DBnewUsedBlock */
void* fn_80081858(JKRExpHeap* self, u32 size, int alignment) {
    u32 offset;
    u32 foundSize = 0xFFFFFFFF;
    u32 foundOffset = 0;
    CMemBlock* foundBlock = NULL;
    CMemBlock* newFreeBlock;
    CMemBlock* newUsedBlock;
    CMemBlock* block;

    size = (size + 3) & ~3;
    for (block = self->mHead; block != NULL; block = block->mNext) {
        offset = ((alignment - 1 + (u32)(block + 1)) & ~(alignment - 1)) - (u32)(block + 1);
        if (block->mSize < size + offset) {
            continue;
        }
        if (foundSize <= block->mSize) {
            continue;
        }
        foundSize = block->mSize;
        foundBlock = block;
        foundOffset = offset;
        if (self->mAllocMode != 0) {
            break;
        }
        if (foundSize == size) {
            break;
        }
    }

    lbl_8053A888 = foundSize;
    lbl_8053A88C = foundOffset;
    lbl_8053A890 = foundBlock;

    if (foundBlock != NULL) {
        if (foundOffset >= sizeof(CMemBlock)) {
            CMemBlock* prev = foundBlock->mPrev;
            CMemBlock* next = foundBlock->mNext;

            newUsedBlock = fn_80082CF4(foundBlock, foundOffset - sizeof(CMemBlock), 0, 0, 0, 0);
            if (newUsedBlock != NULL) {
                newFreeBlock = fn_80082CF4(newUsedBlock, size, self->mCurrentGroupId, 0, 0, 0);
            } else {
                newFreeBlock = NULL;
            }
            if (newFreeBlock != NULL) {
                fn_800823C8(self, foundBlock, prev, newFreeBlock);
            } else {
                fn_800823C8(self, foundBlock, prev, next);
            }
            if (newFreeBlock != NULL) {
                fn_800823C8(self, newFreeBlock, foundBlock, next);
            }
            fn_8008232C(self, newUsedBlock);
            lbl_8053A894 = newFreeBlock;
            lbl_8053A898 = newUsedBlock;
            return newUsedBlock + 1;
        }
        if (foundOffset != 0) {
            CMemBlock* prev = foundBlock->mPrev;
            CMemBlock* next = foundBlock->mNext;

            fn_80082414(self, foundBlock);
            newUsedBlock = (CMemBlock*)((u8*)foundBlock + foundOffset);
            newUsedBlock->mSize = foundBlock->mSize - foundOffset;
            newFreeBlock = fn_80082CF4(newUsedBlock, size, self->mCurrentGroupId, foundOffset, 0, 0);
            if (newFreeBlock != NULL) {
                fn_800823C8(self, newFreeBlock, prev, next);
            }
            fn_8008232C(self, newUsedBlock);
            return newUsedBlock + 1;
        } else {
            CMemBlock* prev = foundBlock->mPrev;
            CMemBlock* next = foundBlock->mNext;

            newFreeBlock = fn_80082CF4(foundBlock, size, self->mCurrentGroupId, 0, 0, 0);
            fn_80082414(self, foundBlock);
            if (newFreeBlock != NULL) {
                fn_800823C8(self, newFreeBlock, prev, next);
            }
            fn_8008232C(self, foundBlock);
            return foundBlock + 1;
        }
    }
    return NULL;
}

/* JKRExpHeap::allocFromHead(size) */
void* fn_80081AAC(JKRExpHeap* self, u32 size) {
    u32 foundSize = 0xFFFFFFFF;
    CMemBlock* foundBlock = NULL;
    CMemBlock* block;

    size = (size + 3) & ~3;
    for (block = self->mHead; block != NULL; block = block->mNext) {
        if (block->mSize < size) {
            continue;
        }
        if (foundSize <= block->mSize) {
            continue;
        }
        foundSize = block->mSize;
        foundBlock = block;
        if (self->mAllocMode != 0) {
            break;
        }
        if (foundSize == size) {
            break;
        }
    }

    if (foundBlock != NULL) {
        CMemBlock* newBlock = fn_80082CF4(foundBlock, size, self->mCurrentGroupId, 0, 0, 0);

        if (newBlock != NULL) {
            fn_800823C8(self, newBlock, foundBlock->mPrev, foundBlock->mNext);
        } else {
            fn_80082414(self, foundBlock);
        }
        fn_8008232C(self, foundBlock);
        return foundBlock + 1;
    }
    return NULL;
}

#pragma use_lmw_stmw on
void* fn_80081B90(JKRExpHeap* self, u32 size, int alignment) {
    u32 offset = 0;
    CMemBlock* foundBlock = NULL;
    CMemBlock* newBlock = NULL;
    u32 usedSize;
    u32 start;
    CMemBlock* block;

    for (block = self->mTail; block != NULL; block = block->mPrev) {
        start = ((u32)(block + 1) + block->mSize - size) & ~(alignment - 1);
        usedSize = (u32)(block + 1) + block->mSize - start;
        if (block->mSize >= usedSize) {
            foundBlock = block;
            offset = block->mSize - usedSize;
            newBlock = (CMemBlock*)start - 1;
            break;
        }
    }

    if (foundBlock != NULL) {
        if (offset >= sizeof(CMemBlock)) {
            fn_80082CD4(newBlock, NULL, NULL, usedSize, self->mCurrentGroupId, 0x80);
            foundBlock->mSize = foundBlock->mSize - usedSize - sizeof(CMemBlock);
            fn_8008232C(self, newBlock);
            return newBlock + 1;
        }
        if (offset != 0) {
            fn_80082414(self, foundBlock);
            fn_80082CD4(newBlock, NULL, NULL, usedSize, self->mCurrentGroupId, offset | 0x80);
            fn_8008232C(self, newBlock);
            return newBlock + 1;
        }
        fn_80082414(self, foundBlock);
        fn_80082CD4(newBlock, NULL, NULL, usedSize, self->mCurrentGroupId, 0x80);
        fn_8008232C(self, newBlock);
        return newBlock + 1;
    }
    return NULL;
}
#pragma use_lmw_stmw reset
/* JKRExpHeap::allocFromTail(size) */
void* fn_80081CE8(JKRExpHeap* self, u32 size) {
    CMemBlock* foundBlock = NULL;
    CMemBlock* block;
    CMemBlock* usedBlock;
    CMemBlock* freeBlock;

    size = (size + 3) & ~3;
    for (block = self->mTail; block != NULL; block = block->mPrev) {
        if (block->mSize >= size) {
            foundBlock = block;
            break;
        }
    }

    if (foundBlock != NULL) {
        usedBlock = fn_80082D38(foundBlock, size, 0, 0, self->mCurrentGroupId, 0);
        if (usedBlock != NULL) {
            freeBlock = foundBlock;
        } else {
            fn_80082414(self, foundBlock);
            usedBlock = foundBlock;
            freeBlock = NULL;
        }
        if (freeBlock != NULL) {
            fn_800823C8(self, freeBlock, foundBlock->mPrev, foundBlock->mNext);
        }
        fn_8008232C(self, usedBlock);
        return usedBlock + 1;
    }
    return NULL;
}

void fn_80083968(void* self);                       /* JKRHeap::callAllDisposer */
s32 fn_80084110(JKRExpHeap* self, void* ptr, u32 size); /* JKRHeap::dispose(ptr, size) */
int fn_80082D90(CMemBlock* self, JKRExpHeap* heap); /* JKRExpHeap::CMemBlock::free */
CMemBlock* fn_80082DF0(void* ptr);                  /* JKRExpHeap::CMemBlock::getHeapBlock */
void fn_80081DC8(JKRExpHeap* self, void* ptr) {
    fn_80043568(self->mMutex);
    if (self->mStart <= (u8*)ptr && (u8*)ptr <= self->mEnd) {
        CMemBlock* block = fn_80082DF0(ptr);
        if (block != NULL) {
            fn_80082D90(block, self);
        }
    }
    fn_80043644(self->mMutex);
}

void fn_80081E3C(JKRExpHeap* self) {
    fn_80043568(self->mMutex);
    fn_80083968(self);
    self->mHead = (CMemBlock*)self->mStart;
    self->mTail = self->mHead;
    fn_80082CD4(self->mHead, NULL, NULL, self->mSize - sizeof(CMemBlock), 0, 0);
    self->mHeadUsedList = NULL;
    self->mTailUsedList = NULL;
    fn_80043644(self->mMutex);
}

void fn_80081EB8(JKRExpHeap* self) {
    CMemBlock* block;
    CMemBlock* next;

    fn_80043568(self->mMutex);
    for (block = self->mHeadUsedList; block != NULL;) {
        if (block->mFlags & 0x80) {
            fn_80084110(self, block + 1, block->mSize);
            next = block->mNext;
            fn_80082D90(block, self);
            block = next;
        } else {
            block = block->mNext;
        }
    }
    fn_80043644(self->mMutex);
}

void fn_80081F48(void) {

}

u8 fn_80081F4C(JKRExpHeap* self, u8 groupId) {
    u8 prevGroupId;

    fn_80043568(self->mMutex);
    prevGroupId = self->mCurrentGroupId;
    self->mCurrentGroupId = groupId;
    fn_80043644(self->mMutex);
    return prevGroupId;
}

s32 fn_80081FA4(JKRExpHeap* self, void* ptr, u32 size) {
    CMemBlock* block;

    fn_80043568(self->mMutex);
    block = fn_80082DF0(ptr);
    if (block == NULL || (u8*)ptr < self->mStart || self->mEnd < (u8*)ptr) {
        fn_80043644(self->mMutex);
        return -1;
    }
    size = (size + 3) & ~3;
    if (size == block->mSize) {
        fn_80043644(self->mMutex);
        return size;
    }
    if (size > block->mSize) {
        CMemBlock* foundBlock = NULL;
        CMemBlock* freeBlock;

        for (freeBlock = self->mHead; freeBlock != NULL; freeBlock = freeBlock->mNext) {
            if (freeBlock == (CMemBlock*)((u32)(block + 1) + block->mSize)) {
                foundBlock = freeBlock;
                break;
            }
        }
        if (foundBlock == NULL) {
            fn_80043644(self->mMutex);
            return -1;
        }
        if (size > block->mSize + sizeof(CMemBlock) + foundBlock->mSize) {
            fn_80043644(self->mMutex);
            return -1;
        }
        fn_80082414(self, foundBlock);
        block->mSize += foundBlock->mSize + sizeof(CMemBlock);
        if (block->mSize - size > sizeof(CMemBlock)) {
            CMemBlock* newBlock = fn_80082CF4(block, size, block->mGroupId, block->mFlags, 0, 0);
            if (newBlock != NULL) {
                fn_80082448(self, newBlock);
            }
        }
    } else {
        if (block->mSize - size > sizeof(CMemBlock)) {
            CMemBlock* newBlock = fn_80082CF4(block, size, block->mGroupId, block->mFlags, 0, 0);
            if (newBlock != NULL) {
                fn_80082448(self, newBlock);
            }
        }
    }
    fn_80043644(self->mMutex);
    return block->mSize;
}

CMemBlock* fn_80082DF0(void* ptr); /* JKRExpHeap::CMemBlock::getHeapBlock */
s32 fn_80082160(JKRExpHeap* self, void* ptr) {
    CMemBlock* block;

    fn_80043568(self->mMutex);
    block = fn_80082DF0(ptr);
    if (block == NULL || (u8*)ptr < self->mStart || self->mEnd < (u8*)ptr) {
        fn_80043644(self->mMutex);
        return -1;
    }
    fn_80043644(self->mMutex);
    return block->mSize;
}

s32 fn_800821E8(JKRExpHeap* self) {
    s32 size;
    CMemBlock* block;

    fn_80043568(self->mMutex);
    size = 0;
    for (block = self->mHead; block != NULL; block = block->mNext) {
        if (size < (s32)block->mSize) {
            size = block->mSize;
        }
    }
    fn_80043644(self->mMutex);
    return size;
}

CMemBlock* fn_80082254(JKRExpHeap* self) {
    s32 maxSize;
    CMemBlock* maxBlock;
    CMemBlock* block;

    fn_80043568(self->mMutex);
    maxSize = 0;
    maxBlock = NULL;
    for (block = self->mHead; block != NULL; block = block->mNext) {
        if (maxSize < (s32)block->mSize) {
            maxSize = block->mSize;
            maxBlock = block;
        }
    }
    fn_80043644(self->mMutex);
    return maxBlock;
}

s32 fn_800822C8(JKRExpHeap* self) {
    u32 size = 0;
    CMemBlock* block;

    fn_80043568(self->mMutex);
    for (block = self->mHead; block != NULL; block = block->mNext) {
        size += block->mSize;
    }
    fn_80043644(self->mMutex);
    return size;
}

void fn_8008232C(JKRExpHeap* self, CMemBlock* block) {
    CMemBlock* tail;

    if (block == NULL) {
        fn_8008A324(lbl_8045E328, 1568, lbl_8053B708, lbl_8045E338);
    }
    tail = self->mTailUsedList;
    block->mMagic = 'HM';
    if (tail != NULL) {
        tail->mNext = block;
        block->mPrev = tail;
    } else {
        block->mPrev = NULL;
    }
    self->mTailUsedList = block;
    if (self->mHeadUsedList == NULL) {
        self->mHeadUsedList = block;
    }
    block->mNext = NULL;
}

void fn_800823C8(JKRExpHeap* self, CMemBlock* block, CMemBlock* prev, CMemBlock* next) {
    if (prev == NULL) {
        self->mHead = block;
        block->mPrev = NULL;
    } else {
        prev->mNext = block;
        block->mPrev = prev;
    }
    if (next == NULL) {
        self->mTail = block;
        block->mNext = NULL;
    } else {
        next->mPrev = block;
        block->mNext = next;
    }
    block->mMagic = 0;
}

extern const char lbl_8045E328[]; /* "JKRExpHeap.cpp" */
extern const char lbl_8045E338[];
extern const char lbl_8053B708[3];                                    /* "%s" */
void fn_8008A324(const char* file, int line, const char* format, ...); /* JUTException::panic_f */
void fn_80082414(JKRExpHeap* self, CMemBlock* block) {
    CMemBlock* prev = block->mPrev;
    CMemBlock* next = block->mNext;

    if (prev == NULL) {
        self->mHead = next;
    } else {
        prev->mNext = next;
    }
    if (next == NULL) {
        self->mTail = prev;
    } else {
        next->mPrev = prev;
    }
}

void fn_80082448(JKRExpHeap* self, CMemBlock* block) {
    CMemBlock* newBlock = block;
    u32 size = block->mSize;
    void* blockEnd = (u8*)block + size;
    CMemBlock* freeBlock;

    block->mMagic = 0;
    if ((block->mFlags & 0x7F) != 0) {
        newBlock = (CMemBlock*)((u8*)block - (block->mFlags & 0x7F));
        size += block->mFlags & 0x7F;
        blockEnd = (u8*)newBlock + size;
        newBlock->mGroupId = 0;
        newBlock->mFlags = 0;
        newBlock->mSize = size;
    }
    if (self->mHead == NULL) {
        fn_80082CD4(newBlock, NULL, NULL, size, 0, 0);
        self->mHead = newBlock;
        self->mTail = newBlock;
        fn_800823C8(self, newBlock, NULL, NULL);
        return;
    }
    if ((void*)self->mHead >= blockEnd) {
        fn_80082CD4(newBlock, NULL, NULL, size, 0, 0);
        fn_800823C8(self, newBlock, NULL, self->mHead);
        fn_8008262C(self, newBlock);
        return;
    }
    if (self->mTail <= newBlock) {
        fn_80082CD4(newBlock, NULL, NULL, size, 0, 0);
        fn_800823C8(self, newBlock, self->mTail, NULL);
        fn_8008262C(self, newBlock->mPrev);
        return;
    }
    for (freeBlock = self->mHead; freeBlock != NULL; freeBlock = freeBlock->mNext) {
        if (freeBlock < newBlock && newBlock < freeBlock->mNext) {
            newBlock->mNext = freeBlock->mNext;
            newBlock->mPrev = freeBlock;
            freeBlock->mNext = newBlock;
            newBlock->mNext->mPrev = newBlock;
            newBlock->mGroupId = 0;
            fn_8008262C(self, newBlock);
            fn_8008262C(self, freeBlock);
            return;
        }
    }
}

extern JKRHeap* lbl_8053A8AC;           /* sCurrentHeap */
void fn_800890B0(const char* fmt, ...); /* JUTWarningConsole_f */
#pragma cplusplus on
extern "C" void fn_8008262C(JKRExpHeap* self, CMemBlock* block) {
    u32 endAddr = (u32)(block + 1) + block->mSize;
    CMemBlock* next = block->mNext;
    u32 nextAddr = (u32)next - (next->mFlags & 0x7F);

    if (endAddr > nextAddr) {
        fn_800890B0(lbl_8045E34C, block);
        lbl_8053A8AC->dump();
        fn_8008A324(lbl_8045E328, 1820, lbl_8053B708, lbl_8045E370);
    }
    if (endAddr == nextAddr) {
        block->mSize = next->mSize + sizeof(CMemBlock) + (next->mFlags & 0x7F) + block->mSize;
        fn_800823C8(self, block, block->mPrev, next->mNext);
    }
}

#pragma cplusplus reset

void fn_8008918C(const char* message); /* JUTWarningConsole */
/* JKRExpHeap::check */
#pragma cplusplus on
extern "C" bool fn_80082734(JKRExpHeap* self) {
    CMemBlock* block;
    u32 totalSize;
    bool ok;

    fn_80043568(self->mMutex);
    totalSize = 0;
    ok = true;
    for (block = self->mHeadUsedList; block != 0; block = block->mNext) {
        if (block->mMagic != 'HM') {
            ok = false;
            fn_800890B0(lbl_8045E37C, block, JSUHiByte(block->mMagic), JSULoByte(block->mMagic));
        }
        if (block->mNext != 0) {
            if (block->mNext->mMagic != 'HM') {
                ok = false;
                fn_800890B0(lbl_8045E3A8, block, block->mNext);
                break;
            }
            if (block->mNext->mPrev != block) {
                ok = false;
                fn_800890B0(lbl_8045E3D8, block->mNext, block->mNext->mPrev);
            }
        } else if (self->mTailUsedList != block) {
            ok = false;
            fn_800890B0(lbl_8045E404, block, self->mTailUsedList);
        }
        totalSize += block->mSize + sizeof(CMemBlock) + (block->mFlags & 0x7F);
    }
    for (block = self->mHead; block != 0; block = block->mNext) {
        totalSize += block->mSize + sizeof(CMemBlock);
        if (block->mNext != 0) {
            if (block->mNext->mPrev != block) {
                ok = false;
                fn_800890B0(lbl_8045E3D8, block->mNext, block->mNext->mPrev);
            }
            if ((u32)block + block->mSize + sizeof(CMemBlock) > (u32)block->mNext) {
                ok = false;
                fn_800890B0(lbl_8045E430, block, block->mSize);
            }
        } else if (self->mTail != block) {
            ok = false;
            fn_800890B0(lbl_8045E404, block, self->mTail);
        }
    }
    if (totalSize != self->mSize) {
        ok = false;
        fn_800890B0(lbl_8045E458, self->mSize, totalSize);
    }
    if (!ok) {
        fn_8008918C(lbl_8045E488);
    }
    fn_80043644(self->mMutex);
    return ok;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_80082914(JKRExpHeap* self) {
    fn_80043568(self->mMutex);
    bool result = ((JKRHeap*)self)->check();
    u32 usedBytes = 0;
    int usedCount = 0;
    int freeCount = 0;
    CMemBlock* block;

    fn_80089084(lbl_8045E4B0);
    fn_80089084(lbl_8045E4E8);
    if (self->mHeadUsedList == 0) {
        fn_80089084(lbl_8053B70C);
    }
    for (block = self->mHeadUsedList; block != 0; block = block->mNext) {
        if (block->mMagic != 'HM') {
            fn_80088FA8(lbl_8045E4F8, block);
            break;
        }
        int alignment = block->mFlags & 0x7F;
        void* content = block + 1;
        const char* type = (block->mFlags & 0x80) ? lbl_8053B714 : lbl_8053B71C;
        fn_80088FA8(lbl_8045E534, type, content, block->mSize, block->mGroupId, alignment, block->mPrev,
                    block->mNext);
        usedBytes += sizeof(CMemBlock) + block->mSize + (block->mFlags & 0x7F);
        usedCount++;
    }
    fn_80089084(lbl_8045E55C);
    if (self->mHead == 0) {
        fn_80089084(lbl_8053B70C);
    }
    for (block = self->mHead; block != 0; block = block->mNext) {
        fn_80088FA8(lbl_8045E534, lbl_8053B724, block + 1, block->mSize, block->mGroupId, block->mFlags & 0x7F,
                    block->mPrev, block->mNext);
        freeCount++;
    }
    fn_80088FA8(lbl_8045E56C, usedBytes, self->mSize, (f32)usedBytes / (f32)self->mSize * 100.0f, usedCount,
                freeCount);
    fn_80043644(self->mMutex);
    return result;
}

#pragma cplusplus on
extern "C" bool fn_80082ADC(JKRExpHeap* self) {
    fn_80043568(self->mMutex);
    bool result = ((JKRHeap*)self)->check();
    u32 usedBytes = 0;
    u32 usedCount = 0;
    u32 freeCount = 0;

    fn_80089084(lbl_8045E4B0);
    fn_80089084(lbl_8045E4E8);
    if (self->mHeadUsedList == 0) {
        fn_80089084(lbl_8053B70C);
    } else {
        CMemBlock* prevBlock = 0;
        while (true) {
            /* find the next used block by address */
            CMemBlock* block = (CMemBlock*)0xFFFFFFFF;
            for (CMemBlock* iter = self->mHeadUsedList; iter != 0; iter = iter->mNext) {
                if (prevBlock < iter && iter < block) {
                    block = iter;
                }
            }
            if (block == (CMemBlock*)0xFFFFFFFF) {
                break;
            }
            if (block->mMagic != 'HM') {
                fn_80088FA8(lbl_8045E4F8, prevBlock);
                break;
            }
            int alignment = block->mFlags & 0x7F;
            void* content = block + 1;
            const char* type = (block->mFlags & 0x80) ? lbl_8053B714 : lbl_8053B71C;
            fn_80088FA8(lbl_8045E534, type, content, block->mSize, block->mGroupId, alignment, block->mPrev,
                        block->mNext);
            usedBytes += sizeof(CMemBlock) + block->mSize + (block->mFlags & 0x7F);
            usedCount++;
            prevBlock = block;
        }
    }

    fn_80089084(lbl_8045E55C);
    if (self->mHead == 0) {
        fn_80089084(lbl_8053B70C);
    }
    for (CMemBlock* block = self->mHead; block != 0; block = block->mNext) {
        fn_80088FA8(lbl_8045E534, lbl_8053B724, block + 1, block->mSize, block->mGroupId, block->mFlags & 0x7F,
                    block->mPrev, block->mNext);
        freeCount++;
    }

    fn_80088FA8(lbl_8045E56C, usedBytes, self->mSize, 100.0f * ((f32)usedBytes / (f32)self->mSize), usedCount,
                freeCount);
    fn_80043644(self->mMutex);
    return result;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

void fn_80082CD4(CMemBlock* self, CMemBlock* prev, CMemBlock* next, u32 size, u8 groupId, u8 flags) {
    self->mMagic = 'HM';
    self->mFlags = flags;
    self->mGroupId = groupId;
    self->mSize = size;
    self->mPrev = prev;
    self->mNext = next;
}

CMemBlock* fn_80082CF4(CMemBlock* self, u32 size, u8 groupId1, u8 flags1, u8 groupId2, u8 flags2) {
    CMemBlock* newBlock = NULL;

    self->mGroupId = groupId1;
    self->mFlags = flags1;
    if (self->mSize >= size + sizeof(CMemBlock)) {
        newBlock = (CMemBlock*)(size + (u32)self);
        newBlock = newBlock + 1;
        newBlock->mGroupId = groupId2;
        newBlock->mFlags = flags2;
        newBlock->mSize = self->mSize - (size + sizeof(CMemBlock));
        self->mSize = size;
    }
    return newBlock;
}

CMemBlock* fn_80082D38(CMemBlock* self, u32 size, u8 groupId1, u8 flags1, u8 groupId2, u8 flags2) {
    CMemBlock* newBlock = NULL;

    if (self->mSize >= size + sizeof(CMemBlock)) {
        newBlock = (CMemBlock*)((u8*)self + self->mSize - size);
        newBlock->mGroupId = groupId2;
        newBlock->mFlags = flags2 | 0x80;
        newBlock->mSize = size;
        self->mGroupId = groupId1;
        self->mFlags = flags1;
        self->mSize -= size + sizeof(CMemBlock);
    } else {
        self->mGroupId = groupId2;
        self->mFlags = 0x80;
    }
    return newBlock;
}

int fn_80082D90(CMemBlock* self, JKRExpHeap* heap) {
    JKRExpHeap_removeUsedBlock(heap, self);
    fn_80082448(heap, self);
    return 0;
}

CMemBlock* fn_80082DF0(void* ptr) {
    if (ptr != NULL) {
        CMemBlock* block = (CMemBlock*)ptr - 1;
        if (block->mMagic == 'HM') {
            return block;
        }
    }
    return NULL;
}

void fn_80082E0C(JKRExpHeap* self, HeapState* state, u32 id) {
    u32 checkCode;
    CMemBlock* block;

    state->mId = id;
    if (id <= 0xFF) {
        state->mUsedSize = JKRExpHeap_getUsedSize(self, id);
    } else {
        state->mUsedSize = self->mSize - fn_80083A68((JKRHeap*)self);
    }
    checkCode = 0;
    for (block = self->mHeadUsedList; block != NULL; block = block->mNext) {
        if (id <= 0xFF) {
            if (block->mGroupId == id) {
                checkCode += (u32)block * 3;
            }
        } else {
            checkCode += (u32)block * 3;
        }
    }
    state->mCheckCode = checkCode;
}

BOOL fn_80082F00(void* self, HeapState* a, HeapState* b) {
    BOOL result = TRUE;
    if (a->mCheckCode != b->mCheckCode) {
        result = FALSE;
    }
    if (a->mUsedSize != b->mUsedSize) {
        result = FALSE;
    }
    return result;
}

u32 fn_80082F30(void) {
    return 'EXPH';
}

u8 fn_80082F3C(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x6D);
}

/* JKRFileFinder::~JKRFileFinder */
void* fn_80082F44(JKRArcFinder* self, s16 flag) {
    if (self != NULL) {
        self->vtable = &lbl_80498E38;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* JKRArcFinder::JKRArcFinder */
#pragma cplusplus on
extern "C" JKRArcFinder* fn_80082F8C(JKRArcFinder* self, JKRArchive* archive, s32 startIndex, s32 numEntries) {
    self->vtable = &lbl_80498E38;
    self->mIsAvailable = false;
    self->mIsFileOrDirectory = false;
    self->vtable = &lbl_80498E48;
    self->mArchive = archive;
    self->mIsAvailable = numEntries > 0;
    self->mStartIndex = startIndex;
    self->mEndIndex = startIndex + (numEntries - 1);
    self->mNextIndex = self->mStartIndex;
    ((JKRFileFinderBase*)self)->findNextFile();
    return self;
}
#pragma cplusplus reset

/* JKRArcFinder::findNextFile */
u8 fn_80083018(JKRArcFinder* self) {
    SDirEntry entry;

    if (self->mIsAvailable) {
        self->mIsAvailable = self->mNextIndex <= self->mEndIndex;
        if (self->mIsAvailable) {
            self->mIsAvailable = fn_8007CC20(self->mArchive, &entry, self->mNextIndex);
            self->mEntryName = entry.mName;
            self->mEntryFileIndex = self->mNextIndex;
            self->mEntryId = entry.mId;
            self->mEntryTypeFlags = entry.mFlags;
            self->mIsFileOrDirectory = (self->mEntryTypeFlags >> 1) & 1;
            self->mNextIndex++;
        }
    }
    return self->mIsAvailable;
}

JKRArcFinder* fn_800830C4(JKRArcFinder* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = &lbl_80498E48;
        if (self != NULL) {
            self->vtable = &lbl_80498E38;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JKRFileLoader* fn_80083120(JKRFileLoader* self) {
    fn_8007E6F4(self);
    self->vtable = lbl_80498E58;
    fn_80086E2C(&self->mFileLoaderLink, self);
    self->mVolumeName = NULL;
    self->mVolumeType = 0;
    self->mMountCount = 0;
    return self;
}

JKRFileLoader* fn_80083178(JKRFileLoader* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_80498E58;
        if (lbl_8053A8A0 == self) {
            lbl_8053A8A0 = NULL;
        }
        if (&self->mFileLoaderLink != NULL) {
            fn_80086E44(&self->mFileLoaderLink, 0);
        }
        fn_8007E75C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" void fn_80083204(JKRFileLoader* self) {
    if (self->mMountCount != 0) {
        if (--self->mMountCount == 0) {
            delete (JKRFileLoaderBase*)self;
        }
    }
}

#pragma cplusplus on
extern "C" void* fn_80083254(const char* path) {
    JKRFileLoaderBase* volume = (JKRFileLoaderBase*)fn_80083338(&path);
    if (volume == 0) {
        return 0;
    }
    return volume->getResource(path);
}

#pragma cplusplus on
extern "C" void* fn_800832A0(const char* name, JKRFileLoaderBase* loader) {
    void* resource = 0;
    JSUPtrLink* link;

    if (loader != 0) {
        return loader->getTypeResource(0, name);
    }
    for (link = lbl_8052E844.mHead; link != 0; link = link->mNext) {
        resource = ((JKRFileLoaderBase*)link->mObject)->getTypeResource(0, name);
        if (resource != 0) {
            break;
        }
    }
    return resource;
}

JKRFileLoader* fn_80083338(const char** path) {
    char volumeName[0x101];
    JSUPtrLink* link;

    if (**path != '/') {
        return lbl_8053A8A0;
    }
    *path = fn_800833C4(volumeName, sizeof(volumeName), *path);
    for (link = lbl_8052E844.mHead; link != NULL; link = link->mNext) {
        if (fn_8006D828(volumeName, ((JKRFileLoader*)link->mObject)->mVolumeName) == 0) {
            return (JKRFileLoader*)link->mObject;
        }
    }
    return 0;
}

const char* fn_800833C4(char* buffer, s32 bufferSize, const char* path) {
    if (fn_8006D828(path, lbl_8053B738) == 0) {
        fn_8006D9C0(buffer, lbl_80539D78);
        return lbl_80539D78;
    }
    path++;
    while (*path != '\0' && *path != '/') {
        if (bufferSize > 1) {
            *buffer = tolower(*path);
            buffer++;
            bufferSize--;
        }
        path++;
    }
    *buffer = '\0';
    if (*path == '\0') {
        path = lbl_80539D78;
    }
    return path;
}

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset
