/* Functions from 0x8007FB14 to 0x800813BC, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JKRDvdArchive (JKRDvdArchive.cpp): the class layouts below are its (and its bases') members. */
#pragma use_lmw_stmw on

/* The original is C++: virtual calls only match as such. The functions keep C linkage for their fn_ names. */
#pragma cplusplus on
#undef NULL
#define NULL 0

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

typedef struct SDIDirEntry {
    /* 0x00 */ u32 type;
    /* 0x04 */ u32 nameOffset;
    /* 0x08 */ u16 unk_0x8;
    /* 0x0A */ u16 numEntries;
    /* 0x0C */ u32 firstFileIndex;
} SDIDirEntry; // size 0x10

typedef struct SDIFileEntry {
    /* 0x00 */ u16 fileID;
    /* 0x02 */ u16 hash;
    /* 0x04 */ u32 typeFlagsAndNameOffset;
    /* 0x08 */ u32 dataOffset;
    /* 0x0C */ u32 dataSize;
    /* 0x10 */ void* data;
} SDIFileEntry; // size 0x14

typedef struct SArcDataInfo {
    /* 0x00 */ u32 numNodes;
    /* 0x04 */ u32 nodeOffset;
    /* 0x08 */ u32 numFileEntries;
    /* 0x0C */ u32 fileEntryOffset;
    /* 0x10 */ u32 stringTableLength;
    /* 0x14 */ u32 stringTableOffset;
} SArcDataInfo; // size 0x18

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

/* JKRDvdFile's virtual destructor, for deletes through the vtable. */
class JKRDvdFile {
public:
    /* 0x08 */ virtual ~JKRDvdFile();
};

typedef struct JKRDvdArchive {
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
    /* 0x64 */ s32 mDataOffset; /* where the files' data starts in the archive */
    /* 0x68 */ JKRDvdFile* mDvdFile;
} JKRDvdArchive;

extern "C" {
extern u8 lbl_80498D88[];       /* JKRDvdArchive's vtable */
extern JSUPtrList lbl_8052E844; /* sVolumeList */

void* fn_8007BC7C(JKRDvdArchive* self, s32 entryNum, s32 mountMode); /* JKRArchive::JKRArchive */
void fn_800842AC(void* dst, void* src, u32 size);                    /* JKRHeap::copyMemory */
u8 fn_80087010(JSUPtrList* self, JSUPtrLink* link);                  /* JSUPtrList::append */
JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 flag);                 /* JSUPtrList::~JSUPtrList */
void dtor_80084580(void* ptr);                                       /* operator delete */

void* fn_8007BD24(JKRDvdArchive* self, s16 flag);                    /* JKRArchive::~JKRArchive */
void fn_800838F4(void* ptr, JKRHeap* heap);                          /* JKRHeap::free */
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);                  /* JSUPtrList::remove */

JSUPtrList* fn_8007FB14(JSUPtrList* self, s16 flag); /* JSUList<JKRArchive>::~JSUList */
JKRDvdArchive* fn_8007FB68(JKRDvdArchive* self, s32 entryNum, s32 mountDirection);
JKRDvdArchive* fn_8007FC18(JKRDvdArchive* self, s16 flag); /* JKRDvdArchive::~JKRDvdArchive */
u8 fn_8007FD44(JKRDvdArchive* self, s32 entryNum); /* JKRDvdArchive::open */
void* fn_80080118(JKRDvdArchive* self, void* buffer, u32 bufferSize, SDIFileEntry* fileEntry, u32* resourceSize);
u32 fn_80080214(s32 entryNum, u32 offset, u32 size, void* dst, u32 dstLength, s32 fileCompression,
                                 s32 archiveCompression); /* JKRDvdArchive::fetchResource_subroutine */
void* fn_8007FFF0(JKRDvdArchive* self, SDIFileEntry* fileEntry, u32* resourceSize); /* JKRDvdArchive::fetchResource */
u32 fn_80080414(s32 entryNum, u32 offset, u32 size, JKRHeap* heap, s32 fileCompression, s32 archiveCompression,
                                 void** outBuffer); /* JKRDvdArchive::fetchResource_subroutine, allocating the buffer */

SDIFileEntry* fn_8007C640(const JKRDvdArchive* self, const void* resource); /* JKRArchive::findPtrResource */
u32 fn_80080630(JKRDvdArchive* self, const void* resource);                 /* JKRDvdArchive::getExpandedResSize */

void DCInvalidateRange(void* addr, u32 length);
void* fn_80080828(s32 entryNum, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap, s32 allocDirection,
                  u32 offset, s32* compression, u32* returnSize);       /* JKRDvdRipper::loadToMainRAM */
void* fn_80083868(u32 size, int alignment, JKRHeap* heap);              /* JKRHeap::alloc */
void fn_8008A324(const char* file, int line, const char* format, ...); /* JUTException::panic_f */

extern const char lbl_8053B6F8[3]; /* "%s" */

