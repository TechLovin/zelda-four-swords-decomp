/* Functions from 0x80079EA8 to 0x8007B1B0, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JKRAramArchive, written in C: the class layouts below are its (and its bases') members. */
#pragma use_lmw_stmw on

typedef struct JKRHeap JKRHeap;

typedef struct SDIDirEntry {
    /* 0x00 */ u32 type;
    /* 0x04 */ u32 nameOffset;
    /* 0x08 */ u16 unk_0x8;
    /* 0x0A */ u16 numEntries;
    /* 0x0C */ u32 firstFileIndex;
} SDIDirEntry;

typedef struct SDIFileEntry {
    /* 0x00 */ u16 fileID;
    /* 0x02 */ u16 hash;
    /* 0x04 */ u32 typeFlagsAndNameOffset;
    /* 0x08 */ u32 dataOffset;
    /* 0x0C */ u32 dataSize;
    /* 0x10 */ void* data;
} SDIFileEntry;

typedef struct SArcDataInfo {
    /* 0x00 */ u32 numNodes;
    /* 0x04 */ u32 nodeOffset;
    /* 0x08 */ u32 numFileEntries;
    /* 0x0C */ u32 fileEntryOffset;
    /* 0x10 */ u32 stringTableLength;
    /* 0x14 */ u32 stringTableOffset;
} SArcDataInfo;

/* The original is C++: virtual calls only match as such. The functions keep C linkage for their fn_ names. */
#pragma cplusplus on
#undef NULL
#define NULL 0

/* Base of the objects the archive owns: the virtual destructor is the first in the vtable. */
class JKRDisposer {
public:
    virtual ~JKRDisposer();
};

typedef struct JSUPtrLink {
    /* 0x0 */ void* mObject;
    /* 0x4 */ struct JSUPtrList* mList;
    /* 0x8 */ struct JSUPtrLink* mPrev;
    /* 0xC */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

class JKRAramBlock {
public:
    /* 0x00 */ virtual ~JKRAramBlock();

    u32 getAddress() const { return mAddress; }

    /* 0x04 */ JSUPtrLink mBlockLink;
    /* 0x14 */ u32 mAddress;
    /* 0x18 */ u32 mSize;
    /* 0x1C */ u32 mFreeSize;
    /* 0x20 */ u8 mGroupID;
    /* 0x21 */ u8 mIsTempMemory;
}; // size 0x24

typedef struct JKRAramHeap {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 unk_0x4[0x14];
    /* 0x18 */ u8 mMutex[0x18];
    /* 0x30 */ JKRHeap* mHeap;
    /* 0x34 */ u32 mHeadAddress;
    /* 0x38 */ u32 mTailAddress;
    /* 0x3C */ u32 mSize;
    /* 0x40 */ u8 mGroupID;
} JKRAramHeap; // size 0x44

/* JKRArchive's virtual functions, for calls through the vtable. */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual u32 getResSize(const void* resource) const;
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void* fetchResource(SDIFileEntry* fileEntry, u32* resourceSize);
    /* 0x44 */ virtual void* fetchResource(void* buffer, u32 bufferSize, SDIFileEntry* fileEntry, u32* resourceSize);
    /* 0x48 */ virtual void setExpandSize(SDIFileEntry* fileEntry, u32 expandSize);
    /* 0x4C */ virtual u32 getExpandSize(SDIFileEntry* fileEntry) const;
};

typedef struct JSUPtrList {
    /* 0x0 */ JSUPtrLink* mHead;
    /* 0x4 */ JSUPtrLink* mTail;
    /* 0x8 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct JKRFile {
    /* 0x00 */ void* vtbl;
} JKRFile;

typedef struct JKRAramArchive {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 unk_0x4[0x14];
    /* 0x18 */ u8 mFileLoaderLink[0x10];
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
    /* 0x64 */ JKRAramBlock* mBlock;
    /* 0x68 */ JKRDisposer* mDvdFile;
} JKRAramArchive;

