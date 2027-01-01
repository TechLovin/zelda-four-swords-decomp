/* Functions from 0x80085968 to 0x8008CAA4, found by decomp-toolkit. */
#include "common.h"
#include "stdarg.h"

#pragma use_lmw_stmw on

typedef struct HeapState {
    /* 0x0 */ u32 mUsedSize;
    /* 0x4 */ u32 mCheckCode;
    /* 0x8 */ u8 unk_0x08[0xC];
    /* 0x14 */ u32 mId;
} HeapState; // size 0x18

typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;


/* JSystem's JSupport. */
#pragma cplusplus on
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
#pragma cplusplus reset

typedef struct JSUIosBase {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 mState;
} JSUIosBase;

extern u8 lbl_804989D0[];
extern u8 lbl_80499018[]; /* JSUIosBase's vtable */
extern u8 lbl_80499028[]; /* JSURandomInputStream's vtable */
extern u8 lbl_8049904C[]; /* JSUInputStream's vtable */
extern u8 lbl_80499068[]; /* JSUMemoryInputStream's vtable */
extern u8 lbl_80499090[]; /* JSUFileInputStream's vtable */

typedef enum JSUStreamSeekFrom {
    JSUStreamSeekFrom_SET,
    JSUStreamSeekFrom_CUR,
    JSUStreamSeekFrom_END
} JSUStreamSeekFrom;

typedef struct JSUMemoryInputStream {
    /* 0x00 */ JSUIosBase base;
    /* 0x08 */ const void* mBuffer;
    /* 0x0C */ s32 mLength;
    /* 0x10 */ s32 mPosition;
} JSUMemoryInputStream; // size 0x14

#pragma cplusplus on
class JKRFile {
public:
    /* 0x08 */ virtual void unk_0x08();
    /* 0x0C */ virtual bool open(const char* path);
    /* 0x10 */ virtual void close();
    /* 0x14 */ virtual s32 readData(void* buffer, s32 length, s32 offset);
    /* 0x18 */ virtual s32 writeData(const void* buffer, s32 length, s32 offset);
    /* 0x1C */ virtual s32 getFileSize() const;

    bool isAvailable() const { return mIsAvailable; }

private:
    /* 0x04 */ u8 unk_0x04[0x14];
    /* 0x18 */ bool mIsAvailable;
};

struct JSUFileInputStream {
    /* 0x00 */ JSUIosBase base;
    /* 0x08 */ JKRFile* mFile;
    /* 0x0C */ s32 mPosition;
}; // size 0x10

/* JSystem's JGadget::binary::TParse_header_block */
class TParse_header_block {
public:
    /* 0x08 */ virtual ~TParse_header_block();
    /* 0x0C */ virtual bool parseHeader_next(const void** data, u32* blockCount, u32 flags) = 0;
    /* 0x10 */ virtual bool parseBlock_next(const void** data, u32* blockSize, u32 flags) = 0;
};
#pragma cplusplus reset

/* JSystem's JKRUnitHeap: a heap of equally sized blocks, with a bitmap of the used ones. */
typedef struct JKRUnitHeap {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x68]; /* JKRHeap */
    /* 0x6C */ u32 mUnitSize;
    /* 0x70 */ u32 mUnitCount;
    /* 0x74 */ u32 unk_0x74;
    /* 0x78 */ void* mBitmap;
    /* 0x7C */ u8* mUnits;
    /* 0x80 */ s32 mFreeSize;
    /* 0x84 */ u8 mAllocMode;
} JKRUnitHeap;

extern u8 lbl_80498FB8[]; /* JKRUnitHeap's vtable */
extern const u8 lbl_8053B770[8]; /* the bit of each unit in a byte of the bitmap */

void* fn_80083660(void* self, s16 shouldDelete); /* JKRHeap::~JKRHeap */
void fn_8008425C(void* self);                    /* JKRHeap::dispose */
s32 fn_80085F0C(JKRUnitHeap* self, s32 direction);
s32 fn_80085FF4(JKRUnitHeap* self, s32 direction, u32 count);
void* fn_8008665C(JKRUnitHeap* self, s32 index);
void fn_80086724(JKRUnitHeap* self, s32 index); /* marks the unit as used */
s32 fn_8008603C(JKRUnitHeap* self, u32 count);
s32 fn_800861C4(JKRUnitHeap* self, u32 count);
s32 fn_8008668C(JKRUnitHeap* self, void* ptr);

void* memcpy(void* dst, const void* src, u32 n);
void dtor_80084580(void* ptr);
void fn_80043568(void* mutex); /* OSLockMutex */
void fn_80043644(void* mutex); /* OSUnlockMutex */
void fn_80088FA8(const char* format, ...); /* JUTReportConsole_f */
extern const char lbl_8045E854[]; /* "%d / %d bytes (%6.2f%%) used\n" */
void fn_80086F44(JSUPtrList* self);
JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 shouldDelete); /* JSUPtrList::~JSUPtrList */
#pragma cplusplus on
struct JKRHeap;

/* JSUTree<JKRHeap> */
struct JSUHeapTree : public JSUPtrList, public JSUPtrLink {
    JKRHeap* getObject() const { return (JKRHeap*)mObject; }
    JSUHeapTree* getParent() const { return static_cast<JSUHeapTree*>(mList); }
}; // size 0x1C

class JKRDisposer {
public:
    /* 0x08 */ virtual ~JKRDisposer();

    /* 0x04 */ JKRHeap* mDisposerHeap;
    /* 0x08 */ JSUPtrLink mDisposerLink;
}; // size 0x18

struct JKRHeap : public JKRDisposer {
    /* 0x08 */ virtual ~JKRHeap();
    /* 0x0C */ virtual void callAllDisposer();
    /* 0x10 */ virtual u32 getHeapType();
    /* 0x14 */ virtual bool check();

    void lock() { fn_80043568(mMutex); }
    void unlock() { fn_80043644(mMutex); }

    /* 0x18 */ u8 mMutex[0x18]; /* OSMutex */
    /* 0x30 */ u8* mStart;
    /* 0x34 */ u8* mEnd;
    /* 0x38 */ u32 mSize;
    /* 0x3C */ u8 unk_0x3C[0x4];
    /* 0x40 */ JSUHeapTree mChildTree;
    /* 0x5C */ JSUPtrList mDisposerList;
    /* 0x68 */ u8 mErrorFlag;
    /* 0x69 */ u8 unk_0x69[0x3];
}; // size 0x6C

extern "C" {
JKRHeap* fn_8008353C(void* self, void* data, u32 size, JKRHeap* parent, bool errorFlag); /* JKRHeap::JKRHeap */
void fn_800838F4(void* ptr, JKRHeap* heap);                                             /* JKRHeap::free */
void fn_80085CB8(JKRUnitHeap* self);                                                    /* clears the bitmap */
void* fn_80083868(u32 size, int alignment, JKRHeap* heap);                              /* JKRHeap::alloc */
s32 fn_80083AD0(JKRHeap* heap, int alignment);                                          /* JKRHeap::getMaxAllocatableSize */
JKRUnitHeap* fn_80085BBC(JKRUnitHeap* self, void* bitmap, void* units, u32 unitSize, u32 unitCount, u32 size,
                         u32 alignment, JKRHeap* parent, bool errorFlag);               /* JKRUnitHeap::JKRUnitHeap */
extern JKRHeap* lbl_8053A8B0;                                                           /* sRootHeap */
}

static inline void* JKRAllocFromHeap(JKRHeap* heap, u32 size, int alignment) {
    return fn_80083868(size, alignment, heap);
}
extern "C" bool fn_80087298(JSUPtrList* self, JSUPtrLink* link); /* JSUPtrList::remove */
extern "C" bool fn_800866D4(JKRUnitHeap* self, s32 index);       /* whether the unit is used */

/* new (memory) JKRUnitHeap(...) */
static inline JKRUnitHeap* constructUnitHeap(JKRUnitHeap* heap, void* bitmap, void* units, u32 unitSize, u32 unitCount,
                                             u32 size, u32 alignment, JKRHeap* parent, bool errorFlag) {
    if (heap != 0) {
        heap = fn_80085BBC(heap, bitmap, units, unitSize, unitCount, size, alignment, parent, errorFlag);
    }
    return heap;
}

/* marks a run of units as used */
static inline void markUnits(JKRUnitHeap* self, s32 index, u32 count) {
    u8* bitmap = (u8*)self->mBitmap + index / 8;
    u32 end = index + count;

    for (; index < end; index++) {
        s32 bit = index & 7;

        if (bit == 0) {
            bitmap = (u8*)self->mBitmap + index / 8;
        }
        *bitmap |= lbl_8053B770[bit];
    }
}
#pragma cplusplus reset