extern const char lbl_8045E228[] = "JKRDvdArchive.cpp";
extern const char lbl_8045E23C[] = "Sorry, not applied for SZP archive.\n";
extern const char lbl_8045E264[] = "??? bad sequence\n";
extern const char lbl_8045E278[] = "Sorry, not applied SZP archive.\n";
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
    /* 0x10 */ u8 unk_0x10[0x10];
} SArcHeader; // size 0x20

extern "C" {
extern JKRHeap* lbl_8053A8A8; /* JKRHeap::sSystemHeap */

void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);  /* operator new */
JKRDvdFile* fn_8007E854(JKRDvdFile* self, s32 entryNum);    /* JKRDvdFile::JKRDvdFile */
void* fn_800838C8(JKRHeap* heap, u32 size, int alignment);  /* JKRHeap::alloc */
void fn_8008393C(JKRHeap* heap, void* ptr);                 /* JKRHeap::free */
s32 fn_8006A258(s32 n);                                     /* abs */
void* memset(void* dst, int val, u32 n);
}

inline void* JKRAllocFromSysHeap(u32 size, int alignment) {
    return fn_800838C8(lbl_8053A8A8, size, alignment);
}

inline void JKRFreeToSysHeap(void* ptr) {
    fn_8008393C(lbl_8053A8A8, ptr);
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

JSUPtrList* fn_8007FB14(JSUPtrList* self, s16 flag) {
    if (self != NULL) {
        fn_80086EDC(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JKRDvdArchive* fn_8007FB68(JKRDvdArchive* self, s32 entryNum, s32 mountDirection) {
    fn_8007BC7C(self, entryNum, 3);
    self->vtbl = lbl_80498D88;
    self->mMountDirection = mountDirection;
    if (!fn_8007FD44(self, entryNum)) {
        return self;
    }
    self->mVolumeType = 'RARC';
    self->mVolumeName = self->mStringTable + self->mNodes->nameOffset;
    fn_80087010(&lbl_8052E844, &self->mFileLoaderLink);
    self->mIsMounted = TRUE;
    return self;
}

JKRDvdArchive* fn_8007FC18(JKRDvdArchive* self, s16 flag) {
    if (self != NULL) {
        self->vtbl = lbl_80498D88;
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

u8 fn_8007FD44(JKRDvdArchive* self, s32 entryNum) {
    SArcHeader* header;
    int alignment;
    SDIFileEntry* fileEntry;
    u8 compressedFiles;
    u32 i;

    self->mArcInfoBlock = NULL;
    self->mDataOffset = 0;
    self->mNodes = NULL;
    self->mFiles = NULL;
    self->mStringTable = NULL;

    JKRDvdFile* dvdFile = (JKRDvdFile*)fn_8008440C(0xF8, lbl_8053A8A8, 0);
    if (dvdFile != NULL) {
        dvdFile = fn_8007E854(dvdFile, entryNum);
    }
    self->mDvdFile = dvdFile;
    if (self->mDvdFile == NULL) {
        self->mMountMode = 0;
        return FALSE;
    }

    header = (SArcHeader*)JKRAllocFromSysHeap(sizeof(SArcHeader), 0x20);
    if (header == NULL) {
        self->mMountMode = 0;
        goto cleanup;
    }

    fn_80080828(entryNum, (u8*)header, 1, sizeof(SArcHeader), NULL, 1, 0, &self->mCompression, NULL);
    DCInvalidateRange(header, sizeof(SArcHeader));

    alignment = self->mMountDirection == 1 ? 0x20 : -0x20;
    self->mArcInfoBlock = (SArcDataInfo*)JKRAllocFromHeap(self->mHeap, header->fileDataOffset, alignment);
    if (self->mArcInfoBlock == NULL) {
        self->mMountMode = 0;
        goto cleanup;
    }

    fn_80080828(entryNum, (u8*)self->mArcInfoBlock, 1, header->fileDataOffset, NULL, 1, sizeof(SArcHeader), NULL, NULL);
    DCInvalidateRange(self->mArcInfoBlock, header->fileDataOffset);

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
            JKRFreeToSysHeap(self->mArcInfoBlock);
            self->mMountMode = 0;
            goto cleanup;
        }
        memset(self->mExpandedSize, 0, self->mArcInfoBlock->numFileEntries * sizeof(s32));
    }
    self->mDataOffset = header->headerLength + header->fileDataOffset;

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

void* fn_8007FFF0(JKRDvdArchive* self, SDIFileEntry* fileEntry, u32* resourceSize) {
    u32 localSize;
    void* buffer;

    if (resourceSize == NULL) {
        resourceSize = &localSize;
    }
    s32 compression = JKRConvertAttrToCompressionType(fileEntry->typeFlagsAndNameOffset >> 24);

    if (fileEntry->data == NULL) {
        u32 size = fn_80080414(self->mEntryNum, self->mDataOffset + fileEntry->dataOffset, fileEntry->dataSize,
                               self->mHeap, compression, self->mCompression, &buffer);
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

void* fn_80080118(JKRDvdArchive* self, void* buffer, u32 bufferSize, SDIFileEntry* fileEntry, u32* resourceSize) {
    u32 fileSize = fileEntry->dataSize;
    u32 size = fileSize;
    s32 compression = JKRConvertAttrToCompressionType(fileEntry->typeFlagsAndNameOffset >> 24);

    if (fileEntry->data == NULL) {
        size = fn_80080214(self->mEntryNum, self->mDataOffset + fileEntry->dataOffset, fileSize, buffer,
                           bufferSize & ~0x1F, compression, self->mCompression);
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

u32 fn_80080214(s32 entryNum, u32 offset, u32 size, void* dst, u32 dstLength, s32 fileCompression,
                s32 archiveCompression) {
    u32 alignedSize = (size + 0x1F) & ~0x1F;
    u32 alignedDstLength = dstLength & ~0x1F;

    switch (archiveCompression) {
        case 0:
            switch (fileCompression) {
                case 0:
                    if (alignedSize > alignedDstLength) {
                        alignedSize = alignedDstLength;
                    }
                    fn_80080828(entryNum, (u8*)dst, 0, alignedSize, NULL, 1, offset, NULL, NULL);
                    DCInvalidateRange(dst, alignedSize);
                    return alignedSize;
                case 1:
                case 2: {
                    u8 headerBuffer[0x40];
                    u8* header = (u8*)(((u32)headerBuffer + 0x1F) & ~0x1F);
                    fn_80080828(entryNum, header, 2, 0x20, NULL, 1, offset, NULL, NULL);
                    DCInvalidateRange(header, 0x20);
                    u32 expandSize = JKRDecompExpandSize(header);
                    u32 alignedExpandSize = (expandSize + 0x1F) & ~0x1F;
                    if (alignedExpandSize > alignedDstLength) {
                        alignedExpandSize = alignedDstLength;
                    }
                    fn_80080828(entryNum, (u8*)dst, 1, alignedExpandSize, NULL, 1, offset, NULL, NULL);
                    DCInvalidateRange(dst, alignedExpandSize);
                    return expandSize;
                }
            }
        case 2:
            if (size > alignedDstLength) {
                size = alignedDstLength;
            }
            fn_80080828(entryNum, (u8*)dst, 1, size, NULL, 1, offset, NULL, NULL);
            DCInvalidateRange(dst, size);
            return size;
        case 1:
            fn_8008A324(lbl_8045E228, 649, lbl_8053B6F8, lbl_8045E23C);
        default:
            fn_8008A324(lbl_8045E228, 653, lbl_8053B6F8, lbl_8045E264);
            return 0;
    }
}

u32 fn_80080414(s32 entryNum, u32 offset, u32 size, JKRHeap* heap, s32 fileCompression, s32 archiveCompression,
                void** outBuffer) {
    u32 alignedSize = (size + 0x1F) & ~0x1F;
    u8* buffer;

    switch (archiveCompression) {
        case 0:
            switch (fileCompression) {
                case 0:
                    buffer = (u8*)JKRAllocFromHeap(heap, alignedSize, 0x20);
                    fn_80080828(entryNum, buffer, 0, alignedSize, NULL, 1, offset, NULL, NULL);
                    DCInvalidateRange(buffer, alignedSize);
                    *outBuffer = buffer;
                    return alignedSize;
                case 1:
                case 2: {
                    u8 headerBuffer[0x40];
                    u8* header = (u8*)(((u32)headerBuffer + 0x1F) & ~0x1F);
                    fn_80080828(entryNum, header, 2, 0x20, NULL, 1, offset, NULL, NULL);
                    DCInvalidateRange(header, 0x20);
                    u32 expandSize = JKRDecompExpandSize(header);
                    buffer = (u8*)JKRAllocFromHeap(heap, expandSize, 0x20);
                    fn_80080828(entryNum, buffer, 1, expandSize, NULL, 1, offset, NULL, NULL);
                    DCInvalidateRange(buffer, expandSize);
                    *outBuffer = buffer;
                    return expandSize;
                }
            }
        case 2:
            buffer = (u8*)JKRAllocFromHeap(heap, alignedSize, 0x20);
            fn_80080828(entryNum, buffer, 1, size, NULL, 1, offset, NULL, NULL);
            DCInvalidateRange(buffer, size);
            *outBuffer = buffer;
            return alignedSize;
        case 1:
            fn_8008A324(lbl_8045E228, 754, lbl_8053B6F8, lbl_8045E278);
        default:
            fn_8008A324(lbl_8045E228, 758, lbl_8053B6F8, lbl_8045E264);
            return 0;
    }
}

u32 fn_80080630(JKRDvdArchive* self, const void* resource) {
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
    fn_80080828(self->mEntryNum, header, 2, 0x20, NULL, 1, self->mDataOffset + fileEntry->dataOffset, NULL, NULL);
    DCInvalidateRange(header, 0x20);
    expandSize = JKRDecompExpandSize(header);
    ((JKRArchive*)self)->setExpandSize(fileEntry, expandSize);
    return expandSize;
}