extern "C" {
extern u8 lbl_80498BB0[];            /* JKRAramArchive's vtable */
extern u8 lbl_8052E844[];            /* sVolumeList */
extern u32 lbl_8053A7F0;             /* sCurrentDirID */
extern JKRAramArchive* lbl_8053A8A0; /* sCurrentVolume */
extern JKRHeap* lbl_8053A8AC;        /* sCurrentHeap */

void* fn_8007BC30(JKRAramArchive* self);
void* fn_8007BC7C(JKRAramArchive* self, s32 entryNum, s32 mountMode);
void* fn_8007C8F0(s32 entryNum, JKRHeap* heap);
void fn_800838F4(void* ptr, JKRHeap* heap);
void fn_80087010(void* list, void* link);
void fn_80087298(void* list, void* link);

JKRAramArchive* fn_80079EFC(JKRAramArchive* self);
JKRAramArchive* fn_80079F38(JKRAramArchive* self, s32 entryNum, s32 mountDirection);
u8 fn_8007A198(JKRAramArchive* self, s32 entryNum, s32 mountDirection);
void fn_8007A298(JKRAramArchive* self);
u8 fn_8007A398(JKRAramArchive* self, s32 entryNum);

extern u8 lbl_80498B90[];        /* JKRFile's vtable */
extern const char lbl_8045E0F8[]; /* "JKRAramArchive.cpp" */
extern const char lbl_8045E10C[]; /* "??? bad sequence\n" */
extern const char lbl_8053B6D0[3]; /* "%s" */

JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 flag);                    /* JSUPtrList::~JSUPtrList */
void* fn_8007E75C(void* self, s16 flag);                                /* JKRDisposer::~JKRDisposer */
void dtor_80084580(void* ptr);                                          /* operator delete */
void fn_800842AC(void* dst, void* src, u32 size);                       /* JKRHeap::copyMemory */
void fn_8008A324(const char* file, int line, const char* format, ...);  /* JUTException::panic_f */
void* fn_80083868(u32 size, int alignment, JKRHeap* heap);              /* JKRHeap::alloc */
void* fn_800795F0(u32 address, void* buffer, u32 size, s32 expandSwitch, u32 bufferSize, JKRHeap* heap, s32 id,
                  u32* resourceSize); /* JKRAram::aramToMainRam */

JSUPtrList* fn_80079EA8(JSUPtrList* self, s16 flag);
void* fn_8007BD24(JKRAramArchive* self, s16 flag);           /* JKRArchive::~JKRArchive */
JKRAramArchive* fn_80079FE8(JKRAramArchive* self, s16 flag); /* JKRAramArchive::~JKRAramArchive */
JKRFile* fn_8007A138(JKRFile* self, s16 flag);
void* fn_8007A6CC(JKRAramArchive* self, SDIFileEntry* fileEntry, u32* resourceSize); /* JKRAramArchive::fetchResource */
void* fn_8007A7F0(JKRAramArchive* self, void* buffer, u32 bufferSize, SDIFileEntry* fileEntry, u32* resourceSize);
u32 fn_8007A9A8(u32 address, u32 size, JKRHeap* heap, s32 compression,
                void** outBuffer); /* JKRAramArchive::fetchResource_subroutine, allocating the buffer */
u32 fn_8007A8E8(u32 address, u32 size, void* buffer, u32 bufferSize,
                                  s32 compression); /* JKRAramArchive::fetchResource_subroutine */
SDIFileEntry* fn_8007C640(const JKRAramArchive* self, const void* resource); /* JKRArchive::findPtrResource */
u32 fn_8007AAF8(JKRAramArchive* self, const void* resource); /* JKRAramArchive::getExpandedResSize */


extern JSUPtrList lbl_8052E7D8; /* JKRAramHeap::sAramList */
extern u8 lbl_80498C10[];       /* JKRAramHeap's vtable */

void fn_80043568(void* mutex); /* OSLockMutex */
void fn_80043644(void* mutex); /* OSUnlockMutex */

extern u8 lbl_80498C00[]; /* JKRAramBlock's vtable */

void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);            /* operator new */
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object);              /* JSUPtrLink::JSUPtrLink */
void* fn_80086E44(JSUPtrLink* self, s16 flag);                        /* JSUPtrLink::~JSUPtrLink */
u8 fn_800870C8(JSUPtrList* self, JSUPtrLink* next, JSUPtrLink* link); /* JSUPtrList::insert */