JSUPtrList* fn_80085968(JSUPtrList* self, s16 shouldDelete) {
    if (self != NULL) {
        fn_80086EDC(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JSUPtrList* fn_800859BC(JSUPtrList* self, s16 shouldDelete) {
    if (self != NULL) {
        fn_80086EDC(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" JKRUnitHeap* fn_80085A10(u32 unitSize, u32 size, u32 alignment, JKRHeap* parent, bool errorFlag) {
    if (alignment == 0) {
        alignment = 4;
    }
    if (alignment > unitSize) {
        unitSize = alignment;
    }
    u32 alignedUnitSize = (alignment - 1 + unitSize) & ~(alignment - 1);
    if (parent == 0) {
        parent = lbl_8053A8B0;
    }
    if (size == 0xFFFFFFFF) {
        size = fn_80083AD0(parent, 8);
    }
    if (size < sizeof(JKRUnitHeap)) {
        return 0;
    }
    u8* memory = (u8*)JKRAllocFromHeap(parent, size, 0);
    if (memory == 0) {
        return 0;
    }
    u8* bitmap = memory + sizeof(JKRUnitHeap);
    u8* end = memory;
    u32 unitCount = ((size - sizeof(JKRUnitHeap)) * 8 / (alignedUnitSize * 8 + 1) + 7) & ~7;
    if (unitCount == 0) {
        fn_800838F4(memory, 0);
        return 0;
    }
    u8* units = bitmap + ((unitCount / 8 + 3) & ~3);
    end += size;
    units = (u8*)((alignment - 1 + (u32)units) & ~(alignment - 1));
    u32 unitsSize = end - units;
    unitCount = unitsSize / alignedUnitSize;
    JKRUnitHeap* heap = constructUnitHeap((JKRUnitHeap*)memory, bitmap, units, alignedUnitSize, unitCount, unitsSize,
                                          alignment, parent, errorFlag);
    if (heap == 0) {
        fn_800838F4(memory, 0);
    }
    return heap;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80085B5C(JKRUnitHeap* self) {
    JKRHeap* parent = ((JKRHeap*)self)->mChildTree.getParent()->getObject();

    if (parent != 0) {
        ((JKRHeap*)self)->~JKRHeap();
        fn_800838F4(self, parent);
    }
}

#pragma cplusplus on
extern "C" JKRUnitHeap* fn_80085BBC(JKRUnitHeap* self, void* bitmap, void* units, u32 unitSize, u32 unitCount, u32 size,
                                    u32 alignment, JKRHeap* parent, bool errorFlag) {
    fn_8008353C(self, units, unitSize * unitCount, parent, errorFlag);
    self->vtable = lbl_80498FB8;
    self->mUnitSize = unitSize;
    self->mUnitCount = unitCount;
    self->unk_0x74 = alignment;
    self->mBitmap = bitmap;
    self->mUnits = (u8*)units;
    self->mAllocMode = 1;
    fn_80085CB8(self);
    self->mFreeSize = self->mUnitSize * self->mUnitCount;
    return self;
}
#pragma cplusplus reset

#pragma cplusplus reset

JKRUnitHeap* fn_80085C50(JKRUnitHeap* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80498FB8;
        fn_8008425C(self);
        fn_80083660(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_80085CB8(JKRUnitHeap* self) {
    u8* bitmap = self->mBitmap;
    s32 i;

    for (i = 0; i < (s32)self->mUnitCount / 8; i++) {
        *bitmap++ = 0;
    }
    if (self->mUnitCount & 7) {
        *bitmap = 0;
        for (i = self->mUnitCount & 7; i < 8; i++) {
            *bitmap |= lbl_8053B770[i];
        }
        bitmap++;
    }
    while ((u32)bitmap & 3) {
        *bitmap++ = 0xFF;
    }
}

#pragma cplusplus on
extern "C" void* fn_80085DEC(JKRUnitHeap* self, u32 size, s32 direction) {
    if (size <= self->mUnitSize) {
        s32 index = fn_80085F0C(self, direction);
        if (index < 0) {
            return NULL;
        }
        fn_80086724(self, index);
        self->mFreeSize -= self->mUnitSize;
        return fn_8008665C(self, index);
    }
    u32 count = (size + self->mUnitSize - 1) / self->mUnitSize;
    s32 index = fn_80085FF4(self, direction, count);
    if (index < 0) {
        return NULL;
    }
    markUnits(self, index, count);
    self->mFreeSize -= self->mUnitSize * count;
    return fn_8008665C(self, index);
}
#pragma cplusplus reset
s32 fn_80085F0C(JKRUnitHeap* arg0, s32 arg1) {
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r6;
    s32 var_r8;
    s32 var_r9;
    u32 *var_r7;
    u32 *var_r7_2;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r6;
    u32 var_r8_2;

    if (arg1 >= 0) {
        var_r8_2 = 0;
        var_r7 = M2C_FIELD(arg0, u32 **, 0x78);
loop_8:
        if (var_r8_2 >= (u32) ((u32) (M2C_FIELD(arg0, s32 *, 0x70) + 0x1F) >> 5U)) {
            /* Duplicate return node #18. Try simplifying control flow for better match */
            return -1;
        }
        temp_r6 = *var_r7;
        if (temp_r6 != -1U) {
            var_r9 = 0;
            var_ctr = 0x20;
loop_4:
            if (!(temp_r6 & (0x80000000U >> var_r9))) {
                return var_r9 + (var_r8_2 << 5);
            }
            var_r9 += 1;
            var_ctr -= 1;
            if (var_ctr == 0) {
                goto block_7;
            }
            goto loop_4;
        }
block_7:
        var_r8_2 += 1;
        var_r7 += 4;
        goto loop_8;
    }
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x70) + 0x1F;
    var_r7_2 = M2C_FIELD(arg0, u32 **, 0x78) + (((temp_r5 >> 3U) & 0x1FFFFFFC) - 4);
    var_r6 = (temp_r5 >> 5U) - 1;
loop_17:
    if (var_r6 < 0) {
        return -1;
    }
    temp_r5_2 = *var_r7_2;
    if (temp_r5_2 != -1U) {
        var_r8 = 0x1F;
        var_ctr_2 = 0x20;
loop_13:
        if (!(temp_r5_2 & (0x80000000U >> var_r8))) {
            return var_r8 + (var_r6 << 5);
        }
        var_r8 -= 1;
        var_ctr_2 -= 1;
        if (var_ctr_2 == 0) {
            goto block_16;
        }
        goto loop_13;
    }
block_16:
    var_r6 -= 1;
    var_r7_2 -= 4;
    goto loop_17;
}
#pragma cplusplus reset
s32 fn_80085FF4(JKRUnitHeap* self, s32 direction, u32 count) {
    if (count == 1) {
        return fn_80085F0C(self, direction);
    }
    if (direction >= 0) {
        return fn_8008603C(self, count);
    }
    return fn_800861C4(self, count);
}

#pragma cplusplus on
extern "C" s32 fn_8008603C(JKRUnitHeap* self, u32 count) {
    bool inRun;
    s32 start;
    s32 length;
    s32 bestStart;
    s32 bestLength;
    u32* end;

    length = 0xFFFF;
    bestLength = count == 0 ? 0 : 0xFFFF;
    end = (u32*)self->mBitmap + (self->mUnitCount + 31) / 32;
    inRun = false;
    start = -1;
    bestStart = -1;

    for (u32* word = (u32*)self->mBitmap; word <= end; word++) {
        u32 used = word != end ? *word : 0xFFFFFFFF;

        if (used == 0) {
            if (!inRun) {
                length = 0;
                inRun = true;
                start = (word - (u32*)self->mBitmap) * 32;
            }
            length += 32;
        } else if (used != 0xFFFFFFFF || inRun) {
            for (s32 bit = 0; bit < 32; bit++) {
                if ((used & (0x80000000 >> bit)) == 0) {
                    if (!inRun) {
                        length = 0;
                        inRun = true;
                        start = bit + (word - (u32*)self->mBitmap) * 32;
                    }
                    length++;
                } else if (inRun) {
                    if (count == 0) {
                        if (length > bestLength) {
                            bestStart = start;
                            bestLength = length;
                        }
                    } else if (length == count) {
                        return start;
                    } else if (length > count) {
                        if (self->mAllocMode == 1) {
                            return start;
                        }
                        if (length < bestLength) {
                            bestStart = start;
                            bestLength = length;
                        }
                    }
                    inRun = false;
                }
            }
        }
    }
    return count == 0 ? bestLength : bestStart;
}
#pragma cplusplus reset

#pragma cplusplus on
/* finds a run of free units, searching from the end of the heap */
extern "C" s32 fn_800861C4(JKRUnitHeap* self, u32 count) {
    u32* end = (u32*)self->mBitmap - 1;
    bool inRun = false;
    s32 last = -1;
    s32 length = 0xFFFF;
    s32 bestLast = -1;
    s32 bestLength = 0xFFFF;

    for (u32* word = (u32*)self->mBitmap + (self->mUnitCount + 31) / 32 - 1; word >= end; word--) {
        u32 used = word != end ? *word : 0xFFFFFFFF;

        if (used == 0) {
            if (!inRun) {
                length = 0;
                inRun = true;
                last = (word - (u32*)self->mBitmap) * 32 + 31;
            }
            length += 32;
        } else if (used != 0xFFFFFFFF || inRun) {
            for (s32 bit = 31; bit >= 0; bit--) {
                if ((used & (0x80000000 >> bit)) == 0) {
                    if (!inRun) {
                        length = 0;
                        inRun = true;
                        last = bit + (word - (u32*)self->mBitmap) * 32;
                    }
                    length++;
                } else if (inRun) {
                    if (length == count) {
                        return last - length + 1;
                    }
                    if (length > count) {
                        if (self->mAllocMode == 1) {
                            return last - count + 1;
                        }
                        if (length < bestLength) {
                            bestLast = last;
                            bestLength = length;
                        }
                    }
                    inRun = false;
                }
            }
        }
    }
    if (bestLast == -1) {
        return -1;
    }
    return bestLast - count + 1;
}
#pragma cplusplus reset

void fn_800863C0(JKRUnitHeap* self, void* ptr) {
    s32 index = fn_8008668C(self, ptr);

    if (index >= 0) {
        u8* bitmap = self->mBitmap;
        s32 byte = index / 8;
        u8 used = bitmap[byte];

        bitmap[byte] = used & (lbl_8053B770[index & 7] ^ 0xFF);
        if (used != bitmap[byte]) {
            self->mFreeSize += self->mUnitSize;
        }
    }
}

void fn_80086438(JKRUnitHeap* self) {
    fn_80085CB8(self);
    self->mFreeSize = self->mUnitSize * self->mUnitCount;
}

void fn_8008657C(void) {

}

void fn_80086580(void) {

}

s32 fn_80086584(void) {
    return -1;
}

#pragma cplusplus on
extern "C" u32 fn_8008658C(JKRUnitHeap* self, void* ptr) {
    s32 index = fn_8008668C(self, ptr);

    if (fn_800866D4(self, index)) {
        return self->mUnitSize;
    }
    return 0;
}
#pragma cplusplus reset

u32 fn_800865DC(JKRUnitHeap* self) {
    return self->mUnitSize * fn_8008603C(self, 0);
}

void* fn_8008665C(JKRUnitHeap* self, s32 index);
void* fn_80086614(JKRUnitHeap* self) {
    s32 index = fn_8008603C(self, 0);

    return fn_8008665C(self, index);
}

s32 fn_80086654(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x80);
}

void* fn_8008665C(JKRUnitHeap* self, s32 index) {
    if (index < 0 || index >= self->mUnitCount) {
        return NULL;
    }
    return self->mUnits + self->mUnitSize * index;
}

s32 fn_8008668C(JKRUnitHeap* self, void* ptr) {
    s32 offset = (u8*)ptr - self->mUnits;
    u32 index;

    if (offset < 0) {
        return -1;
    }
    index = offset / self->mUnitSize;
    if (offset != index * self->mUnitSize) {
        return -1;
    }
    if (index >= self->mUnitCount) {
        return -1;
    }
    return index;
}

#pragma cplusplus on
extern "C" bool fn_800866D4(JKRUnitHeap* self, s32 index) {
    u8 used;

    if (index < 0 || index >= self->mUnitCount) {
        return false;
    }
    used = ((u8*)self->mBitmap)[index / 8] & lbl_8053B770[index & 7];
    return used != 0;
}

/* marks the unit as used */
extern "C" void fn_80086724(JKRUnitHeap* self, s32 index) {
    if (index < 0 || index >= self->mUnitCount) {
        return;
    }
    u8* bitmap = (u8*)self->mBitmap;
    s32 byte = index / 8;
    u8 used = bitmap[byte];

    bitmap[byte] = used | lbl_8053B770[index & 7];
}

extern "C" void fn_800890B0(const char* format, ...); /* JUTWarningConsole_f */
extern const char lbl_8045E820[]; /* "check: bad total memory block size (%08X, %08X)\n" */
extern "C" bool fn_80086764(JKRUnitHeap* self) {
    u32 freeSize = 0;
    u8* bitmap = (u8*)self->mBitmap;

    for (s32 i = 0; i < ((s32)self->mUnitCount + 7) / 8; i++, bitmap++) {
        if (*bitmap != 0xFF) {
            if (*bitmap == 0) {
                freeSize += self->mUnitSize * 8;
            } else {
                for (s32 bit = 0; bit < 8; bit++) {
                    if ((*bitmap & lbl_8053B770[bit]) == 0) {
                        freeSize += self->mUnitSize;
                    }
                }
            }
        }
    }
    if (freeSize != self->mFreeSize) {
        fn_800890B0(lbl_8045E820, self->mFreeSize, freeSize);
    }
    return true;
}

/* JKRUnitHeap::dump */
extern "C" bool fn_80086890(JKRUnitHeap* self) {
    JKRHeap* heap = (JKRHeap*)self;
    bool result = heap->check();

    heap->lock();
    u32 used = heap->mSize - self->mFreeSize;
    fn_80088FA8(lbl_8045E854, used, heap->mSize, (f32)used / (f32)heap->mSize * 100.0f);
    heap->unlock();
    return result;
}

extern "C" s32 fn_80083A68(JKRHeap* heap); /* JKRHeap::getTotalFreeSize */

/* JKRUnitHeap::state_register: the check code is the sum of the bitmap's words */
extern "C" void fn_8008693C(JKRUnitHeap* self, HeapState* state, u32 id) {
    state->mId = id;
    state->mUsedSize = ((JKRHeap*)self)->mSize - fn_80083A68((JKRHeap*)self);

    u32 checkCode = 0;
    for (u32* bits = (u32*)self->mBitmap; bits < (u32*)self->mUnits; bits++) {
        checkCode += *bits;
    }
    state->mCheckCode = checkCode;
}
#pragma cplusplus reset

#pragma cplusplus reset

BOOL fn_80086A18(void* self, HeapState* a, HeapState* b) {
    BOOL result = TRUE;
    if (a->mCheckCode != b->mCheckCode) {
        result = FALSE;
    }
    if (a->mUsedSize != b->mUsedSize) {
        result = FALSE;
    }
    return result;
}

s32 fn_80086A48(void) {
    return 0x554E4954;
}

void* fn_80086A54(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80499018;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on
class JSURandomInputStream {
public:
    /* 0x08 */ virtual void unk_0x08();
    /* 0x0C */ virtual s32 getAvailable() const;
    /* 0x10 */ virtual s32 skip(s32 amount);
    /* 0x14 */ virtual u32 readData(void* buffer, s32 length);
    /* 0x18 */ virtual s32 getLength() const;
    /* 0x1C */ virtual s32 getPosition() const;
    /* 0x20 */ virtual s32 seekPos(s32 offset, s32 whence);

    void setState(u8 state) { mState |= state; }
    void clrState(u8 state) { mState &= ~state; }

private:
    /* 0x04 */ u8 mState;
};

extern "C" HandlerTable* fn_80086A9C(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049904C;
        if (self != NULL) {
            self->vtable = lbl_80499018;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" s32 fn_80086AF8(JSURandomInputStream* self, void* buffer, s32 length) {
    s32 readLength = self->readData(buffer, length);

    if (readLength != length) {
        self->setState(1);
    }
    return readLength;
}

extern "C" s32 fn_80086B50(JSURandomInputStream* self, s32 amount) {
    u8 buffer[1];
    s32 i;

    for (i = 0; i < amount; i++) {
        if (self->readData(buffer, sizeof(buffer)) != sizeof(buffer)) {
            self->setState(1);
            break;
        }
    }
    return i;
}

extern "C" s32 fn_80086BD8(JSURandomInputStream* self, s32 alignment) {
    s32 position = self->getPosition();
    s32 aligned = ((alignment - 1) + position) & ~(alignment - 1);
    s32 amount = aligned - position;

    if (amount != 0) {
        s32 skipped = self->seekPos(aligned, JSUStreamSeekFrom_SET);

        if (skipped != amount) {
            self->setState(1);
        }
    }
    return amount;
}

extern "C" s32 fn_80086C64(JSURandomInputStream* self, s32 amount) {
    s32 skipped = self->seekPos(amount, 1);

    if (skipped != amount) {
        self->setState(1);
    }
    return skipped;
}

/* JSURandomInputStream::peek */
extern "C" s32 fn_80086CC0(JSURandomInputStream* self, void* buffer, s32 length) {
    s32 position = self->getPosition();
    s32 readLength = fn_80086AF8(self, buffer, length);

    if (readLength != 0) {
        self->seekPos(position, JSUStreamSeekFrom_SET);
    }
    return readLength;
}

/* JSURandomInputStream::seek */
extern "C" s32 fn_80086D7C(JSURandomInputStream* self, s32 offset, s32 whence) {
    s32 result = self->seekPos(offset, whence);

    self->clrState(1);
    return result;
}
#pragma cplusplus reset

/* JSURandomInputStream's destructor */
JSUIosBase* fn_80086DC0(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_80499028;
        if (self != NULL) {
            self->vtbl = lbl_8049904C;
            if (self != NULL) {
                self->vtbl = lbl_80499018;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* JSUPtrLink's constructor */
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object) {
    self->mList = NULL;
    self->mObject = object;
    self->mPrev = NULL;
    self->mNext = NULL;
    return self;
}

/* JSUPtrLink's destructor */
void* fn_80086E44(JSUPtrLink* self, s16 shouldDelete) {
    if (self != NULL) {
        if (self->mList != NULL) {
            fn_80087298(self->mList, self);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JSUPtrList* fn_80086EA4(JSUPtrList* self, u8 shouldInitiate) {
    if (shouldInitiate) {
        fn_80086F44(self);
    }
    return self;
}

JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 shouldDelete) {
    if (self != NULL) {
        JSUPtrLink* link = self->mHead;
        u32 i;

        for (i = 0; i < self->mLength; i++) {
            link->mList = NULL;
            link = link->mNext;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_80086F44(JSUPtrList* self) {
    self->mHead = NULL;
    self->mTail = NULL;
    self->mLength = 0;
}

#pragma cplusplus on
extern "C" bool fn_80086F58(JSUPtrList* self, JSUPtrLink* link) {
    bool result = link->mList == 0;

    if (!result) {
        result = fn_80087298(link->mList, link);
    }
    if (result) {
        if (self->mLength == 0) {
            link->mList = self;
            link->mPrev = 0;
            link->mNext = 0;
            self->mTail = link;
            self->mHead = link;
            self->mLength = 1;
        } else {
            link->mList = self;
            link->mPrev = self->mTail;
            link->mNext = 0;
            self->mTail->mNext = link;
            self->mTail = link;
            self->mLength++;
        }
    }
    return result;
}

/* JSUPtrList::prepend */
extern "C" bool fn_80087010(JSUPtrList* self, JSUPtrLink* link) {
    bool result = link->mList == 0;

    if (!result) {
        result = fn_80087298(link->mList, link);
    }
    if (result) {
        if (self->mLength == 0) {
            link->mList = self;
            link->mPrev = 0;
            link->mNext = 0;
            self->mTail = link;
            self->mHead = link;
            self->mLength = 1;
        } else {
            link->mList = self;
            link->mPrev = 0;
            link->mNext = self->mHead;
            self->mHead->mPrev = link;
            self->mHead = link;
            self->mLength++;
        }
    }
    return result;
}

extern "C" bool fn_800870C8(JSUPtrList* self, JSUPtrLink* next, JSUPtrLink* link) {
    if (next == self->mHead) {
        return fn_80087010(self, link);
    }
    if (next == 0) {
        return fn_80086F58(self, link);
    }
    if (next->mList != self) {
        return false;
    }

    bool result = link->mList == 0;

    if (!result) {
        result = fn_80087298(link->mList, link);
    }
    if (result) {
        JSUPtrLink* prev = next->mPrev;

        link->mList = self;
        link->mPrev = prev;
        link->mNext = next;
        prev->mNext = link;
        next->mPrev = link;
        self->mLength++;
    }
    return result;
}

/* JSUPtrList::remove */
extern "C" bool fn_80087298(JSUPtrList* self, JSUPtrLink* link) {
    bool result = link->mList == self;

    if (result) {
        if (self->mLength == 1) {
            self->mHead = 0;
            self->mTail = 0;
        } else if (link == self->mHead) {
            link->mNext->mPrev = 0;
            self->mHead = link->mNext;
        } else if (link == self->mTail) {
            link->mPrev->mNext = 0;
            self->mTail = link->mPrev;
        } else {
            link->mPrev->mNext = link->mNext;
            link->mNext->mPrev = link->mPrev;
        }
        link->mList = 0;
        self->mLength--;
    }
    return result;
}
#pragma cplusplus reset

/* JSUMemoryInputStream::setBuffer */
void fn_80087348(JSUMemoryInputStream* self, const void* buffer, s32 length) {
    self->mBuffer = buffer;
    self->mLength = length;
    self->mPosition = 0;
}

/* JSUMemoryInputStream::readData */
s32 fn_8008735C(JSUMemoryInputStream* self, void* buffer, s32 length) {
    if (self->mPosition + length > self->mLength) {
        length = self->mLength - self->mPosition;
    }
    if (length > 0) {
        memcpy(buffer, (const u8*)self->mBuffer + self->mPosition, length);
        self->mPosition += length;
    }
    return length;
}

/* JSUMemoryInputStream::seekPos */
s32 fn_800873D4(JSUMemoryInputStream* self, s32 offset, s32 whence) {
    s32 oldPosition = self->mPosition;

    switch (whence) {
        case JSUStreamSeekFrom_SET:
            self->mPosition = offset;
            break;
        case JSUStreamSeekFrom_END:
            self->mPosition = self->mLength - offset;
            break;
        case JSUStreamSeekFrom_CUR:
            self->mPosition = oldPosition + offset;
            break;
    }
    if (self->mPosition < 0) {
        self->mPosition = 0;
    }
    if (self->mPosition > self->mLength) {
        self->mPosition = self->mLength;
    }
    return self->mPosition - oldPosition;
}

/* JSUMemoryInputStream's destructor. The original calls JSUInputStream's destructor, which is in another file there:
 * drop dont_inline once this file is split at fn_80087348. */
#pragma dont_inline on
JSUMemoryInputStream* fn_80087450(JSUMemoryInputStream* self, s16 shouldDelete) {
    if (self != NULL) {
        self->base.vtbl = lbl_80499068;
        if (self != NULL) {
            self->base.vtbl = lbl_80499028;
            fn_80086A9C((HandlerTable*)self, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma dont_inline reset

#pragma cplusplus on
/* JSUMemoryInputStream::getLength */
extern "C" s32 fn_800874C0(const JSUMemoryInputStream* self) {
    return self->mLength;
}

extern "C" s32 fn_800874C8(const JSUMemoryInputStream* self) {
    return self->mPosition;
}

/* JSUFileInputStream's constructor */
extern "C" JSUFileInputStream* fn_800874D0(JSUFileInputStream* self, JKRFile* file) {
    self->base.vtbl = lbl_80499018;
    self->base.mState = 0;
    self->base.vtbl = lbl_8049904C;
    self->base.vtbl = lbl_80499028;
    self->base.vtbl = lbl_80499090;
    self->mFile = file;
    self->mPosition = 0;
    return self;
}

/* JSUFileInputStream::readData */
extern "C" s32 fn_80087514(JSUFileInputStream* self, void* buffer, s32 length) {
    s32 read = 0;

    if (self->mFile->isAvailable()) {
        if ((u32)(self->mPosition + length) > (u32)self->mFile->getFileSize()) {
            length = self->mFile->getFileSize() - self->mPosition;
        }
        if (length > 0) {
            read = self->mFile->readData(buffer, length, self->mPosition);
            if (read < 0) {
                return 0;
            }
            self->mPosition += read;
        }
    }
    return read;
}

/* JSUFileInputStream::seekPos */
extern "C" s32 fn_800875F4(JSUFileInputStream* self, s32 offset, s32 whence) {
    s32 oldPosition = self->mPosition;

    switch (whence) {
        case JSUStreamSeekFrom_SET:
            self->mPosition = offset;
            break;
        case JSUStreamSeekFrom_END:
            self->mPosition = self->mFile->getFileSize() - offset;
            break;
        case JSUStreamSeekFrom_CUR:
            self->mPosition = oldPosition + offset;
            break;
    }
    if (self->mPosition < 0) {
        self->mPosition = 0;
    }
    if (self->mPosition > self->mFile->getFileSize()) {
        self->mPosition = self->mFile->getFileSize();
    }
    return self->mPosition - oldPosition;
}

/* JSUFileInputStream::getLength */
extern "C" s32 fn_800876DC(JSUFileInputStream* self) {
    return self->mFile->getFileSize();
}

/* JSUFileInputStream::getPosition */
extern "C" s32 fn_8008770C(const JSUFileInputStream* self) {
    return self->mPosition;
}

extern "C" void* fn_80087714(void* self, s16 shouldDelete) {
    if (self != NULL) {
        *(void**)self = lbl_804989D0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" bool fn_8008775C(TParse_header_block* self, const void** data, u32 flags) {
    u32 blockCount;
    u32 blockSize;

    if (data == NULL || *data == NULL) {
        return false;
    }
    bool result = true;
    result = self->parseHeader_next(data, &blockCount, flags) && result;
    if (!(flags & 1) && !result) {
        return result;
    }
    while (blockCount != 0) {
        result = self->parseBlock_next(data, &blockSize, flags) && result;
        if (!(flags & 2) && !result) {
            return result;
        }
        blockCount--;
    }
    return result;
}
#pragma cplusplus reset

/* JSystem's JGadget::TLinkListNode */
struct TLinkListNode {
    TLinkListNode() : mNext(0), mPrev(0) {}

    TLinkListNode* getNext() const { return mNext; }
    TLinkListNode* getPrev() const { return mPrev; }

    /* 0x0 */ TLinkListNode* mNext;
    /* 0x4 */ TLinkListNode* mPrev;
};

/* JSystem's JGadget::TPRIsEqual_pointer_<TLinkListNode> */
struct TPRIsEqual_pointer {
    TPRIsEqual_pointer(const TLinkListNode* node) { mNode = node; }

    bool operator()(const TLinkListNode& node) const { return &node == mNode; }

    /* 0x0 */ const TLinkListNode* mNode;
};

/* JSystem's JGadget::TNodeLinkList */
struct TNodeLinkList {
    struct iterator {
        explicit iterator(TLinkListNode* node) { mNode = node; }

        iterator& operator++() {
            mNode = mNode->getNext();
            return *this;
        }
        iterator& operator--() {
            mNode = mNode->getPrev();
            return *this;
        }
        TLinkListNode& operator*() const { return *mNode; }
        friend bool operator==(iterator a, iterator b) { return a.mNode == b.mNode; }

        /* 0x0 */ TLinkListNode* mNode;
    };

    struct const_iterator {
        const_iterator(iterator iter) { mNode = iter.mNode; }

        const_iterator& operator++() {
            mNode = mNode->getNext();
            return *this;
        }
        friend bool operator==(const_iterator a, const_iterator b) { return a.mNode == b.mNode; }
        friend bool operator!=(const_iterator a, const_iterator b) { return !(a == b); }

        /* 0x0 */ const TLinkListNode* mNode;
    };

    TNodeLinkList() { Initialize_(); }

    void Initialize_() {
        mCount = 0;
        mEnd.mNext = &mEnd;
        mEnd.mPrev = &mEnd;
    }

    iterator begin() { return iterator(mEnd.mNext); }
    iterator end() { return iterator(&mEnd); }
    bool Iterator_isEnd_(const_iterator iter) const { return iter.mNode == &mEnd; }

    iterator Insert(iterator pos, TLinkListNode* node) {
        TLinkListNode* next = pos.mNode;
        TLinkListNode* prev = next->mPrev;

        node->mNext = next;
        node->mPrev = prev;
        next->mPrev = node;
        prev->mNext = node;
        mCount++;
        return iterator(node);
    }

    iterator Erase(TLinkListNode* node) {
        TLinkListNode* next = node->mNext;
        TLinkListNode* prev = node->mPrev;

        next->mPrev = prev;
        prev->mNext = next;
        mCount--;
        return iterator(next);
    }

    void splice(iterator pos, TNodeLinkList& other, iterator iter) {
        iterator next(iter);

        ++next;
        if (!(pos == iter) && !(pos == next)) {
            TLinkListNode* node = &*iter;

            other.Erase(node);
            Insert(pos, node);
        }
    }

    void Remove_if(TPRIsEqual_pointer predicate, TNodeLinkList& removed) {
        iterator iter = begin();

        while (!Iterator_isEnd_(iter)) {
            if (predicate(*iter)) {
                iterator prev = iter;

                ++iter;
                removed.splice(removed.end(), *this, prev);
            } else {
                ++iter;
            }
        }
    }

    /* 0x0 */ u32 mCount;
    /* 0x4 */ TLinkListNode mEnd;
};

extern "C" TNodeLinkList::iterator fn_800878F0(TNodeLinkList* self, TNodeLinkList::iterator first,
                                               TNodeLinkList::iterator last);
extern "C" TNodeLinkList::iterator fn_8008797C(TNodeLinkList* self, TLinkListNode* node); /* TNodeLinkList::Erase */
extern "C" void fn_800879CC(TNodeLinkList* self, TPRIsEqual_pointer predicate);

/* JGadget::TNodeLinkList's destructor */
extern "C" TNodeLinkList* fn_80087868(TNodeLinkList* self, s16 shouldDelete) {
    if (self != NULL) {
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* JGadget::TNodeLinkList::erase */
extern "C" TNodeLinkList::iterator fn_800878A4(TNodeLinkList* self, TNodeLinkList::iterator position) {
    TNodeLinkList::iterator next(position.mNode->getNext());

    return fn_800878F0(self, position, next);
}

/* JGadget::TNodeLinkList::erase, for a range */
extern "C" TNodeLinkList::iterator fn_800878F0(TNodeLinkList* self, TNodeLinkList::iterator first,
                                               TNodeLinkList::iterator last) {
    TLinkListNode* next;
    TLinkListNode* node = first.mNode;
    TLinkListNode* const end = last.mNode;

    while (node != end) {
        next = node->getNext();
        fn_8008797C(self, node);
        node = next;
    }
    return last;
}

/* JGadget::TNodeLinkList::Insert
 * JUTConsole's fn_80088BE4 calls it out of line, probably from another original file:
 * drop auto_inline once this file is split after the TNodeLinkList functions. */
#pragma auto_inline off
extern "C" TNodeLinkList::iterator fn_80087950(TNodeLinkList* self, TNodeLinkList::iterator pos, TLinkListNode* node) {
    TLinkListNode* next = pos.mNode;
    TLinkListNode* prev = next->mPrev;

    node->mNext = next;
    node->mPrev = prev;
    next->mPrev = node;
    prev->mNext = node;
    self->mCount++;
    return TNodeLinkList::iterator(node);
}
#pragma auto_inline reset

/* JGadget::TNodeLinkList::Erase */
extern "C" TNodeLinkList::iterator fn_8008797C(TNodeLinkList* self, TLinkListNode* node) {
    return self->Erase(node);
}

/* JGadget::TNodeLinkList::remove
 * JUTConsole's fn_80088C54 calls it out of line, like fn_80087950: drop auto_inline after the same split. */
#pragma auto_inline off
extern "C" void fn_800879A0(TNodeLinkList* self, TLinkListNode* node) {
    fn_800879CC(self, TPRIsEqual_pointer(node));
}
#pragma auto_inline reset

/* JGadget::TNodeLinkList::remove_if */
extern "C" void fn_800879CC(TNodeLinkList* self, TPRIsEqual_pointer predicate) {
    TNodeLinkList removed;

    self->Remove_if(predicate, removed);
}
#pragma cplusplus reset

u32 fn_80087AB4(void* self, u32 size) {
    return size * 2;
}

void fn_80087ABC(void) {

}

/* JSystem's JUtility. */
typedef struct JKRHeap JKRHeap;
#pragma cplusplus on
typedef struct JUTFont JUTFont;

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

/* JUtility::TColor */
typedef struct JUTColor : public GXColor {
    JUTColor() {}
    JUTColor(u8 r, u8 g, u8 b, u8 a) { set(r, g, b, a); }

    void set(u32 color) { *(u32*)&r = color; }
    void set(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
} JUTColor; // size 0x4

typedef struct JUTConsole {
    u8* getLinePtr(s32 line) const { return &mBuffer[(mColumns + 2) * line] + 1; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x14]; /* JKRDisposer */
    /* 0x18 */ struct TLinkListNode mListNode; /* the link in the manager's list */
    /* 0x20 */ u32 mColumns;
    /* 0x24 */ u32 mMaxLines;
    /* 0x28 */ u8* mBuffer;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x30 */ s32 mViewLine;    /* first line shown */
    /* 0x34 */ s32 mFirstLine;   /* oldest line in the ring buffer */
    /* 0x38 */ s32 mCurrentLine; /* line being written */
    /* 0x3C */ s32 mCurrentColumn;
    /* 0x40 */ s32 mPositionX;
    /* 0x44 */ s32 mPositionY;
    /* 0x48 */ u32 mHeight;
    /* 0x4C */ JUTFont* mFont;
    /* 0x50 */ f32 mFontSizeX;
    /* 0x54 */ f32 mFontSizeY;
    /* 0x58 */ u32 mOutput;
    /* 0x5C */ JUTColor unk_0x5C;
    /* 0x60 */ JUTColor unk_0x60;
    /* 0x64 */ s32 unk_0x64;
    /* 0x68 */ u8 mVisible;
    /* 0x69 */ u8 unk_0x69;
    /* 0x6A */ u8 unk_0x6A;
    /* 0x6B */ u8 unk_0x6B;
} JUTConsole; // size 0x6C
#pragma cplusplus reset

void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment); /* operator new */

#pragma cplusplus on
/* JSystem's JGadget::TLinkList<JUTConsole, -0x18>; not a template, those are instantiated after the cplusplus reset */
struct TConsoleLinkList : public TNodeLinkList {
    struct iterator : public TNodeLinkList::iterator {
        explicit iterator(TNodeLinkList::iterator iter) : TNodeLinkList::iterator(iter) {}
    };

    struct const_iterator : public TNodeLinkList::const_iterator {
        explicit const_iterator(iterator iter) : TNodeLinkList::const_iterator(iter) {}

        const JUTConsole& operator*() const { return *Element_toValue(mNode); }
        friend bool operator==(const_iterator a, const_iterator b) {
            return (TNodeLinkList::const_iterator&)a == (TNodeLinkList::const_iterator&)b;
        }
        friend bool operator!=(const_iterator a, const_iterator b) { return !(a == b); }
    };

    static TLinkListNode* Element_toNode(JUTConsole* element) { return &element->mListNode; }
    static const JUTConsole* Element_toValue(const TLinkListNode* node) {
        return (const JUTConsole*)((const u8*)node - 0x18);
    }

    iterator begin() { return iterator(TNodeLinkList::begin()); }
    iterator end() { return iterator(TNodeLinkList::end()); }
    const_iterator begin() const { return const_iterator(const_cast<TConsoleLinkList*>(this)->begin()); }
    const_iterator end() const { return const_iterator(const_cast<TConsoleLinkList*>(this)->end()); }

    iterator Insert(iterator pos, JUTConsole* element) {
        return iterator(fn_80087950(this, pos, Element_toNode(element)));
    }

    void Push_back(JUTConsole* element) { Insert(end(), element); }

    JUTConsole& front() { return *const_cast<JUTConsole*>(Element_toValue(begin().mNode)); }
    JUTConsole& back() {
        iterator iter = end();

        --iter;
        return *const_cast<JUTConsole*>(Element_toValue(iter.mNode));
    }
};

struct JUTConsoleManager {
    JUTConsoleManager() : mActiveConsole(0), mDirectConsole(0) {}

    void* operator new(u32 size, JKRHeap* heap, s32 alignment) { return fn_8008440C(size, heap, alignment); }

    /* 0x00 */ TConsoleLinkList mConsoleList;
    /* 0x0C */ JUTConsole* mActiveConsole;
    /* 0x10 */ JUTConsole* mDirectConsole;
}; // size 0x14
#pragma cplusplus reset

typedef struct JUTConsoleManager JUTConsoleManager;

extern u8 lbl_804990B8[];               /* JUTConsole's vtable */
extern JUTConsoleManager* lbl_8053A8E0; /* JUTConsoleManager::sManager */

void* fn_8007E6F4(void* self);                                    /* JKRDisposer::JKRDisposer */
void* fn_8007E75C(void* self, s16 shouldDelete);                  /* JKRDisposer::~JKRDisposer */
void fn_80088F88(JUTConsole* console);                            /* JUTSetReportConsole */
JUTConsole* fn_80088F90(void);                                    /* JUTGetReportConsole */
void fn_80088F98(JUTConsole* console);                            /* JUTSetWarningConsole */
JUTConsole* fn_80088FA0(void);                                    /* JUTGetWarningConsole */
void fn_80088C54(JUTConsoleManager* self, JUTConsole* console);   /* JUTConsoleManager::removeConsole */

/* JUTConsole::setFontSize */
static inline void setFontSize(JUTConsole* self, f32 x, f32 y) {
    self->mFontSizeX = x;
    self->mFontSizeY = y;
}

/* JUTConsole::setPosition */
static inline void setPosition(JUTConsole* self, s32 x, s32 y) {
    self->mPositionX = x;
    self->mPositionY = y;
}

/* JUTConsole::setHeight */
static inline void setHeight(JUTConsole* self, u32 height) {
    self->mHeight = height;
    if (self->mHeight > self->mMaxLines) {
        self->mHeight = self->mMaxLines;
    }
}

/* JUTConsole::setVisible */
static inline void setVisible(JUTConsole* self, u8 visible) {
    self->mVisible = visible;
}

/* JUTConsole::setOutput */
static inline void setOutput(JUTConsole* self, u32 output) {
    self->mOutput = output;
}

/* Each line of the buffer is an attribute byte, then mColumns characters and a terminator. */
/* JUTConsole::setLineAttr */
static inline void setLineAttr(JUTConsole* self, s32 line, u8 attr) {
    self->mBuffer[(self->mColumns + 2) * line] = attr;
}

/* JUTConsole::getLinePtr */
static inline u8* getLinePtr(const JUTConsole* self, s32 line) {
    return &self->mBuffer[(self->mColumns + 2) * line] + 1;
}

#pragma cplusplus on
struct JUTFont {
    /* 0x08 */ virtual ~JUTFont();
    /* 0x0C */ virtual void setGX();
    /* 0x10 */ virtual void setGX(const void* color1, const void* color2);
    /* 0x14 */ virtual f32 drawChar_scale(f32 x, f32 y, f32 width, f32 height, int chr, bool flag);
    /* 0x18 */ virtual int getLeading() const;
    /* 0x1C */ virtual int getAscent() const;
    /* 0x20 */ virtual int getDescent() const;
    /* 0x24 */ virtual int getHeight() const;
    /* 0x28 */ virtual int getWidth() const;
    /* 0x2C */ virtual void getWidthEntry(int chr, struct JUTFontWidth* width) const;
    /* 0x30 */ virtual int getCellWidth() const;
    /* 0x34 */ virtual int getCellHeight() const;
    /* 0x38 */ virtual int getFontType() const;
    /* 0x3C */ virtual void* getResFont() const;
    /* 0x40 */ virtual bool isLeadByte(int chr) const;
}; /* the rest isn't needed yet */

/* JUTFont::drawString_size_scale */
extern "C" f32 fn_8008CD70(JUTFont* self, f32 x, f32 y, f32 width, f32 height, const char* string, u32 length,
                                                        bool flag);
extern "C" void fn_8008CCB8(JUTFont* self, JUTColor color); /* JUTFont::setCharColor */
extern "C" u32 strlen(const char* str);

/* JUTFont::drawString_size */
static inline void drawString_size(JUTFont* font, int x, int y, const char* string, u32 length, bool flag) {
    fn_8008CD70(font, x, y, font->getWidth(), font->getHeight(), string, length, flag);
}

/* JUTFont::drawString */
static inline void drawString(JUTFont* font, int x, int y, const char* string, bool flag) {
    drawString_size(font, x, y, string, strlen(string), flag);
}
#pragma cplusplus reset

typedef struct DVDFileInfo {
    /* 0x00 */ u8 unk_0x0[0x34];
    /* 0x34 */ u32 length;
    /* 0x38 */ void* callback;
} DVDFileInfo; // size 0x3C

BOOL OSEnableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
BOOL fn_80048474(const char* fileName, DVDFileInfo* fileInfo); /* DVDOpen */

typedef struct JUTDirectFile {
    /* 0x000 */ u8 mSectorBuffer[0x820];
    /* 0x820 */ u8* mSectorStart; /* mSectorBuffer, aligned to 32 bytes */
    /* 0x824 */ u32 mToRead;
    /* 0x828 */ u32 mLength;
    /* 0x82C */ u32 mPos;
    /* 0x830 */ u8 mIsOpen;
    /* 0x834 */ DVDFileInfo mFileInfo;
} JUTDirectFile; // size 0x870

/* JUTDbPrint::unk_print: a queued string */
typedef struct JUTDbPrintEntry {
    /* 0x00 */ struct JUTDbPrintEntry* mNext;
    /* 0x04 */ s16 mX;
    /* 0x06 */ s16 mY;
    /* 0x08 */ s16 mDuration;
    /* 0x0A */ s16 mLength;
    /* 0x0C */ char mString[1]; /* mLength characters and a terminator */
} JUTDbPrintEntry;

typedef struct JUTDbPrint {
    /* 0x00 */ JUTDbPrintEntry* mFirst;
    /* 0x04 */ JUTFont* mFont;
    /* 0x08 */ JUTColor mColor;
    /* 0x0C */ u8 mVisible;
    /* 0x10 */ JKRHeap* mHeap;
} JUTDbPrint; // size 0x14

typedef struct JUTDirectPrint {
    /* 0x00 */ void* mFrameBuffer;
    /* 0x04 */ u16 mFbWidth;
    /* 0x06 */ u16 mFbHeight;
    /* 0x08 */ u16 mStride; /* mFbWidth rounded up to 16 pixels */
    /* 0x0C */ u32 mFbSize;
    /* 0x10 */ u8 unk_0x10[0x4];
    /* 0x14 */ u16* mFrameMemory;
    /* 0x18 */ JUTColor mCharColor;
    /* 0x1C */ u16 mCharColorY;
    /* 0x1E */ u16 mCharColorCb;
    /* 0x20 */ u16 mCharColorCb2; /* half */
    /* 0x22 */ u16 mCharColorCb4; /* quarter */
    /* 0x24 */ u16 mCharColorCr;
    /* 0x26 */ u16 mCharColorCr2;
    /* 0x28 */ u16 mCharColorCr4;
} JUTDirectPrint; // size 0x2C

extern const char lbl_8053B7E8[3]; /* "%s" */

void fn_80089CD0(JUTDirectPrint* self, u16 x, u16 y, const char* format, ...); /* JUTDirectPrint::drawString_f */
void fn_80089E74(JUTDirectPrint* self, u8 r, u8 g, u8 b);                      /* JUTDirectPrint::setCharColor */

extern u8 lbl_80539D88;               /* JUTAssertion's mVisible */
extern u32 lbl_8053A8D8;              /* JUTAssertion's sMessageLife */
extern JUTDirectPrint* lbl_8053A8F8;  /* JUTDirectPrint::sDirectPrint */
extern char lbl_804BA070[64];         /* JUTAssertion's sMessageFileLine */
extern char lbl_804BA0B0[];           /* JUTAssertion's sMessageString */

void fn_80089CA4(JUTDirectPrint* self, u16 x, u16 y, char* string); /* JUTDirectPrint::drawString */
void fn_80089E44(JUTDirectPrint* self, JUTColor color);             /* JUTDirectPrint::setCharColor */

extern JKRHeap* lbl_8053A8AC;      /* JKRHeap::sCurrentHeap */
extern JUTConsole* lbl_8053A8E4;   /* the report console */
extern JUTDbPrint* lbl_8053A8F0;   /* JUTDbPrint::sDebugPrint */
extern const char lbl_8053B7D0[3]; /* "%s" */

s32 fn_8006B4E8(char* buffer, u32 size, const char* format, va_list args); /* vsnprintf */
void* fn_80084370(u32 size);                                               /* operator new */
void fn_80088710(JUTConsole* self, const char* string);                    /* JUTConsole::print */
void fn_80088FA8(const char* format, ...);

/* JUTException. */
typedef struct OSContext {
    /* 0x000 */ u32 gpr[32];
    /* 0x080 */ u32 cr;
    /* 0x084 */ u32 lr;
    /* 0x088 */ u32 ctr;
    /* 0x08C */ u32 xer;
    /* 0x090 */ f64 fpr[32];
    /* 0x190 */ u32 fpscr_pad;
    /* 0x194 */ u32 fpscr;
    /* 0x198 */ u32 srr0;
    /* 0x19C */ u32 srr1;
    /* 0x1A0 */ u16 mode;
    /* 0x1A2 */ u16 state;
    /* 0x1A4 */ u32 gqr[8];
    /* 0x1C4 */ u32 psf_pad;
    /* 0x1C8 */ f64 psf[32];
} OSContext; // size 0x2C8

typedef void (*JUTErrorHandler)(u16 error, OSContext* context, u32 dsisr, u32 dar);

typedef void* OSMessage;

typedef struct OSThreadQueue {
    /* 0x0 */ void* head;
    /* 0x4 */ void* tail;
} OSThreadQueue; // size 0x8

typedef struct OSMessageQueue {
    /* 0x00 */ OSThreadQueue queueSend;
    /* 0x08 */ OSThreadQueue queueReceive;
    /* 0x10 */ OSMessage* msgArray;
    /* 0x14 */ s32 msgCount;
    /* 0x18 */ s32 firstIndex;
    /* 0x1C */ s32 usedCount;
} OSMessageQueue; // size 0x20

#define OS_MESSAGE_BLOCK 1
#define OS_ERROR_PROTECTION 15
#define OS_PROTECT_CONTROL_RDWR 3

/* What JUTException::errorHandler sends to the exception thread */
typedef struct JUTExceptionCallbackObject {
    /* 0x00 */ JUTErrorHandler mErrorHandler;
    /* 0x04 */ u16 mError;
    /* 0x08 */ OSContext* mContext;
    /* 0x0C */ u32 mDsisr;
    /* 0x10 */ u32 mDar;
} JUTExceptionCallbackObject; // size 0x14

extern u32 lbl_80539C10; /* __OSFpscrEnableBits */

JUTErrorHandler OSSetErrorHandler(u16 error, JUTErrorHandler handler);
void fn_8008A220(u16 error, OSContext* context, u32 dsisr, u32 dar); /* JUTException::errorHandler */

typedef struct GXRenderModeObj {
    /* 0x00 */ u32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
    /* 0x08 */ u16 xfbHeight;
    /* 0x0A */ u16 viXOrigin;
    /* 0x0C */ u16 viYOrigin;
    /* 0x0E */ u16 viWidth;
    /* 0x10 */ u16 viHeight;
    /* 0x14 */ u32 xFBmode;
    /* 0x18 */ u8 field_rendering;
    /* 0x19 */ u8 aa;
    /* 0x1A */ u8 sample_pattern[12][2];
    /* 0x32 */ u8 vfilter[7];
} GXRenderModeObj; // size 0x3C

typedef struct JUTExternalFB {
    /* 0x00 */ GXRenderModeObj* mRenderMode;
    /* 0x04 */ u32 mSize;
    /* 0x08 */ u32 unk_0x8;
    /* 0x0C */ u16 unk_0xC;
    /* 0x0E */ u16 mGamma;
    /* 0x10 */ u8 unk_0x10;
} JUTExternalFB; // size 0x14

typedef struct JUTException {
    /* 0x00 */ void* vtable; /* JKRThread */
    /* 0x04 */ u8 unk_0x4[0x28];
    /* 0x2C */ struct OSThread* mThreadRecord;
    /* 0x30 */ u8 unk_0x30[0x4C];
    /* 0x7C */ JUTExternalFB* mFrameMemory;
    /* 0x80 */ JUTDirectPrint* mDirectPrint;
    /* 0x84 */ void* mGamePad;
    /* 0x88 */ s32 mPadPort;
    /* 0x8C */ s32 mPrintWaitTime0;
    /* 0x90 */ s32 mPrintWaitTime;
    /* 0x94 */ u32 mTraceSuppress;
    /* 0x98 */ u32 unk_0x98;
    /* 0x9C */ u32 mPrintFlags;
    /* 0xA0 */ u32* mStackPointer;
} JUTException; // size 0xA4

typedef s64 OSTime;

#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))

extern void* lbl_8053A90C;        /* JUTException::sConsoleBuffer */
extern u32 lbl_8053A910;          /* JUTException::sConsoleBufferSize */
extern JUTConsole* lbl_8053A914;  /* JUTException::sConsole */

OSTime OSGetTime(void);
JUTConsole* fn_80087E48(u32 columns, void* buffer, u32 bufferSize);      /* JUTConsole::create */
void fn_80088DE8(const JUTConsoleManager* self, u8 waitRetrace);              /* JUTConsoleManager::drawDirect */
/* JUTConsole::EConsoleType */
typedef enum JUTConsoleType {
    JUTConsoleType_ACTIVE,
    JUTConsoleType_INACTIVE,
    JUTConsoleType_DIRECT
} JUTConsoleType;

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderMode;
} JUTVideo; /* the rest isn't needed yet */

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */

/* JUTVideo::getFbWidth */
static inline u16 JUTVideo_getFbWidth(const JUTVideo* self) {
    return self->mRenderMode->fbWidth;
}

/* JUTVideo::getEfbHeight */
static inline u16 JUTVideo_getEfbHeight(const JUTVideo* self) {
    return self->mRenderMode->efbHeight;
}

BOOL fn_8004853C(DVDFileInfo* fileInfo);                                  /* DVDClose */
void fn_800880CC(const JUTConsole* self, JUTConsoleType type);            /* JUTConsole::doDraw */
void fn_800892B4(JUTDbPrint* self, int x, int y, int width, int height);  /* JUTDbPrint::flush */
void fn_80088E64(JUTConsoleManager* self, JUTConsole* console);           /* JUTConsoleManager::setDirectConsole */
u8 fn_8008AFBC(JUTException* self, u32 address, u8 beginWithNewline);     /* JUTException::showMapInfo_subroutine */
void fn_8008C308(s32 timeout);                                            /* JUTException::waitTime */

typedef struct JUTMapFile {
    /* 0x00 */ const char* mPath;
    /* 0x04 */ JSUPtrLink mLink;
} JUTMapFile; // size 0x14

extern GXRenderModeObj lbl_80497194;  /* the exception screen's render mode */
extern JSUPtrList lbl_8052E894;       /* JUTException::sMapFileList */
extern JUTErrorHandler lbl_8053A904;  /* JUTException's user callback */
extern const char lbl_8053B880[5];    /* ".map" */

extern JKRHeap* lbl_8053A8A8;        /* JKRHeap::sSystemHeap */
extern JUTException* lbl_8053A900;   /* JUTException::sErrorManager */
extern JUTErrorHandler lbl_8053A908; /* JUTException's post user callback */
extern void* lbl_80499414[];         /* JUTException's vtable */

s32 fn_80045D44(struct OSThread* thread);                                     /* OSResumeThread */
void* fn_80085474(void* self, u32 stackSize, s32 messageCount, s32 priority); /* JKRThread's constructor */
void fn_8008A4C4(u32 enableBits);                                             /* JUTException::setFPException */

/* JUTException's constructor */
static inline JUTException* JUTException_ct(JUTException* self, JUTDirectPrint* directPrint) {
    fn_80085474(self, 0x4000, 0x10, 0);
    self->vtable = lbl_80499414;
    self->mDirectPrint = directPrint;
    OSSetErrorHandler(2, fn_8008A220);
    OSSetErrorHandler(3, fn_8008A220);
    OSSetErrorHandler(6, fn_8008A220);
    OSSetErrorHandler(5, fn_8008A220);
    OSSetErrorHandler(OS_ERROR_PROTECTION, fn_8008A220);
    fn_8008A4C4(0);
    lbl_8053A904 = NULL;
    lbl_8053A908 = NULL;
    self->mGamePad = NULL;
    self->mPadPort = -1;
    self->mPrintWaitTime0 = 10;
    self->mPrintWaitTime = 10;
    self->mTraceSuppress = -1;
    self->unk_0x98 = 0;
    self->mPrintFlags = 0x1F;
    return self;
}

void* OSGetArenaHi(void);
s32 fn_8006D828(const char* a, const char* b);     /* strcmp */
char* fn_8006D950(char* dst, const char* src);     /* strcat */
char* fn_8006D9C0(char* dst, const char* src);     /* strcpy */
void fn_8004C6F0(const GXRenderModeObj* mode);     /* VIConfigure */
void fn_8004CF18(void);                            /* VIFlush */
void fn_8004D048(void* frameBuffer);               /* VISetNextFrameBuffer */
void fn_8004D0C4(BOOL black);                      /* VISetBlack */
u32 fn_8004D140(void);                             /* VIGetRetraceCount */
void fn_80089C70(JUTDirectPrint* self, void* frameBuffer, u16 width, u16 height); /* JUTDirectPrint::changeFrameBuffer */
JUTExternalFB* fn_8008CA24(JUTExternalFB* self, GXRenderModeObj* mode, u16 gamma, void* buffer, u32 size);
/* JUTException::queryMapAddress_single */
u8 fn_8008C608(const char* mapPath, u32 address, s32 sectionId, u32* outAddr, u32* outSize, char* outLine,
               u32 lineLength, u8 print, u8 beginWithNewline);

/* JUTException::queryMapAddress */
u8 fn_8008C528(const char* mapPath, u32 address, s32 sectionId, u32* outAddr, u32* outSize, char* outLine,
               u32 lineLength, u8 print, u8 beginWithNewline);

typedef struct OSSectionInfo {
    /* 0x0 */ u32 offset; // bit 0: executable
    /* 0x4 */ u32 size;
} OSSectionInfo; // size 0x8

typedef struct OSModuleInfo {
    /* 0x00 */ u32 id;
    /* 0x04 */ struct OSModuleInfo* next;
    /* 0x08 */ struct OSModuleInfo* prev;
    /* 0x0C */ u32 numSections;
    /* 0x10 */ u32 sectionInfoOffset;
    /* 0x14 */ u32 nameOffset;
} OSModuleInfo; // only the start is declared

#define OS_MODULE_LIST_HEAD (*(OSModuleInfo**)0x800030C8)

/* search_name_part: the file name of a path, without its extension */
#pragma cplusplus on
extern "C" {
static inline void search_name_part(const u8* src, u8* dst, s32 dstLength) {
    const u8* p;
    s32 i;

    for (p = src; *p != 0; p++) {
        if (*p == '\\') {
            src = p;
        }
    }
    if (*src == '\\') {
        src++;
    }
    for (i = 0; *src != 0 && i < dstLength; i++) {
        if (*src == '.') {
            break;
        }
        *dst++ = *src++;
    }
    *dst = 0;
}
}
#pragma cplusplus reset

u32 PPCMfmsr(void);
void PPCMtmsr(u32 msr);
BOOL OSDisableInterrupts(void);
void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count);  /* OSInitMessageQueue */
BOOL fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags); /* OSReceiveMessage */
void* fn_8004BA50(void* callback);                                      /* VISetPreRetraceCallback */
void* fn_8004BA94(void* callback);                                      /* VISetPostRetraceCallback */
void* fn_8004D0BC(void);                                                /* VIGetCurrentFrameBuffer */

extern OSMessageQueue lbl_80499390; /* JUTException::sMessageQueue */
extern OSMessage lbl_80539D90[1];   /* JUTException::sMessageBuffer */
extern JUTException* lbl_8053A900;  /* JUTException::sErrorManager */

void fn_8008BE24(JUTException* self, u16 error, OSContext* context, u32 dsisr, u32 dar); /* JUTException::printContext */
void fn_8008C390(JUTException* self);                                                    /* JUTException::createFB */

static inline JSUPtrLink* JSUPtrList_getFirst(const JSUPtrList* self) {
    return self->mHead;
}

/* JUTDirectPrint::getManager */
static inline JUTDirectPrint* getManager(void) {
    return lbl_8053A8F8;
}

/* JUTDirectPrint::getCharColor */
static inline JUTColor getCharColor(const JUTDirectPrint* self) {
    return self->mCharColor;
}

/* JUTAssertion::flush_subroutine */
static inline u32 flush_subroutine(void) {
    if (lbl_8053A8D8 == 0) {
        return 0;
    }
    if (lbl_8053A8D8 != 0xFFFFFFFF) {
        lbl_8053A8D8--;
    }
    if (lbl_8053A8D8 < 5) {
        return 0;
    }
    return lbl_8053A8D8;
}

/* JUTAssertion::flushMessage_dbPrint */
#pragma cplusplus on
extern "C" void fn_80087AC0(void) {
    if (flush_subroutine() != 0 && lbl_80539D88 == TRUE) {
        JUTDirectPrint* print = getManager();
        JUTColor color = getCharColor(print);

        fn_80089E44(print, JUTColor(255, 200, 200, 255));
        fn_80089CA4(print, 16, 16, lbl_804BA070);
        fn_80089CA4(print, 16, 24, lbl_804BA0B0);
        fn_80089E44(print, color);
    }
}

extern "C" void fn_80087BAC(void) {
    if (flush_subroutine() != 0 && lbl_80539D88 == TRUE && lbl_8053A8F0 != 0) {
        JUTFont* font = lbl_8053A8F0->mFont;

        if (font != 0) {
            u8 color = ((fn_8004D140() & 0x3C) << 2) | 0xF;

            font->setGX();
            fn_8008CCB8(font, JUTColor(255, color, color, 255));
            drawString(font, 30, 36, lbl_804BA070, true);
            drawString(font, 30, 54, lbl_804BA0B0, true);
        }
    }
}

extern "C" {
void* fn_80083868(u32 size, int alignment, JKRHeap* heap);                                  /* JKRHeap::alloc */
JUTConsole* fn_80087EE0(JUTConsole* self, u32 columns, u32 maxLines, bool param_3);         /* JUTConsole::JUTConsole */
u32 fn_80088050(u32 columns, u32 maxLines);                     /* JUTConsole::getObjectSizeFromBufferSize */
u32 fn_80088060(u32 objectSize, u32 columns);                   /* JUTConsole::getLineFromObjectSize */
void fn_80088070(JUTConsole* self);                             /* JUTConsole::clear */
void fn_80088BE4(JUTConsoleManager* self, JUTConsole* console); /* JUTConsoleManager::appendConsole */
}

/* JKRAllocFromHeap */
static inline void* allocFromHeap(JKRHeap* heap, u32 size, int alignment) {
    return fn_80083868(size, alignment, heap);
}

/* JUTConsole::create */
extern "C" JUTConsole* fn_80087DC0(u32 columns, u32 maxLines, JKRHeap* heap) {
    JUTConsole* console;
    JUTConsoleManager* manager = lbl_8053A8E0;
    u8* buffer = (u8*)allocFromHeap(heap, fn_80088050(columns, maxLines), 0);

    console = (JUTConsole*)buffer;
    if (console != 0) {
        console = fn_80087EE0(console, columns, maxLines, true);
    }
    console->mBuffer = buffer + sizeof(JUTConsole);
    fn_80088070(console);
    fn_80088BE4(manager, console);
    return console;
}

/* JUTConsole::create, in a given buffer */
extern "C" JUTConsole* fn_80087E48(u32 columns, void* buffer, u32 bufferSize) {
    JUTConsole* console;
    JUTConsoleManager* manager = lbl_8053A8E0;
    u32 maxLines = fn_80088060(bufferSize, columns);

    console = (JUTConsole*)buffer;
    if (console != 0) {
        console = fn_80087EE0(console, columns, maxLines, false);
    }
    console->mBuffer = (u8*)buffer + sizeof(JUTConsole);
    fn_80088070(console);
    fn_80088BE4(manager, console);
    return console;
}

#pragma cplusplus on
extern "C" JUTConsole* fn_80087EE0(JUTConsole* self, u32 columns, u32 maxLines, bool param_3) {
    fn_8007E6F4(self);
    self->vtable = lbl_804990B8;
    self->mListNode.mNext = 0;
    self->mListNode.mPrev = 0;
    self->unk_0x5C.set(0xFFFFFFFF);
    self->unk_0x60.set(0xFFFFFFFF);
    self->unk_0x2C = param_3;
    self->mColumns = columns;
    self->mMaxLines = maxLines;
    setPosition(self, 30, 50);
    setHeight(self, 20);
    self->mFont = 0;
    setVisible(self, true);
    self->unk_0x69 = 0;
    self->unk_0x6A = 0;
    self->unk_0x6B = 0;
    setOutput(self, 1);
    self->unk_0x5C.set(0, 0, 0, 100);
    self->unk_0x60.set(0, 0, 0, 230);
    self->unk_0x64 = 8;
    return self;
}
#pragma cplusplus reset

#pragma cplusplus reset

/* JUTConsole::~JUTConsole */
JUTConsole* fn_80087FE0(JUTConsole* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804990B8;
        fn_80088C54(lbl_8053A8E0, self);
        fn_8007E75C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* JUTConsole::getObjectSizeFromBufferSize */
u32 fn_80088050(u32 columns, u32 maxLines) {
    return (columns + 2) * maxLines + sizeof(JUTConsole);
}

/* JUTConsole::getLineFromObjectSize */
/* fn_8008C944 (JUTException) calls this from another file in the original: drop dont_inline after a split. */
#pragma dont_inline on
u32 fn_80088060(u32 objectSize, u32 columns) {
    return (objectSize - sizeof(JUTConsole)) / (columns + 2);
}
#pragma dont_inline reset

/* JUTConsole::clear */
void fn_80088070(JUTConsole* self) {
    u32 i;

    self->mViewLine = 0;
    self->mFirstLine = 0;
    self->mCurrentLine = 0;
    self->mCurrentColumn = 0;
    for (i = 0; i < self->mMaxLines; i++) {
        setLineAttr(self, i, 0);
    }
    setLineAttr(self, 0, 0xFF);
    *getLinePtr(self, 0) = 0;
}

extern u8 lbl_80499520[];
extern u8 lbl_80499548[];

void* dtor_80088628(void** self, s16 shouldDelete) {
    if (self != NULL) {
        *self = lbl_80499520;
        if (self != NULL) {
            *self = lbl_80499548;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_80088A10(JUTConsole* self, const char* format, va_list args);

/* JUTConsole::nextIndex */
static inline s32 nextIndex(const JUTConsole* self, s32 index) {
    return ++index >= (s32)self->mMaxLines ? 0 : index;
}

/* JUTConsole::diffIndex */
static inline s32 diffIndex(const JUTConsole* self, s32 from, s32 to) {
    s32 diff = to - from;

    return diff >= 0 ? diff : diff + self->mMaxLines;
}

/* JUTConsole::print_f */
void fn_80088684(JUTConsole* self, const char* format, ...) {
    va_list args;

    va_start(args, format);
    fn_80088A10(self, format, args);
    va_end(args);
}

#pragma cplusplus on
extern "C" void fn_80088710(JUTConsole* self, const char* string) {
    if (self->mOutput & 1) {
        const u8* src = (const u8*)string;
        u8* dst = self->getLinePtr(self->mCurrentLine) + self->mCurrentColumn;

        while (*src != 0) {
            if (self->unk_0x6A && self->mFirstLine == nextIndex(self, self->mCurrentLine)) {
                break;
            }
            if (*src == '\n') {
                src++;
                self->mCurrentColumn = self->mColumns;
            } else if (*src == '\t') {
                src++;
                while (self->mCurrentColumn < self->mColumns) {
                    *dst++ = ' ';
                    self->mCurrentColumn++;
                    if (self->mCurrentColumn % self->unk_0x64 == 0) {
                        break;
                    }
                }
            } else if (self->mFont != NULL && self->mFont->isLeadByte(*src)) {
                if (self->mCurrentColumn + 1 < self->mColumns) {
                    u8 lead = *src++;
                    u8 trail = *src++;

                    *dst++ = lead;
                    *dst++ = trail;
                    self->mCurrentColumn++;
                    self->mCurrentColumn++;
                } else {
                    *dst++ = 0;
                    self->mCurrentColumn++;
                }
            } else {
                *dst++ = *src++;
                self->mCurrentColumn++;
            }

            if (self->mCurrentColumn < self->mColumns) {
                continue;
            }
            *dst = 0;
            self->mCurrentLine = nextIndex(self, self->mCurrentLine);
            self->mCurrentColumn = 0;
            setLineAttr(self, self->mCurrentLine, 0xFF);
            dst = self->getLinePtr(self->mCurrentLine);
            *dst = 0;

            s32 shownLines = diffIndex(self, self->mViewLine, self->mCurrentLine);
            if (shownLines == self->mHeight) {
                self->mViewLine = nextIndex(self, self->mViewLine);
            }
            if (self->mCurrentLine == self->mFirstLine) {
                self->mFirstLine = nextIndex(self, self->mFirstLine);
            }
            if (self->mCurrentLine == self->mViewLine) {
                self->mViewLine = nextIndex(self, self->mViewLine);
            }
            if (self->unk_0x6B) {
                break;
            }
        }
        *dst = 0;
    }
}
#pragma cplusplus reset

/* JUTConsole::print_f_va */
void fn_80088A10(JUTConsole* self, const char* format, va_list args) {
    char buffer[1024];

    fn_8006B4E8(buffer, sizeof(buffer), format, args);
    fn_80088710(self, buffer);
}

/* JUTConsole::scroll */
void fn_80088A58(JUTConsole* self, s32 amount) {
    if (amount < 0) {
        s32 limit = -diffIndex(self, self->mFirstLine, self->mViewLine);

        if (amount < limit) {
            amount = limit;
        }
    } else if (amount > 0) {
        if (diffIndex(self, self->mFirstLine, self->mCurrentLine) + 1U <= self->mHeight) {
            amount = 0;
        } else {
            s32 limit = diffIndex(self, self->mViewLine, self->mCurrentLine) - self->mHeight + 1;

            if (amount > limit) {
                amount = limit;
            }
        }
    }
    self->mViewLine += amount;
    if (self->mViewLine < 0) {
        self->mViewLine += self->mMaxLines;
    }
    if (self->mViewLine >= self->mMaxLines) {
        self->mViewLine -= self->mMaxLines;
    }
}

s32 fn_80088B34(const JUTConsole* self) {
    return diffIndex(self, self->mFirstLine, self->mCurrentLine);
}

s32 fn_80088B58(const JUTConsole* self) {
    return diffIndex(self, self->mFirstLine, self->mViewLine);
}

#pragma cplusplus on
extern "C" void fn_80088B7C(JKRHeap* heap) {
    if (heap == NULL) {
        heap = lbl_8053A8AC;
    }
    lbl_8053A8E0 = new (heap, 0) JUTConsoleManager();
}

#pragma cplusplus on
extern "C" void fn_80088BE4(JUTConsoleManager* self, JUTConsole* console) {
    self->mConsoleList.Push_back(console);
    if (self->mActiveConsole == NULL) {
        self->mActiveConsole = console;
    }
}

#pragma cplusplus on
extern "C" void fn_80088C54(JUTConsoleManager* self, JUTConsole* console) {
    if (self->mActiveConsole == console) {
        if (self->mConsoleList.mCount <= 1) {
            self->mActiveConsole = 0;
        } else {
            self->mActiveConsole =
                console != &self->mConsoleList.back()
                    ? const_cast<JUTConsole*>(TConsoleLinkList::Element_toValue(console->mListNode.getNext()))
                    : &self->mConsoleList.front();
        }
    }
    if (fn_80088FA0() == console) {
        fn_80088F98(0);
    }
    if (fn_80088F90() == console) {
        fn_80088F88(0);
    }
    fn_800879A0(&self->mConsoleList, TConsoleLinkList::Element_toNode(console));
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80088D1C(const JUTConsoleManager* self) {
    const JUTConsole* console;
    const JUTConsole* activeConsole = self->mActiveConsole;
    TConsoleLinkList::const_iterator iter = self->mConsoleList.begin();
    TConsoleLinkList::const_iterator end = self->mConsoleList.end();

    for (; iter != end; ++iter) {
        console = &*iter;
        if (console != activeConsole) {
            fn_800880CC(console, JUTConsoleType_INACTIVE);
        }
    }
    if (self->mActiveConsole != NULL) {
        fn_800880CC(self->mActiveConsole, JUTConsoleType_ACTIVE);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
/* JUTException calls these two from another file in the original: drop auto_inline after a split. */
#pragma auto_inline off
void fn_80088DE8(const JUTConsoleManager* self, u8 waitRetrace) {
    if (self->mDirectConsole != NULL) {
        if (waitRetrace) {
            BOOL interrupts = OSEnableInterrupts();
            u32 retraceCount = fn_8004D140();

            while (retraceCount == fn_8004D140()) {
            }
            OSRestoreInterrupts(interrupts);
        }
        fn_800880CC(self->mDirectConsole, JUTConsoleType_DIRECT);
    }
}

extern "C" void fn_80088E64(JUTConsoleManager* self, JUTConsole* console) {
    if (self->mDirectConsole != NULL) {
        fn_80088BE4(self, self->mDirectConsole);
    }
    if (console != NULL) {
        fn_80088C54(self, console);
    }
    self->mDirectConsole = console;
}
#pragma auto_inline reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

/* JUTSetReportConsole */
void fn_80088F88(JUTConsole* console) {
    lbl_8053A8E4 = console;
}

JUTConsole* fn_80088F90(void) {
    return lbl_8053A8E4;
}

/* JUTSetWarningConsole */
extern JUTConsole* lbl_8053A8E8; /* the warning console */

void fn_80088F98(JUTConsole* console) {
    lbl_8053A8E8 = console;
}

JUTConsole* fn_80088FA0(void) {
    return lbl_8053A8E8;
}

void fn_80088FA8(const char* format, ...) {
    JUTConsole* console = lbl_8053A8E4;
    va_list args;
    char buffer[256];

    va_start(args, format);
    if (console == NULL) {
        fn_8006B4E8(buffer, sizeof(buffer), format, args);
    } else if (console->mOutput & 3) {
        fn_8006B4E8(buffer, sizeof(buffer), format, args);
        fn_80088710(lbl_8053A8E4, buffer);
    }
    va_end(args);
}

void fn_80089084(const char* message) {
    fn_80088FA8(lbl_8053B7D0, message);
}

void fn_800890B0(const char* format, ...);
void fn_800890B0(const char* format, ...) {
    JUTConsole* console = lbl_8053A8E4;
    va_list args;
    char buffer[256];

    va_start(args, format);
    if (console == NULL) {
        fn_8006B4E8(buffer, sizeof(buffer), format, args);
    } else if (console->mOutput & 3) {
        fn_8006B4E8(buffer, sizeof(buffer), format, args);
        fn_80088710(lbl_8053A8E4, buffer);
    }
    va_end(args);
}

void fn_8008918C(const char* message) {
    fn_80088FA8(lbl_8053B7D0, message);
}

#pragma cplusplus on
extern "C" {
void* fn_800937B0(void* self, f32 x, f32 y, f32 width, f32 height, f32 far, f32 near); /* J2DOrthoGraph::J2DOrthoGraph */
void fn_80093894(void* self);                                                          /* J2DOrthoGraph::setPort */
void fn_8008CCB8(JUTFont* self, JUTColor color);                                       /* JUTFont::setCharColor */
void fn_80089428(JUTDbPrint* self, int x, int y, int length, const char* string);      /* JUTDbPrint::drawString */
}

/* A J2DOrthoGraph on the stack: its constructor and inline destructor, with the vtables by address */
struct J2DStackOrthoGraph {
    J2DStackOrthoGraph(f32 x, f32 y, f32 width, f32 height, f32 far, f32 near) {
        fn_800937B0(this, x, y, width, height, far, near);
    }
    ~J2DStackOrthoGraph() {
        vtable = lbl_80499520;
        vtable = lbl_80499548;
    }

    void setPort() { fn_80093894(this); }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0xD0];
}; // size 0xD4

extern "C" JUTDbPrint* fn_800891B8(JUTFont* font, JKRHeap* heap) {
    if (lbl_8053A8F0 == NULL) {
        JUTDbPrint* debugPrint;

        if (heap == NULL) {
            heap = lbl_8053A8AC;
        }
        debugPrint = (JUTDbPrint*)fn_80084370(sizeof(JUTDbPrint));
        if (debugPrint != NULL) {
            debugPrint->mColor.set(0xFFFFFFFF);
            debugPrint->mFont = font;
            debugPrint->mFirst = 0;
            debugPrint->mHeap = heap != NULL ? heap : lbl_8053A8AC;
            debugPrint->mColor.set(255, 255, 255, 255);
            debugPrint->mVisible = TRUE;
        }
        lbl_8053A8F0 = debugPrint;
    }
    return lbl_8053A8F0;
}
#pragma cplusplus reset

JUTFont* fn_80089264(JUTDbPrint* self, JUTFont* font) {
    JUTFont* oldFont = self->mFont;

    if (font != NULL) {
        self->mFont = font;
    }
    return oldFont;
}

void fn_8008927C(JUTDbPrint* self) {
    fn_800892B4(self, 0, 0, JUTVideo_getFbWidth(lbl_8053A980), JUTVideo_getEfbHeight(lbl_8053A980));
}

#pragma cplusplus on
extern "C" void fn_800892B4(JUTDbPrint* self, int x, int y, int width, int height) {
    JUTDbPrintEntry** prev = &self->mFirst;
    JUTDbPrintEntry* entry = self->mFirst;

    if (self->mFont != 0 && entry != 0) {
        J2DStackOrthoGraph graph(x, y, width, height, -1.0f, 1.0f);

        graph.setPort();
        self->mFont->setGX();
        fn_8008CCB8(self->mFont, self->mColor);
        while (entry != 0) {
            if (self->mVisible) {
                fn_80089428(self, entry->mX, entry->mY, entry->mLength, entry->mString);
            }
            if (--entry->mDuration <= 0) {
                JUTDbPrintEntry* next = entry->mNext;

                fn_800838F4(entry, self->mHeap);
                *prev = next;
                entry = next;
            } else {
                prev = &entry->mNext;
                entry = entry->mNext;
            }
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80089428(JUTDbPrint* self, int x, int y, int length, const char* string) {
    JUTFont* font = self->mFont;

    fn_8008CD70(font, x, y, font->getWidth(), font->getHeight(), string, length, true);
}
#pragma cplusplus reset

JUTDirectFile* fn_80089510(JUTDirectFile* self) {
    self->mLength = 0;
    self->mPos = 0;
    self->mToRead = 0;
    self->mSectorStart = (u8*)(((u32)self->mSectorBuffer + 31) & ~31);
    self->mIsOpen = FALSE;
    return self;
}

JUTDirectFile* fn_80089534(JUTDirectFile* self, s16 shouldDelete) {
    if (self != NULL) {
        self->mIsOpen = FALSE;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

BOOL fn_80089578(JUTDirectFile* self, const char* path) {
    BOOL interrupts;
    BOOL opened;

    if (path == NULL) {
        return FALSE;
    }
    interrupts = OSEnableInterrupts();
    opened = fn_80048474(path, &self->mFileInfo);
    OSRestoreInterrupts(interrupts);
    if (!opened) {
        self->mIsOpen = FALSE;
        return FALSE;
    }
    interrupts = OSEnableInterrupts();
    self->mLength = self->mFileInfo.length;
    OSRestoreInterrupts(interrupts);
    self->mPos = 0;
    self->mIsOpen = TRUE;
    return TRUE;
}

BOOL fn_80048784(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, void* callback, s32 prio); /* DVDReadAsyncPrio */
s32 fn_8004A9EC(const DVDFileInfo* fileInfo); /* DVDGetCommandBlockStatus */

/* JUTDirectFile::fetch32byte */
static inline s32 JUTDirectFile_fetch32byte(JUTDirectFile* self) {
    BOOL interrupts;
    BOOL result;

    self->mToRead = self->mLength - (self->mPos & ~31);
    if (self->mToRead > 0x800) {
        self->mToRead = 0x800;
    }
    interrupts = OSEnableInterrupts();
    result = fn_80048784(&self->mFileInfo, self->mSectorStart, (self->mToRead + 31) & ~31, self->mPos & ~31, NULL, 2);
    OSRestoreInterrupts(interrupts);
    if (!result) {
        return -1;
    }
    interrupts = OSEnableInterrupts();
    while (fn_8004A9EC(&self->mFileInfo) != 0) {
    }
    OSRestoreInterrupts(interrupts);
    return self->mToRead;
}

void fn_80089620(JUTDirectFile* self) {
    if (self->mIsOpen) {
        BOOL interrupts = OSEnableInterrupts();

        fn_8004853C(&self->mFileInfo);
        OSRestoreInterrupts(interrupts);
        self->mIsOpen = FALSE;
    }
}

s32 fn_80089680(JUTDirectFile* self, void* buffer, s32 length) {
    s32 maxLength;
    u8* dst;
    s32 read;

    if (!self->mIsOpen) {
        return -1;
    }
    if (length == 0) {
        return 0;
    }
    if (length == 1) {
        return 1;
    }
    if (buffer == NULL) {
        return -1;
    }
    if (self->mPos >= self->mLength) {
        return -1;
    }
    dst = buffer;
    maxLength = length - 1;
    read = 0;
    while (self->mPos < self->mLength) {
        u32 offset;
        u32 size;
        BOOL foundNewline;
        u32 i;

        if (self->mToRead == 0 && JUTDirectFile_fetch32byte(self) < 0) {
            return -1;
        }
        offset = self->mPos & 0x7FF;
        size = self->mToRead - offset;
        if (read + size > maxLength) {
            size = length - read - 1;
        }
        foundNewline = FALSE;
        for (i = 0; i < size; i++) {
            s32 chr = self->mSectorStart[offset++];

            *dst++ = chr;
            if (chr == '\n') {
                foundNewline = TRUE;
                size = i + 1;
                break;
            }
        }
        if (offset >= 0x800) {
            self->mToRead = 0;
        }
        if (foundNewline == TRUE) {
            read += size;
            *dst = 0;
            self->mPos += size;
            break;
        }
        read += size;
        self->mPos += size;
        if (read >= maxLength) {
            *dst = 0;
            break;
        }
    }
    if (self->mPos >= self->mLength) {
        *dst = 0;
    }
    return read;
}

#pragma cplusplus on
extern "C" JUTDirectPrint* fn_800898B0(void) {
    if (lbl_8053A8F8 == 0) {
        JUTDirectPrint* print = (JUTDirectPrint*)fn_80084370(sizeof(JUTDirectPrint));

        if (print != 0) {
            print->mCharColor.set(0xFFFFFFFF);
            fn_80089C70(print, 0, 0, 0);
            fn_80089E74(print, 255, 255, 255);
        }
        lbl_8053A8F8 = print;
    }
    return lbl_8053A8F8;
}
#pragma cplusplus reset

/* JUTDirectPrint's tables */
typedef struct JUTDirectPrintData {
    /* 0x000 */ u8 asciiTable[128];
    /* 0x080 */ u32 fontData[64];  /* characters below 100: 5 per group of 7 rows, 6 bits wide */
    /* 0x180 */ u32 fontData2[77]; /* characters from 100 */
    /* 0x2B4 */ u32 twiceBit[4];   /* doubles the bits of a pixel pair */
} JUTDirectPrintData; // size 0x2C4

extern JUTDirectPrintData lbl_804990C8;

void fn_80089924(JUTDirectPrint* self, s32 x, s32 y, s32 width, s32 height) {
    u16* pixel;
    s32 i;
    s32 j;

    if (self->mFrameBuffer == NULL) {
        return;
    }
    if (self->mFbWidth > 400) {
        x <<= 1;
        width <<= 1;
    }
    if (self->mFbHeight > 300) {
        y <<= 1;
        height <<= 1;
    }
    pixel = self->mFrameMemory + self->mStride * y + x;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            *pixel++ = 0x1080;
        }
        pixel += self->mStride - width;
    }
}

void fn_80089A1C(JUTDirectPrint* self, s32 x, s32 y, s32 code) {
    JUTDirectPrintData* tables = &lbl_804990C8;
    s32 codepoint = (code >= 100) ? code - 100 : code;
    s32 column = (codepoint % 5) * 6;
    s32 row = (codepoint / 5) * 7;
    const u32* font;
    const u32* line;
    s32 scaleX;
    s32 scaleY;
    u16* pixel;
    s32 i;
    s32 j;

    font = tables->fontData2;
    font += row;
    if (code < 100) {
        font = tables->fontData;
        font += row;
    }
    line = font;
    scaleX = (self->mFbWidth < 400) ? 1 : 2;
    scaleY = (self->mFbHeight < 300) ? 1 : 2;
    pixel = self->mFrameMemory + self->mStride * y * scaleY + x * scaleX;

    for (i = 0; i < 7; i++) {
        u32 data = *line++ << column;

        if (scaleX == 1) {
            data = (data & 0xFC000000) >> 1;
        } else {
            const u32* twiceBit = tables->twiceBit;

            data = twiceBit[(data >> 26) & 3] | (twiceBit[(data >> 28) & 3] << 4) | (twiceBit[(data >> 30) & 3] << 8);
            data <<= 19;
        }

        for (j = 0; j < scaleX * 6; j += 2) {
            s32 cb = (data & 0x40000000) ? self->mCharColorCb2 : 0x40;
            s32 cbPrev = (data & 0x80000000) ? self->mCharColorCb4 : 0x20;
            s32 cbNext = (data & 0x20000000) ? self->mCharColorCb4 : 0x20;
            s32 luma = (data & 0x40000000) ? self->mCharColorY : 0;
            u16 value = luma | (cb + cbPrev + cbNext);
            s32 cr;
            s32 crPrev;
            s32 crNext;

            pixel[0] = value;
            if (scaleY > 1) {
                pixel[self->mStride] = value;
            }

            cr = (data & 0x20000000) ? self->mCharColorCr2 : 0x40;
            crPrev = (data & 0x40000000) ? self->mCharColorCr4 : 0x20;
            crNext = (data & 0x10000000) ? self->mCharColorCr4 : 0x20;
            luma = (data & 0x20000000) ? self->mCharColorY : 0;
            value = luma | (cr + crPrev + crNext);
            pixel[1] = value;
            if (scaleY > 1) {
                pixel[self->mStride + 1] = value;
            }

            data <<= 2;
            pixel += 2;
        }
        pixel += self->mStride * scaleY - scaleX * 6;
    }
}

void fn_80089C70(JUTDirectPrint* self, void* frameBuffer, u16 width, u16 height) {
    self->mFrameBuffer = frameBuffer;
    self->mFrameMemory = frameBuffer;
    self->mFbWidth = width;
    self->mFbHeight = height;
    self->mStride = (width + 15) & ~15;
    self->mFbSize = self->mStride * self->mFbHeight * 2;
}

void fn_80040F90(void* addr, u32 size);                         /* DCStoreRange */
void fn_80089A1C(JUTDirectPrint* self, s32 x, s32 y, s32 code); /* JUTDirectPrint::drawChar */

/* JUTDirectPrint::printSub */
static inline void JUTDirectPrint_printSub(JUTDirectPrint* self, u16 x, u16 y, const char* format, va_list args) {
    char buffer[256];
    s32 length;
    u16 startX;
    char* ptr;

    if (self->mFrameMemory == NULL) {
        return;
    }
    length = fn_8006B4E8(buffer, sizeof(buffer), format, args);
    startX = x;
    if (length > 0) {
        for (ptr = buffer; length > 0; length--, ptr++) {
            s32 code = lbl_804990C8.asciiTable[*ptr & 0x7F];

            if (code == 0xFE) {
                x = startX;
                y += 7;
            } else if (code == 0xFD) {
                x = x + 48 - (x - startX + 47) % 48;
            } else {
                if (code != 0xFF) {
                    fn_80089A1C(self, x, y, code);
                }
                x += 6;
            }
        }
    }
    fn_80040F90(self->mFrameMemory, self->mFbSize);
}

void fn_80089CA4(JUTDirectPrint* self, u16 x, u16 y, char* string) {
    fn_80089CD0(self, x, y, lbl_8053B7E8, string);
}

void fn_80089CD0(JUTDirectPrint* self, u16 x, u16 y, const char* format, ...) {
    if (self->mFrameMemory != NULL) {
        va_list args;

        va_start(args, format);
        JUTDirectPrint_printSub(self, x, y, format, args);
    }
}

#pragma cplusplus on
extern "C" void fn_80089E44(JUTDirectPrint* self, JUTColor color) {
    fn_80089E74(self, color.r, color.g, color.b);
}

#pragma cplusplus off
void fn_80089E74(JUTDirectPrint* self, u8 r, u8 g, u8 b) {
    int y, cb, cr;

    self->mCharColor.r = r;
    self->mCharColor.g = g;
    self->mCharColor.b = b;
    self->mCharColor.a = 0xFF;

    y = 0.257 * (int)r + 0.504 * (int)g + 0.098 * (int)b + 16.0;
    cb = -0.148 * (int)r - 0.291 * (int)g + 0.439 * (int)b + 128.0;
    cr = 0.439 * (int)r - 0.368 * (int)g - 0.071 * (int)b + 128.0;

    self->mCharColorY = (y & 0xFF) << 8;
    self->mCharColorCb = cb;
    self->mCharColorCb2 = (u16)cb / 2;
    self->mCharColorCb4 = (u16)cb / 4;
    self->mCharColorCr = cr;
    self->mCharColorCr2 = (u16)cr / 2;
    self->mCharColorCr4 = (u16)cr / 4;
}
#pragma cplusplus reset
extern "C" JUTException* fn_80089FF0(JUTDirectPrint* directPrint) {
    if (lbl_8053A900 == 0) {
        JUTException* exception = (JUTException*)fn_8008440C(sizeof(JUTException), lbl_8053A8A8, 0);

        if (exception != 0) {
            JUTException_ct(exception, directPrint);
        }
        lbl_8053A900 = exception;
        fn_80045D44(exception->mThreadRecord);
    }
    return lbl_8053A900;
}

#pragma cplusplus on
#pragma dont_inline on
extern "C" void* fn_8008A100(JUTException* self) {
    OSMessage message;

    PPCMtmsr(PPCMfmsr() & ~0x900); /* MSR_FE0 | MSR_FE1 */
    fn_80042EBC(&lbl_80499390, lbl_80539D90, 1);
    while (true) {
        fn_80042FE4(&lbl_80499390, &message, OS_MESSAGE_BLOCK);
        fn_8004BA50(NULL);
        fn_8004BA94(NULL);

        JUTExceptionCallbackObject* object = (JUTExceptionCallbackObject*)message;
        JUTErrorHandler handler = object->mErrorHandler;
        u16 error = object->mError;
        OSContext* context = object->mContext;
        u32 dsisr = object->mDsisr;
        u32 dar = object->mDar;

        if (error < 17) {
            self->mStackPointer = (u32*)context->gpr[1];
        }
        self->mFrameMemory = (JUTExternalFB*)fn_8004D0BC();
        if (self->mFrameMemory == NULL) {
            fn_8008C390(lbl_8053A900);
        }
        fn_80089C70(lbl_8053A900->mDirectPrint, self->mFrameMemory, lbl_8053A900->mDirectPrint->mFbWidth,
                    lbl_8053A900->mDirectPrint->mFbHeight);
        if (handler != NULL) {
            handler(error, context, dsisr, dar);
        }
        OSDisableInterrupts();
        self->mFrameMemory = (JUTExternalFB*)fn_8004D0BC();
        fn_80089C70(lbl_8053A900->mDirectPrint, self->mFrameMemory, lbl_8053A900->mDirectPrint->mFbWidth,
                    lbl_8053A900->mDirectPrint->mFbHeight);
        fn_8008BE24(lbl_8053A900, error, context, dsisr, dar);
    }
}
#pragma dont_inline reset
#pragma cplusplus reset

#pragma cplusplus reset

extern OSMessageQueue lbl_80499390;             /* JUTException::sMessageQueue */
extern JUTExceptionCallbackObject lbl_804BA1B0; /* exCallbackObject */
extern u32 lbl_8053A918;                        /* JUTException::msr */
extern u32 lbl_8053A91C;                        /* JUTException::fpscr */

s32 OSEnableScheduler(void);
void fn_80041E08(OSContext* context);                                  /* OSFillFPUContext */
BOOL fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags); /* OSSendMessage */
void fn_8004323C(u32 chan, void* addr, u32 nBytes, u32 control);       /* OSProtectRange */
void fn_800457E0(void);                                                /* OSYieldThread */

/* JUTException::errorHandler */
void fn_8008A220(u16 error, OSContext* context, u32 dsisr, u32 dar) {
    lbl_8053A918 = PPCMfmsr();
    lbl_8053A91C = context->fpscr;
    fn_80041E08(context);
    OSSetErrorHandler(error, NULL);
    if (error == OS_ERROR_PROTECTION) {
        fn_8004323C(0, NULL, 0, OS_PROTECT_CONTROL_RDWR);
        fn_8004323C(1, NULL, 0, OS_PROTECT_CONTROL_RDWR);
        fn_8004323C(2, NULL, 0, OS_PROTECT_CONTROL_RDWR);
        fn_8004323C(3, NULL, 0, OS_PROTECT_CONTROL_RDWR);
    }
    lbl_804BA1B0.mErrorHandler = lbl_8053A904;
    lbl_804BA1B0.mError = error;
    lbl_804BA1B0.mContext = context;
    lbl_804BA1B0.mDsisr = dsisr;
    lbl_804BA1B0.mDar = dar;
    fn_80042F1C(&lbl_80499390, &lbl_804BA1B0, OS_MESSAGE_BLOCK);
    OSEnableScheduler();
    fn_800457E0();
}

struct OSThread;
void OSReport(const char* msg, ...);
void fn_80041FB4(const char* file, int line, const char* msg, ...); /* OSPanic */
OSContext* fn_80041848(void);                                       /* OSGetCurrentContext */
u32 fn_800419AC(void);                                              /* OSGetStackPointer */
struct OSThread* fn_80045214(void);                                 /* OSGetCurrentThread */
s32 fn_80045FCC(struct OSThread* thread);                           /* OSSuspendThread */
extern OSContext lbl_804BA1D0;     /* the context panic_f reports */

#pragma readonly_strings on

/* JUTException::sCpuExpName */
const char* lbl_804993D0[17] = {
    "SYSTEM RESET",
    "MACHINE CHECK",
    "DSI",
    "ISI",
    "EXTERNAL INTERRUPT",
    "ALIGNMENT",
    "PROGRAM",
    "FLOATING POINT",
    "DECREMENTER",
    "SYSTEM CALL",
    "TRACE",
    "PERFORMACE MONITOR",
    "BREAK POINT",
    "SYSTEM INTERRUPT",
    "THERMAL INTERRUPT",
    "PROTECTION",
    "FLOATING POINT",
};

void fn_8008A324(const char* file, int line, const char* format, ...) {
    va_list args;
    char buffer[256];

    va_start(args, format);
    fn_8006B4E8(buffer, sizeof(buffer) - 1, format, args);
    va_end(args);
    if (lbl_8053A900 == NULL) {
        fn_80041FB4(file, line, buffer);
    }
    memcpy(&lbl_804BA1D0, fn_80041848(), sizeof(OSContext));
    lbl_8053A900->mStackPointer = (u32*)fn_800419AC();
    lbl_804BA1B0.mErrorHandler = lbl_8053A904;
    lbl_804BA1B0.mError = 255;
    lbl_804BA1B0.mContext = &lbl_804BA1D0;
    lbl_804BA1B0.mDsisr = 0;
    lbl_804BA1B0.mDar = 0;
    if (lbl_8053A914 == NULL || (lbl_8053A914 != NULL && (lbl_8053A914->mOutput & 2) == 0)) {
        OSReport("%s in \"%s\" on line %d\n", buffer, file, line);
    }
    if (lbl_8053A914 != NULL) {
        fn_80088684(lbl_8053A914, "%s in \"%s\" on line %d\n", buffer, file, line);
    }
    fn_80042F1C(&lbl_80499390, &lbl_804BA1B0, OS_MESSAGE_BLOCK);
    fn_80045FCC(fn_80045214());
}

#pragma cplusplus on
extern "C" void fn_8008A4C4(u32 enableBits) {
    lbl_80539C10 = enableBits;
    if (enableBits != 0) {
        OSSetErrorHandler(16, fn_8008A220);
    } else {
        OSSetErrorHandler(16, 0);
    }
}
#pragma cplusplus reset

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

static inline int fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7F800000) {
        case 0x7F800000:
            if (*(s32*)&x & 0x007FFFFF) {
                return FP_NAN;
            } else {
                return FP_INFINITE;
            }
            break;
        case 0:
            if (*(s32*)&x & 0x007FFFFF) {
                return FP_SUBNORMAL;
            } else {
                return FP_ZERO;
            }
            break;
    }
    return FP_NORMAL;
}

/* JUTException::showFloatSub */
static void JUTException_showFloatSub(int index, f32 value) {
    if (fpclassifyf(value) == FP_NAN) {
        fn_80088684(lbl_8053A914, "F%02d: Nan      ", index);
    } else if (fpclassifyf(value) == FP_INFINITE) {
        /* the original prints the signs the wrong way round */
        if (*(u8*)&value & 0x80) {
            fn_80088684(lbl_8053A914, "F%02d:+Inf     ", index);
        } else {
            fn_80088684(lbl_8053A914, "F%02d:-Inf     ", index);
        }
    } else if (0.0f == value) {
        fn_80088684(lbl_8053A914, "F%02d: 0.0      ", index);
    } else {
        fn_80088684(lbl_8053A914, "F%02d:%+.3E", index, value);
    }
}

/* JUTException::showFloat */
void fn_8008A50C(JUTException* self, OSContext* context) {
    int i;

    if (lbl_8053A914 == NULL) {
        return;
    }
    fn_80088710(lbl_8053A914, "-------------------------------- FPR\n");
    for (i = 0; i < 10; i++) {
        JUTException_showFloatSub(i, context->fpr[i]);
        fn_80088710(lbl_8053A914, " ");
        JUTException_showFloatSub(i + 11, context->fpr[i + 11]);
        fn_80088710(lbl_8053A914, " ");
        JUTException_showFloatSub(i + 22, context->fpr[i + 22]);
        fn_80088710(lbl_8053A914, "\n");
    }
    JUTException_showFloatSub(10, context->fpr[10]);
    fn_80088710(lbl_8053A914, " ");
    JUTException_showFloatSub(21, context->fpr[21]);
    fn_80088710(lbl_8053A914, "\n");
}

/* JUTException::showStack */
#pragma dont_inline on
void fn_8008AC7C(JUTException* self, OSContext* context) {
    u32 i;
    u32* stackPointer;

    if (lbl_8053A914 == NULL) {
        return;
    }
    fn_80088710(lbl_8053A914, "-------------------------------- TRACE\n");
    stackPointer = self->mStackPointer;
    fn_80088684(lbl_8053A914, "Address:   BackChain   LR save\n");
    for (i = 0; stackPointer != NULL && stackPointer != (u32*)0xFFFFFFFF && i++ < 16;) {
        if (i > self->mTraceSuppress) {
            fn_80088710(lbl_8053A914, "Suppress trace.\n");
            break;
        }
        fn_80088684(lbl_8053A914, "%08X:  %08X    %08X\n", stackPointer, stackPointer[0], stackPointer[1]);
        fn_8008AFBC(self, stackPointer[1], FALSE);
        fn_80088DE8(lbl_8053A8E0, TRUE);
        fn_8008C308(self->mPrintWaitTime);
        stackPointer = (u32*)stackPointer[0];
    }
}
#pragma dont_inline reset
void fn_8008AD78(JUTException* self, u16 error, OSContext* context, u32 dsisr, u32 dar) {
    if (lbl_8053A914 == NULL) {
        return;
    }
    if (error < 17) {
        fn_80088684(lbl_8053A914, "CONTEXT:%08XH (%s EXCEPTION)\n", context, lbl_804993D0[error]);
    } else {
        fn_80088684(lbl_8053A914, "CONTEXT:%08XH\n", context);
    }
    if (error == 16) {
        /* the enabled exceptions that occurred */
        u32 flags = lbl_8053A91C & (((lbl_8053A91C & 0xF8) << 22) | 0x01F80700);

        if (flags & 0x20000000) {
            fn_80088684(lbl_8053A914, " FPE: Invalid operation\n");
            if (lbl_8053A91C & 0x01000000) {
                fn_80088684(lbl_8053A914, " SNaN\n");
            }
            if (lbl_8053A91C & 0x00800000) {
                fn_80088684(lbl_8053A914, " Infinity - Infinity\n");
            }
            if (lbl_8053A91C & 0x00400000) {
                fn_80088684(lbl_8053A914, " Infinity / Infinity\n");
            }
            if (lbl_8053A91C & 0x00200000) {
                fn_80088684(lbl_8053A914, " 0 / 0\n");
            }
            if (lbl_8053A91C & 0x00100000) {
                fn_80088684(lbl_8053A914, " Infinity * 0\n");
            }
            if (lbl_8053A91C & 0x00080000) {
                fn_80088684(lbl_8053A914, " Invalid compare\n");
            }
            if (lbl_8053A91C & 0x00000400) {
                fn_80088684(lbl_8053A914, " Software request\n");
            }
            if (lbl_8053A91C & 0x00000200) {
                fn_80088684(lbl_8053A914, " Invalid square root\n");
            }
            if (lbl_8053A91C & 0x00000100) {
                fn_80088684(lbl_8053A914, " Invalid integer convert\n");
            }
        }
        if (flags & 0x10000000) {
            fn_80088684(lbl_8053A914, " FPE: Overflow\n");
        }
        if (flags & 0x08000000) {
            fn_80088684(lbl_8053A914, " FPE: Underflow\n");
        }
        if (flags & 0x04000000) {
            fn_80088684(lbl_8053A914, " FPE: Zero division\n");
        }
        if (flags & 0x02000000) {
            fn_80088684(lbl_8053A914, " FPE: Inexact result\n");
        }
    }
    fn_80088684(lbl_8053A914, "SRR0:   %08XH   SRR1:%08XH\n", context->srr0, context->srr1);
    fn_80088684(lbl_8053A914, "DSISR:  %08XH   DAR: %08XH\n", dsisr, dar);
}

/* JUTException::showGPR: no code of its own in the game, but its strings are in the pool here (so not `inline`) */
static void JUTException_showGPR(JUTException* self, OSContext* context) {
    int i;

    if (lbl_8053A914 == NULL) {
        return;
    }
    fn_80088710(lbl_8053A914, "-------------------------------- GPR\n");
    for (i = 0; i < 10; i++) {
        fn_80088684(lbl_8053A914, "R%02d:%08XH  R%02d:%08XH  R%02d:%08XH\n", i, context->gpr[i], i + 11,
                    context->gpr[i + 11], i + 22, context->gpr[i + 22]);
    }
    fn_80088684(lbl_8053A914, "R%02d:%08XH  R%02d:%08XH\n", 10, context->gpr[10], 21, context->gpr[21]);
}

#pragma cplusplus on
/* JUTException::searchPartialModule */
static inline bool JUTException_searchPartialModule(u32 address, u32* moduleId, u32* sectionId, u32* sectionOffset,
                                                    u32* nameOffset) {
    if (address == 0) {
        return false;
    }

    OSModuleInfo* module = OS_MODULE_LIST_HEAD;
    while (module != 0) {
        OSSectionInfo* section = (OSSectionInfo*)module->sectionInfoOffset;

        for (u32 i = 0; i < module->numSections; section++, i++) {
            if (section->size != 0) {
                u32 start = section->offset & ~1;

                if (start <= address && address < start + section->size) {
                    if (moduleId != 0) {
                        *moduleId = module->id;
                    }
                    if (sectionId != 0) {
                        *sectionId = i;
                    }
                    if (sectionOffset != 0) {
                        *sectionOffset = address - start;
                    }
                    if (nameOffset != 0) {
                        *nameOffset = module->nameOffset;
                    }
                    return true;
                }
            }
        }
        module = module->next;
    }
    return false;
}

extern "C" u8 fn_8008AFBC(JUTException* self, u32 address, u8 beginWithNewline) {
    u32 nameOffset;
    u32 moduleId;
    u32 sectionId;
    u32 sectionOffset;
    u8 namePart[36];
    const char* newLine;
    bool result;

    if (address < 0x80000000 || address > 0x82FFFFFF) {
        return FALSE;
    }

    newLine = "\n";
    if (beginWithNewline == FALSE) {
        newLine = "";
    }

    result = JUTException_searchPartialModule(address, &moduleId, &sectionId, &sectionOffset, &nameOffset);
    if (result == true) {
        search_name_part((const u8*)nameOffset, namePart, 32);
        fn_80088684(lbl_8053A914, "%s %s:%x section:%d\n", newLine, namePart, sectionOffset, sectionId);
        beginWithNewline = FALSE;
    }

    if (JSUPtrList_getFirst(&lbl_8052E894) != 0) {
        u32 outAddr;
        u32 outSize;
        char outLine[256];
        u8 success;

        if (result == true) {
            success = fn_8008C528((const char*)namePart, sectionOffset, sectionId, &outAddr, &outSize, outLine,
                                  sizeof(outLine), TRUE, beginWithNewline);
        } else {
            success = fn_8008C528(0, address, -1, &outAddr, &outSize, outLine, sizeof(outLine), TRUE,
                                  beginWithNewline);
        }
        if (success == TRUE) {
            return TRUE;
        }
    }
    return FALSE;
}

/* JUTException::showGPRMap */
#pragma auto_inline off
extern "C" void fn_8008B214(JUTException* self, OSContext* context) {
    if (lbl_8053A914 == 0) {
        return;
    }

    bool found = false;
    fn_80088710(lbl_8053A914, "-------------------------------- GPRMAP\n");
    for (int i = 0; i < 31; i++) {
        u32 address = context->gpr[i];

        if (address >= 0x80000000 && address <= 0x82FFFFFF) {
            found = true;
            fn_80088684(lbl_8053A914, "R%02d: %08XH", i, address);
            if (!fn_8008AFBC(self, address, true)) {
                fn_80088710(lbl_8053A914, "  no information\n");
            }
            fn_80088DE8(lbl_8053A8E0, true);
            fn_8008C308(self->mPrintWaitTime);
        }
    }
    if (!found) {
        fn_80088710(lbl_8053A914, "  no register which seem to address.\n");
    }
}
#pragma cplusplus reset

#pragma cplusplus on
#pragma auto_inline reset
/* JUTException::showSRR0Map, inlined in printDebugInfo */
static void JUTException_showSRR0Map(JUTException* self, OSContext* context) {
    if (lbl_8053A914 == 0) {
        return;
    }

    fn_80088710(lbl_8053A914, "-------------------------------- SRR0MAP\n");
    u32 address = context->srr0;
    if (address >= 0x80000000 && address <= 0x82FFFFFF) {
        fn_80088684(lbl_8053A914, "SRR0: %08XH", address);
        if (!fn_8008AFBC(self, address, true)) {
            fn_80088710(lbl_8053A914, "  no information\n");
        }
        fn_80088DE8(lbl_8053A8E0, true);
    }
}

/* JUTException::EInfoPage */
enum JUTExceptionInfoPage {
    EINFO_PAGE_GPR = 1,
    EINFO_PAGE_FLOAT,
    EINFO_PAGE_STACK,
    EINFO_PAGE_GPR_MAP,
    EINFO_PAGE_SRR0_MAP
};

/* JUTException::printDebugInfo */
extern "C" void fn_8008B508(JUTException* self, JUTExceptionInfoPage page, u16 error, OSContext* context, u32 dsisr,
                            u32 dar) {
    switch (page) {
        case EINFO_PAGE_GPR:
            JUTException_showGPR(self, context);
            break;
        case EINFO_PAGE_FLOAT:
            fn_8008A50C(self, context);
            if (lbl_8053A914 != 0) {
                fn_80088684(lbl_8053A914, " MSR:%08XH\t FPSCR:%08XH\n", lbl_8053A918, lbl_8053A91C);
            }
            break;
        case EINFO_PAGE_STACK:
            fn_8008AC7C(self, context);
            break;
        case EINFO_PAGE_GPR_MAP:
            fn_8008B214(self, context);
            break;
        case EINFO_PAGE_SRR0_MAP:
            JUTException_showSRR0Map(self, context);
            break;
    }
}
#pragma cplusplus reset

/* JUTException::waitTime */
void fn_8008C308(s32 timeout) {
    if (timeout != 0) {
        OSTime start = OSGetTime();
        OSTime elapsed;

        do {
            elapsed = OSTicksToMilliseconds(OSGetTime() - start);
        } while (elapsed < timeout);
    }
}

/* fn_80089C70 (JUTDirectPrint) shares this merged file; the pragma can go after a split */
#pragma dont_inline on
void fn_8008C390(JUTException* self) {
    GXRenderModeObj* renderMode = &lbl_80497194;
    void* end = OSGetArenaHi();
    u16 width = (renderMode->fbWidth + 15) & ~15;
    u16 height = renderMode->xfbHeight;
    u32 pixelCount = width * height;
    u32 size = pixelCount * 2;
    void* begin = (void*)(((s32)end - size) & ~31);
    JUTExternalFB* object = (JUTExternalFB*)(((s32)begin - sizeof(JUTExternalFB)) & ~31);
    s32 i;

    if (object != NULL) {
        fn_8008CA24(object, renderMode, 1, begin, size);
    }
    fn_80089C70(self->mDirectPrint, begin, renderMode->fbWidth, renderMode->efbHeight);
    fn_8004C6F0(renderMode);
    fn_8004D048(begin);
    fn_8004D0C4(FALSE);
    fn_8004CF18();
    fn_8004CF18();
    for (i = 0; i < 3; i++) {
        u32 retraceCount = fn_8004D140();
        while (retraceCount == fn_8004D140()) {
        }
    }
    self->mFrameMemory = object;
}

#pragma dont_inline reset

JUTErrorHandler fn_8008C484(JUTErrorHandler callback) {
    JUTErrorHandler previous = lbl_8053A904;

    lbl_8053A904 = callback;
    return previous;
}

#pragma dont_inline on
void fn_8008C494(const char* path) {
    JSUPtrLink* link;
    JUTMapFile* mapFile;

    if (path == NULL) {
        return;
    }
    for (link = lbl_8052E894.mHead; link != NULL; link = link->mNext) {
        if (fn_8006D828(path, ((JUTMapFile*)link->mObject)->mPath) == 0) {
            return;
        }
    }
    mapFile = fn_80084370(sizeof(JUTMapFile));
    if (mapFile != NULL) {
        fn_80086E2C(&mapFile->mLink, mapFile);
        mapFile->mPath = path;
    }
    fn_80086F58(&lbl_8052E894, &mapFile->mLink);
}
#pragma dont_inline reset
u8 fn_8008C528(const char* mapPath, u32 address, s32 sectionId, u32* outAddr, u32* outSize, char* outLine,
                 u32 lineLength, u8 print, u8 beginWithNewline) {
    if (mapPath != NULL) {
        char buffer[80];

        fn_8006D9C0(buffer, mapPath);
        fn_8006D950(buffer, lbl_8053B880);
        if (fn_8008C608(buffer, address, sectionId, outAddr, outSize, outLine, lineLength, print,
                        beginWithNewline) == TRUE) {
            return TRUE;
        }
    } else if (JSUPtrList_getFirst(&lbl_8052E894) != NULL) {
        if (fn_8008C608(((JUTMapFile*)JSUPtrList_getFirst(&lbl_8052E894)->mObject)->mPath, address, -1, outAddr,
                        outSize, outLine, lineLength, print, beginWithNewline) == TRUE) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma cplusplus on
extern "C" s32 fn_8006DA94(const char* str, char** end, int base); /* strtol */
#pragma dont_inline on
extern "C" u8 fn_8008C608(const char* mapPath, u32 address, s32 sectionId, u32* outAddr, u32* outSize, char* outLine,
                          u32 lineLength, u8 print, u8 beginWithNewline) {
    if (mapPath == 0) {
        return false;
    }

    char sectionName[16];
    char buffer[0x200];
    JUTDirectFile file;
    fn_80089510(&file);
    s32 sectionIndex = 0;

    if (!(u8)fn_80089578(&file, mapPath)) {
        fn_80089534(&file, -1);
        return false;
    }

    bool result = false;
    while (true) {
        bool foundSection = false;

        sectionIndex++;
        while (true) {
            if (fn_80089680(&file, buffer, sizeof(buffer)) < 0) {
                break;
            }
            if (buffer[0] != '.') {
                continue;
            }

            char* src = buffer + 1;
            s32 i;
            for (i = 0; *src != 0; i++, src++) {
                sectionName[i] = *src;
                if (*src == ' ' || i == 15) {
                    break;
                }
            }
            sectionName[i] = 0;
            if (*src == 0) {
                break;
            }
            if (src[1] == 's' && src[2] == 'e' && src[3] == 'c' && src[4] == 't') {
                foundSection = true;
                break;
            }
        }
        if (!foundSection) {
            break;
        }
        if (sectionId >= 0 && sectionId != sectionIndex) {
            continue;
        }

        while (true) {
            s32 length = fn_80089680(&file, buffer, sizeof(buffer));

            if (length <= 4) {
                break;
            }
            if (length < 28) {
                continue;
            }
            if (buffer[28] != '4') {
                continue;
            }

            u32 symbolAddress = ((buffer[18] - '0') << 28) | fn_8006DA94(buffer + 19, 0, 16);
            s32 symbolSize = fn_8006DA94(buffer + 11, 0, 16);
            if (symbolAddress <= address && address < symbolAddress + symbolSize) {
                if (outAddr != 0) {
                    *outAddr = symbolAddress;
                }
                if (outSize != 0) {
                    *outSize = symbolSize;
                }
                if (outLine != 0) {
                    const u8* src = (const u8*)buffer + 30;
                    u8* dst = (u8*)outLine;
                    u32 count = 0;

                    while (count < lineLength - 1) {
                        if (*src < (u32)' ' && *src != (u32)'\t') {
                            break;
                        }
                        if ((*src == ' ' || *src == (u32)'\t') && count != 0) {
                            if (dst[-1] != ' ') {
                                *dst++ = ' ';
                                count++;
                            }
                        } else {
                            *dst++ = *src;
                            count++;
                        }
                        src++;
                    }
                    if (count != 0 && dst[-1] == ' ') {
                        dst--;
                    }
                    *dst = 0;

                    if (print) {
                        if (beginWithNewline) {
                            fn_80088710(lbl_8053A914, "\n");
                        }
                        fn_80088684(lbl_8053A914, "  [%08X]: .%s [%08X: %XH]\n  %s\n", address, sectionName,
                                    symbolAddress, symbolSize, outLine);
                        beginWithNewline = false;
                    }
                }
                result = true;
                break;
            }
        }
        if (sectionId >= 0 && sectionId == sectionIndex) {
            if (print && beginWithNewline) {
                fn_80088710(lbl_8053A914, "\n");
            }
            break;
        }
    }

    fn_80089620(&file);
    bool found = result ? true : false;
    fn_80089534(&file, -1);
    return found;
}
#pragma dont_inline reset
#pragma cplusplus reset

/* JUTException::createConsole */
void fn_8008C944(void* buffer, u32 bufferSize) {
    if (buffer == NULL || bufferSize == 0) {
        return;
    }
    if (fn_80088060(bufferSize, 50) != 0) {
        lbl_8053A90C = buffer;
        lbl_8053A910 = bufferSize;
        lbl_8053A914 = fn_80087E48(50, buffer, bufferSize);
        fn_80088E64(lbl_8053A8E0, lbl_8053A914);
        setFontSize(lbl_8053A914, 10.0f, 6.0f);
        setPosition(lbl_8053A914, 15, 26);
        setHeight(lbl_8053A914, 23);
        setVisible(lbl_8053A914, TRUE);
        setOutput(lbl_8053A914, 3);
    }
}

/* JUTExternalFB's constructor */
JUTExternalFB* fn_8008CA24(JUTExternalFB* self, GXRenderModeObj* mode, u16 gamma, void* buffer, u32 size) {
    self->mRenderMode = mode;
    self->mSize = size;
    self->unk_0xC = 1;
    self->mGamma = gamma;
    self->unk_0x10 = 0;
    return self;
}

extern void* lbl_80499414[];
void* fn_80085674(void* self, s16 flag);
void* fn_8008CA44(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_80499414;
        fn_80085674(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