JKRAramBlock* fn_8007AC2C(JKRAramBlock* self, u32 address, u32 size, u32 freeSize, u8 groupID,
                          u8 isTempMemory);                /* JKRAramBlock::JKRAramBlock */
JKRAramBlock* fn_8007AC98(JKRAramBlock* self, s16 flag); /* JKRAramBlock::~JKRAramBlock */
JKRAramBlock* fn_8007AD54(JKRAramBlock* self, u32 size, u8 groupID, JKRAramHeap* heap); /* JKRAramBlock::allocHead */
JKRAramBlock* fn_8007ADFC(JKRAramBlock* self, u32 size, u8 groupID, JKRAramHeap* heap); /* JKRAramBlock::allocTail */

void* fn_8007E6F4(void* self);                      /* JKRDisposer::JKRDisposer */
void fn_80043530(void* mutex);                      /* OSInitMutex */
JKRHeap* fn_80083B50(void* ptr);                    /* JKRHeap::findFromRoot */
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link); /* JSUPtrList::append */

JKRAramHeap* fn_8007AEB0(JKRAramHeap* self, u32 address, u32 size);    /* JKRAramHeap::JKRAramHeap */
JKRAramHeap* fn_8007AF88(JKRAramHeap* self, s16 flag);                 /* JKRAramHeap::~JKRAramHeap */
JKRAramBlock* fn_8007B030(JKRAramHeap* self, u32 size, s32 allocMode); /* JKRAramHeap::alloc */
JKRAramBlock* fn_8007B0B0(JKRAramHeap* self, u32 size);                /* JKRAramHeap::allocFromHead */
JKRAramBlock* fn_8007B138(JKRAramHeap* self, u32 size);                /* JKRAramHeap::allocFromTail */
}

inline s32 JKRConvertAttrToCompressionType(u32 attr) {
    s32 compression;

    if (!(attr & 0x04)) {
        compression = 0;
    } else if (attr & 0x80) {
        compression = 2;
    } else {
        compression = 1;
    }
    return compression;
}

/* Size of the data once expanded, from the header of a SZP / SZS file */
inline u32 JKRDecompExpandSize(const u8* src) {
    return (src[4] << 24) | (src[5] << 16) | (src[6] << 8) | src[7];
}

inline void* JKRAllocFromHeap(JKRHeap* heap, u32 size, int alignment) {
    return fn_80083868(size, alignment, heap);
}

/* Header at the start of an archive file, before its SArcDataInfo */
typedef struct SArcHeader {
    /* 0x00 */ u32 signature;
    /* 0x04 */ u32 fileLength;
    /* 0x08 */ u32 headerLength;
    /* 0x0C */ u32 fileDataOffset;
    /* 0x10 */ u32 fileDataLength;
    /* 0x14 */ u8 unk_0x14[0xC];
} SArcHeader; // size 0x20

typedef struct JKRAram {
    /* 0x00 */ u8 unk_0x0[0x94];
    /* 0x94 */ JKRAramHeap* mAramHeap;
} JKRAram;

extern "C" {
extern JKRHeap* lbl_8053A8A8; /* JKRHeap::sSystemHeap */
extern JKRAram* lbl_8053A7A0; /* JKRAram::sAramObject */

JKRDisposer* fn_8007E854(JKRDisposer* self, s32 entryNum); /* JKRDvdFile::JKRDvdFile */
void* fn_800838C8(JKRHeap* heap, u32 size, int alignment); /* JKRHeap::alloc */
void fn_8008393C(JKRHeap* heap, void* ptr);                /* JKRHeap::free */
s32 fn_8006A258(s32 n);                                    /* abs */
void* memset(void* dst, int val, u32 n);
void DCInvalidateRange(void* addr, u32 length);
void* fn_80080828(s32 entryNum, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap, s32 allocDirection,
                  u32 offset, s32* compression, u32* returnSize); /* JKRDvdRipper::loadToMainRAM */
void* fn_8007ED6C(s32 entryNum, u32 address, s32 expandSwitch, u32 offset, u32 maxSize,
                  u32* returnSize); /* JKRDvdAramRipper::loadToAram */
}

inline void* JKRAllocFromSysHeap(u32 size, int alignment) {
    return fn_800838C8(lbl_8053A8A8, size, alignment);
}

inline void JKRFreeToSysHeap(void* ptr) {
    fn_8008393C(lbl_8053A8A8, ptr);
}

inline JKRAramBlock* JKRAllocFromAram(u32 size, s32 allocMode) {
    return fn_8007B030(lbl_8053A7A0->mAramHeap, size, allocMode);
}

JSUPtrList* fn_80079EA8(JSUPtrList* self, s16 flag) {
    if (self != NULL) {
        fn_80086EDC(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JKRAramArchive* fn_80079EFC(JKRAramArchive* self) {
    fn_8007BC30(self);
    self->vtbl = lbl_80498BB0;
    return self;
}

JKRAramArchive* fn_80079F38(JKRAramArchive* self, s32 entryNum, s32 mountDirection) {
    fn_8007BC7C(self, entryNum, 2);
    self->vtbl = lbl_80498BB0;
    self->mMountDirection = mountDirection;
    if (!fn_8007A398(self, entryNum)) {
        return self;
    }
    self->mVolumeType = 'RARC';
    self->mVolumeName = self->mStringTable + self->mNodes->nameOffset;
    fn_80087010(lbl_8052E844, self->mFileLoaderLink);
    self->mIsMounted = TRUE;
    return self;
}

JKRAramArchive* fn_80079FE8(JKRAramArchive* self, s16 flag) {
    if (self != NULL) {
        self->vtbl = lbl_80498BB0;
        if (self->mIsMounted == TRUE) {
            if (self->mArcInfoBlock != NULL) {
                SDIFileEntry* fileEntry = self->mFiles;
                u32 i;
                for (i = 0; i < self->mArcInfoBlock->numFileEntries; i++) {
                    if (fileEntry->data != NULL) {
                        fn_800838F4(fileEntry->data, self->mHeap);
                    }
                    fileEntry++;
                }
                fn_800838F4(self->mArcInfoBlock, self->mHeap);
                self->mArcInfoBlock = NULL;
            }
            if (self->mExpandedSize != NULL) {
                fn_800838F4(self->mExpandedSize, NULL);
                self->mExpandedSize = NULL;
            }
            if (self->mDvdFile != NULL) {
                delete self->mDvdFile;
            }
            if (self->mBlock != NULL) {
                delete self->mBlock;
            }
            fn_80087298(lbl_8052E844, self->mFileLoaderLink);
            self->mIsMounted = FALSE;
        }
        fn_8007BD24(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JKRFile* fn_8007A138(JKRFile* self, s16 flag) {
    if (self != NULL) {
        self->vtbl = lbl_80498B90;
        fn_8007E75C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

u8 fn_8007A198(JKRAramArchive* self, s32 entryNum, s32 mountDirection) {
    if (entryNum < 0) {
        return FALSE;
    }
    if (fn_8007C8F0(entryNum, lbl_8053A8AC) != NULL) {
        return FALSE;
    }
    self->mIsMounted = FALSE;
    self->mMountDirection = mountDirection;
    self->mMountMode = 2;
    self->mMountCount = 1;
    self->unk_0x58 = 2;
    self->mHeap = lbl_8053A8AC;
    self->mEntryNum = entryNum;
    if (lbl_8053A8A0 == NULL) {
        lbl_8053A8A0 = self;
        lbl_8053A7F0 = 0;
    }
    if (!fn_8007A398(self, entryNum)) {
        return FALSE;
    }
    self->mVolumeType = 'RARC';
    self->mVolumeName = self->mStringTable + self->mNodes->nameOffset;
    fn_80087010(lbl_8052E844, self->mFileLoaderLink);
    self->mIsMounted = TRUE;
    return TRUE;
}

void fn_8007A298(JKRAramArchive* self) {
    if (lbl_8053A8A0 == self) {
        lbl_8053A8A0 = NULL;
    }
    if (self->mArcInfoBlock != NULL) {
        SDIFileEntry* fileEntry = self->mFiles;
        u32 i;
        for (i = 0; i < self->mArcInfoBlock->numFileEntries; i++) {
            if (fileEntry->data != NULL) {
                fn_800838F4(fileEntry->data, self->mHeap);
            }
            fileEntry++;
        }
        fn_800838F4(self->mArcInfoBlock, self->mHeap);
        self->mArcInfoBlock = NULL;
    }
    if (self->mDvdFile != NULL) {
        delete self->mDvdFile;
    }
    if (self->mBlock != NULL) {
        delete self->mBlock;
    }
    fn_80087298(lbl_8052E844, self->mFileLoaderLink);
    self->mIsMounted = FALSE;
}

u8 fn_8007A398(JKRAramArchive* self, s32 entryNum) {
    SArcHeader* header;
    int alignment;
    u32 alignedSize;
    SDIFileEntry* fileEntry;
    u8 compressedFiles;
    u32 i;

    self->mArcInfoBlock = NULL;
    self->mNodes = NULL;
    self->mFiles = NULL;
    self->mStringTable = NULL;
    self->mBlock = NULL;

    JKRDisposer* dvdFile = (JKRDisposer*)fn_8008440C(0xF8, lbl_8053A8A8, self->mMountDirection == 1 ? 4 : -4);
    if (dvdFile != NULL) {
        dvdFile = fn_8007E854(dvdFile, entryNum);
    }
    self->mDvdFile = dvdFile;
    if (self->mDvdFile == NULL) {
        self->mMountMode = 0;
        return FALSE;
    }

    header = (SArcHeader*)JKRAllocFromSysHeap(sizeof(SArcHeader), -0x20);
    if (header == NULL) {
        self->mMountMode = 0;
        goto cleanup;
    }

    fn_80080828(entryNum, (u8*)header, 1, sizeof(SArcHeader), NULL, 1, 0, &self->mCompression, NULL);
    DCInvalidateRange(header, sizeof(SArcHeader));

    alignment = self->mMountDirection == 1 ? 0x20 : -0x20;
    alignedSize = (header->fileDataOffset + 0x1F) & ~0x1F;
    self->mArcInfoBlock = (SArcDataInfo*)JKRAllocFromHeap(self->mHeap, alignedSize, alignment);
    if (self->mArcInfoBlock == NULL) {
        self->mMountMode = 0;
        goto cleanup;
    }

    fn_80080828(entryNum, (u8*)self->mArcInfoBlock, 1, alignedSize, NULL, 1, sizeof(SArcHeader), NULL, NULL);
    DCInvalidateRange(self->mArcInfoBlock, alignedSize);

    self->mNodes = (SDIDirEntry*)((u8*)self->mArcInfoBlock + self->mArcInfoBlock->nodeOffset);
    self->mFiles = (SDIFileEntry*)((u8*)self->mArcInfoBlock + self->mArcInfoBlock->fileEntryOffset);
    self->mStringTable = (const char*)((u8*)self->mArcInfoBlock + self->mArcInfoBlock->stringTableOffset);
    self->mExpandedSize = NULL;

    compressedFiles = 0;
    fileEntry = self->mFiles;
    for (i = 0; i < self->mArcInfoBlock->numFileEntries; i++) {
        u8 flags = fileEntry->typeFlagsAndNameOffset >> 24;
        if (flags & 0x01) {
            compressedFiles |= flags & 0x04;
        }
        fileEntry++;
    }

    if (compressedFiles != 0) {
        self->mExpandedSize = (s32*)JKRAllocFromHeap(self->mHeap, self->mArcInfoBlock->numFileEntries * sizeof(s32),
                                                     fn_8006A258(alignment));
        if (self->mExpandedSize == NULL) {
            fn_800838F4(self->mArcInfoBlock, NULL);
            self->mMountMode = 0;
            goto cleanup;
        }
        memset(self->mExpandedSize, 0, self->mArcInfoBlock->numFileEntries * sizeof(s32));
    }

    u32 aramSize = (header->fileDataLength + 0x1F) & ~0x1F;
    self->mBlock = JKRAllocFromAram(aramSize, self->mMountDirection == 1 ? 0 : 1);
    if (self->mBlock == NULL) {
        if (self->mArcInfoBlock != NULL) {
            fn_800838F4(self->mArcInfoBlock, NULL);
        }
        if (self->mExpandedSize != NULL) {
            fn_800838F4(self->mExpandedSize, NULL);
        }
        self->mMountMode = 0;
        goto cleanup;
    }
    fn_8007ED6C(entryNum, self->mBlock->getAddress(), 1, header->headerLength + header->fileDataOffset, 0, NULL);

cleanup:
    if (header != NULL) {
        JKRFreeToSysHeap(header);
    }
    if (self->mMountMode == 0) {
        if (self->mDvdFile != NULL) {
            delete self->mDvdFile;
        }
        return FALSE;
    }
    return TRUE;
}

void* fn_8007A6CC(JKRAramArchive* self, SDIFileEntry* fileEntry, u32* resourceSize) {
    u32 localSize;
    void* buffer;

    if (resourceSize == NULL) {
        resourceSize = &localSize;
    }
    s32 compression = JKRConvertAttrToCompressionType(fileEntry->typeFlagsAndNameOffset >> 24);

    if (fileEntry->data == NULL) {
        u32 size = fn_8007A9A8(fileEntry->dataOffset + self->mBlock->getAddress(), fileEntry->dataSize, self->mHeap,
                               compression, &buffer);
        *resourceSize = size;
        if (size == 0) {
            return NULL;
        }
        fileEntry->data = buffer;
        if (compression == 2) {
            ((JKRArchive*)self)->setExpandSize(fileEntry, *resourceSize);
        }
    } else {
        if (compression == 2) {
            *resourceSize = ((JKRArchive*)self)->getExpandSize(fileEntry);
        } else {
            *resourceSize = fileEntry->dataSize;
        }
    }
    return fileEntry->data;
}

void* fn_8007A7F0(JKRAramArchive* self, void* buffer, u32 bufferSize, SDIFileEntry* fileEntry, u32* resourceSize) {
    u32 size = fileEntry->dataSize;
    if (size > bufferSize) {
        size = bufferSize;
    }
    s32 compression = JKRConvertAttrToCompressionType(fileEntry->typeFlagsAndNameOffset >> 24);

    if (fileEntry->data == NULL) {
        size = fn_8007A8E8(fileEntry->dataOffset + self->mBlock->getAddress(), size, buffer, bufferSize & ~0x1F,
                           compression);
    } else {
        if (compression == 2) {
            u32 expandSize = ((JKRArchive*)self)->getExpandSize(fileEntry);
            if (expandSize != 0) {
                size = expandSize;
            }
        }
        if (size > bufferSize) {
            size = bufferSize;
        }
        fn_800842AC(buffer, fileEntry->data, size);
    }
    if (resourceSize != NULL) {
        *resourceSize = size;
    }
    return buffer;
}

u32 fn_8007A8E8(u32 address, u32 size, void* buffer, u32 bufferSize, s32 compression) {
    u32 resourceSize;
    u32 alignedSize = (size + 0x1F) & ~0x1F;
    u32 alignedBufferSize = bufferSize & ~0x1F;

    switch (compression) {
        case 0:
            if (alignedSize > alignedBufferSize) {
                alignedSize = alignedBufferSize;
            }
            fn_800795F0(address, buffer, alignedSize, 0, alignedBufferSize, NULL, -1, &resourceSize);
            return resourceSize;
        case 1:
        case 2:
            fn_800795F0(address, buffer, alignedSize, 1, alignedBufferSize, NULL, -1, &resourceSize);
            return resourceSize;
        default:
            fn_8008A324(lbl_8045E0F8, 655, lbl_8053B6D0, lbl_8045E10C);
            return 0;
    }
}

u32 fn_8007A9A8(u32 address, u32 size, JKRHeap* heap, s32 compression, void** outBuffer) {
    u32 resourceSize;
    u32 alignedSize = (size + 0x1F) & ~0x1F;
    u8* buffer;

    switch (compression) {
        case 0:
            buffer = (u8*)JKRAllocFromHeap(heap, alignedSize, 0x20);
            fn_800795F0(address, buffer, alignedSize, 0, alignedSize, NULL, -1, NULL);
            *outBuffer = buffer;
            return size;
        case 1:
        case 2: {
            u8 headerBuffer[0x40];
            buffer = (u8*)(((u32)headerBuffer + 0x1F) & ~0x1F);
            fn_800795F0(address, buffer, 0x20, 0, 0, NULL, -1, NULL);
            u32 expandSize = (JKRDecompExpandSize(buffer) + 0x1F) & ~0x1F;
            buffer = (u8*)JKRAllocFromHeap(heap, expandSize, 0x20);
            fn_800795F0(address, buffer, alignedSize, 1, expandSize, heap, -1, &resourceSize);
            *outBuffer = buffer;
            return resourceSize;
        }
        default:
            fn_8008A324(lbl_8045E0F8, 713, lbl_8053B6D0, lbl_8045E10C);
            return 0;
    }
}

u32 fn_8007AAF8(JKRAramArchive* self, const void* resource) {
    if (self->mExpandedSize == NULL) {
        return ((JKRArchive*)self)->getResSize(resource);
    }
    SDIFileEntry* fileEntry = fn_8007C640(self, resource);
    if (fileEntry == NULL) {
        return -1;
    }
    if (!((fileEntry->typeFlagsAndNameOffset >> 24) & 0x04)) {
        return ((JKRArchive*)self)->getResSize(resource);
    }
    u32 expandSize = ((JKRArchive*)self)->getExpandSize(fileEntry);
    if (expandSize != 0) {
        return expandSize;
    }
    u8 headerBuffer[0x40];
    u8* header = (u8*)(((u32)headerBuffer + 0x1F) & ~0x1F);
    fn_800795F0(fileEntry->dataOffset + self->mBlock->getAddress(), header, 0x20, 0, 0, NULL, -1, NULL);
    expandSize = JKRDecompExpandSize(header);
    ((JKRArchive*)self)->setExpandSize(fileEntry, expandSize);
    return expandSize;
}
JKRAramBlock* fn_8007AC2C(JKRAramBlock* self, u32 address, u32 size, u32 freeSize, u8 groupID, u8 isTempMemory) {
    *(void**)self = lbl_80498C00;
    fn_80086E2C(&self->mBlockLink, self);
    self->mAddress = address;
    self->mSize = size;
    self->mFreeSize = freeSize;
    self->mGroupID = groupID;
    self->mIsTempMemory = isTempMemory;
    return self;
}

JKRAramBlock* fn_8007AC98(JKRAramBlock* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80498C00;
        JSUPtrLink* prev = self->mBlockLink.mPrev;
        JSUPtrList* list = self->mBlockLink.mList;
        if (prev != NULL) {
            ((JKRAramBlock*)prev->mObject)->mFreeSize += self->mSize + self->mFreeSize;
            fn_80087298(list, &self->mBlockLink);
        } else {
            self->mFreeSize += self->mSize;
            self->mSize = 0;
        }
        if (&self->mBlockLink != NULL) {
            fn_80086E44(&self->mBlockLink, 0);
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JKRAramBlock* fn_8007AD54(JKRAramBlock* self, u32 size, u8 groupID, JKRAramHeap* heap) {
    JKRAramBlock* block;
    u32 address = self->mAddress + self->mSize;
    u32 freeSize = self->mFreeSize - size;

    block = (JKRAramBlock*)fn_8008440C(sizeof(JKRAramBlock), heap->mHeap, 0);
    if (block != NULL) {
        block = fn_8007AC2C(block, address, size, freeSize, groupID, FALSE);
    }
    self->mFreeSize = 0;
    fn_800870C8(self->mBlockLink.mList, self->mBlockLink.mNext, &block->mBlockLink);
    return block;
}

JKRAramBlock* fn_8007ADFC(JKRAramBlock* self, u32 size, u8 groupID, JKRAramHeap* heap) {
    JKRAramBlock* block;
    u32 address = self->mAddress + self->mSize + self->mFreeSize - size;

    block = (JKRAramBlock*)fn_8008440C(sizeof(JKRAramBlock), heap->mHeap, 0);
    if (block != NULL) {
        block = fn_8007AC2C(block, address, size, 0, groupID, TRUE);
    }
    self->mFreeSize -= size;
    fn_800870C8(self->mBlockLink.mList, self->mBlockLink.mNext, &block->mBlockLink);
    return block;
}

/* fn_8007AC2C (JKRAramBlock) is in another file in the original, so it isn't inlined here. Remove once this file is
   split at this function. */
#pragma dont_inline on
JKRAramHeap* fn_8007AEB0(JKRAramHeap* self, u32 address, u32 size) {
    JKRAramBlock* block;

    fn_8007E6F4(self);
    self->vtbl = lbl_80498C10;
    fn_80043530(self->mMutex);
    self->mHeap = fn_80083B50(self);
    self->mSize = size & ~0x1F;
    self->mHeadAddress = (address + 0x1F) & ~0x1F;
    self->mTailAddress = self->mHeadAddress + self->mSize;
    self->mGroupID = 0xFF;

    block = (JKRAramBlock*)fn_8008440C(sizeof(JKRAramBlock), self->mHeap, 0);
    if (block != NULL) {
        block = fn_8007AC2C(block, self->mHeadAddress, 0, self->mSize, 0xFF, FALSE);
    }
    fn_80086F58(&lbl_8052E7D8, &block->mBlockLink);
    return self;
}
#pragma dont_inline reset

JKRAramHeap* fn_8007AF88(JKRAramHeap* self, s16 flag) {
    if (self != NULL) {
        self->vtbl = lbl_80498C10;
        JSUPtrLink* link = lbl_8052E7D8.mHead;
        while (link != NULL) {
            JSUPtrLink* current = link;
            link = link->mNext;
            delete (JKRAramBlock*)current->mObject;
        }
        fn_8007E75C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JKRAramBlock* fn_8007B030(JKRAramHeap* self, u32 size, s32 allocMode) {
    JKRAramBlock* block;

    fn_80043568(self->mMutex);
    if (allocMode == 0) {
        block = fn_8007B0B0(self, size);
    } else {
        block = fn_8007B138(self, size);
    }
    fn_80043644(self->mMutex);
    return block;
}

/* JKRAramBlock's functions are in another file in the original (JKRAramHeap starts at fn_8007AEB0), so they aren't
   inlined here. Remove once this file is split there. */
#pragma dont_inline on
JKRAramBlock* fn_8007B0B0(JKRAramHeap* self, u32 size) {
    JKRAramBlock* block;
    JSUPtrLink* link;
    u32 alignedSize = (size + 0x1F) & ~0x1F;
    u32 bestFreeSize = 0xFFFFFFFF;
    JKRAramBlock* bestBlock = NULL;

    for (link = lbl_8052E7D8.mHead; link != NULL; link = link->mNext) {
        block = (JKRAramBlock*)link->mObject;
        if (block->mFreeSize < alignedSize) {
            continue;
        }
        if (bestFreeSize <= block->mFreeSize) {
            continue;
        }
        bestFreeSize = block->mFreeSize;
        bestBlock = block;
        if (block->mFreeSize == alignedSize) {
            break;
        }
    }

    if (bestBlock != NULL) {
        return fn_8007AD54(bestBlock, alignedSize, self->mGroupID, self);
    }
    return NULL;
}

JKRAramBlock* fn_8007B138(JKRAramHeap* self, u32 size) {
    JKRAramBlock* block;
    JSUPtrLink* link;
    u32 alignedSize = (size + 0x1F) & ~0x1F;
    JKRAramBlock* tailBlock = NULL;

    for (link = lbl_8052E7D8.mTail; link != NULL; link = link->mPrev) {
        block = (JKRAramBlock*)link->mObject;
        if (block->mFreeSize >= alignedSize) {
            tailBlock = block;
            break;
        }
    }

    if (tailBlock != NULL) {
        return fn_8007ADFC(tailBlock, alignedSize, self->mGroupID, self);
    }
    return NULL;
}
#pragma dont_inline reset

