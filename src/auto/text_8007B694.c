/* Functions from 0x8007B694 to 0x8007ECD4, found by decomp-toolkit. */
#include "common.h"
extern void* lbl_80498D40[];


#pragma use_lmw_stmw on

/* JSystem's JKernel. */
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

typedef struct JKRHeap {
    /* 0x00 */ u8 unk_0x0[0x5C];
    /* 0x5C */ JSUPtrList mDisposerList;
} JKRHeap;

typedef struct JKRDisposer {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ JKRHeap* mHeap;
    /* 0x08 */ JSUPtrLink mLink;
} JKRDisposer; // size 0x18

typedef void* OSMessage;

typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x0[0x20];
} OSMessageQueue; // size 0x20

typedef struct JKRDecompCommand {
    /* 0x00 */ u32 unk_0x0;
    /* 0x04 */ u8* mSrcBuffer;
    /* 0x08 */ u8* mDstBuffer;
    /* 0x0C */ u32 mSrcLength;
    /* 0x10 */ u32 mDstLength;
    /* 0x14 */ void (*mCallback)(u32);
    /* 0x18 */ struct JKRDecompCommand* mThis;
    /* 0x1C */ OSMessageQueue* unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ void* mAMCommand;
    /* 0x28 */ OSMessageQueue mMessageQueue;
    /* 0x48 */ OSMessage mMessage;
} JKRDecompCommand; // size 0x4C

typedef struct OSThread OSThread;

typedef struct OSMutex {
    /* 0x00 */ u8 unk_0x0[0x18];
} OSMutex; // size 0x18

typedef struct DVDFileInfo {
    /* 0x00 */ u8 unk_0x0[0x34];
    /* 0x34 */ u32 length;
    /* 0x38 */ void* callback;
} DVDFileInfo; // size 0x3C

typedef void (*DVDCallback)(s32 result, DVDFileInfo* fileInfo);

typedef struct JKRDvdFile {
    /* 0x00 */ JKRDisposer mDisposer;
    /* 0x18 */ u8 mIsAvailable;
    /* 0x19 */ u8 unk_0x19[3];
    /* 0x1C */ OSMutex mMutex;
    /* 0x34 */ OSMutex unk_0x34;
    /* 0x4C */ u32 unk_0x4C;
    /* 0x50 */ u32 unk_0x50;
    /* 0x54 */ u32 unk_0x54;
    /* 0x58 */ u32 unk_0x58;
    /* 0x5C */ DVDFileInfo mFileInfo;
    /* 0x98 */ struct JKRDvdFile* mThis; /* the DVD callback finds the file here, right after its DVDFileInfo */
    /* 0x9C */ OSMessageQueue unk_0x9C;
    /* 0xBC */ OSMessage unk_0xBC;
    /* 0xC0 */ OSMessageQueue mMessageQueue;
    /* 0xE0 */ OSMessage mMessage;
    /* 0xE4 */ JSUPtrLink mDvdLink;
    /* 0xF4 */ OSThread* mThread;
} JKRDvdFile; // size 0xF8

/* What a JKRDvdFile's DVD callback is given: the file info and the owner behind it. */
typedef struct JKRDvdFileInfo {
    /* 0x00 */ DVDFileInfo mFileInfo;
    /* 0x3C */ JKRDvdFile* mFile;
} JKRDvdFileInfo;

extern u8 lbl_80498D50[]; /* JKRDisposer's vtable */

s32 fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags);  // OSSendMessage
s32 fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags); // OSReceiveMessage
void fn_80043568(OSMutex* mutex);                                      // OSLockMutex
void fn_80043644(OSMutex* mutex);                                      // OSUnlockMutex
OSThread* fn_80045214(void);                                           // OSGetCurrentThread
s32 fn_80048784(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, DVDCallback callback,
                s32 prio); // DVDReadAsyncPrio
s32 fn_8007EC48(JKRDvdFile* self);
void fn_8007EC9C(s32 result, DVDFileInfo* fileInfo);

JKRDisposer* fn_8007E75C(JKRDisposer* self, s16 shouldDelete); // JKRDisposer's destructor
void dtor_80084580(void* ptr);
void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count);
JKRHeap* fn_80083B50(void* ptr);
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object);
void* fn_80086E44(JSUPtrLink* self, s16 shouldDelete);
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment); // operator new

extern OSMessage lbl_80498D00[8];     // JKRDecomp::sMessageBuffer
extern OSMessageQueue lbl_80498D20;   // JKRDecomp::sMessageQueue
extern JKRHeap* lbl_8053A8A8;         // sSystemHeap

void fn_8007B248(void* command); // JKRAramPiece::sendCommand
void fn_8007E2DC(u8* src, u8* dst, u32 srcLength, u32 dstLength);
void fn_8007E368(u8* src, u8* dst, u32 srcLength, u32 dstLength); // JKRDecomp::decodeSZP
void fn_8007E50C(u8* src, u8* dst, u32 srcLength, u32 dstLength); // JKRDecomp::decodeSZS

/* Reads a big-endian word */
#define READ_U32_BE(ptr, offset)                                                                                       \
    (((u32)(ptr)[(offset)] << 24) | ((u32)(ptr)[(offset) + 1] << 16) | ((u32)(ptr)[(offset) + 2] << 8) |               \
     (u32)(ptr)[(offset) + 3])

s32 fn_8007E5F0(u8* src);                                         // JKRDecomp::checkCompressed
JKRDecompCommand* fn_8007E668(JKRDecompCommand* self);
JKRDecompCommand* fn_8007E6B8(JKRDecompCommand* self, s16 shouldDelete);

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

typedef struct JKRArchive {
    /* 0x00 */ JKRDisposer mDisposer;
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
} JKRArchive;

extern u8 lbl_80498C60[];        // JKRArchive's vtable
extern u32 lbl_8053A7F0;         // JKRArchive::sCurrentDirID
extern JKRArchive* lbl_8053A8A0; // JKRFileLoader::sCurrentVolume
extern JKRHeap* lbl_8053A8AC;    // JKRHeap::sCurrentHeap
extern JSUPtrList lbl_8052E844;  // JKRFileLoader::sVolumeList

s32 fn_8004810C(const char* path); // DVDConvertPathToEntrynum
JKRArchive* fn_8007C9C0(s32 entryNum, s32 mountMode, JKRHeap* heap, s32 mountDirection); // JKRArchive::mount

/* Constructors of the archive classes JKRArchive::mount creates, by mount mode (1 to 4). */
JKRArchive* fn_800845F0(JKRArchive* self, s32 entryNum, s32 mountDirection); // size 0x70
JKRArchive* fn_80079F38(JKRArchive* self, s32 entryNum, s32 mountDirection); // JKRAramArchive, size 0x6C
JKRArchive* fn_8007FB68(JKRArchive* self, s32 entryNum, s32 mountDirection); // JKRDvdArchive, size 0x6C
JKRArchive* fn_8007D2B8(JKRArchive* self, s32 entryNum, s32 mountDirection); // size 0x80

/* A path component, lower-cased and hashed. */
typedef struct JKRArcName {
    /* 0x000 */ u16 mHash;
    /* 0x002 */ u16 mLength;
    /* 0x004 */ char mString[0x100 + 1];
} JKRArcName;

s32 fn_8006A36C(s32 c);                              // tolower
s32 fn_8006D828(const char* a, const char* b);       // strcmp
void fn_8007C6F4(JKRArcName* self, const char* name); // JKRArchive::CArcName::store
const char* fn_8007C78C(JKRArcName* self, const char* name, char endChar); // JKRArchive::CArcName::store
void* fn_80083120(JKRArchive* self);                 // JKRFileLoader's constructor
void* fn_80083178(JKRArchive* self, s16 shouldDelete); // JKRFileLoader's destructor

void fn_800838F4(void* ptr, JKRHeap* heap);                                   // JKRHeap::free
SDIDirEntry* fn_8007BDD0(JKRArchive* self, const char* path, u32 directoryId); // JKRArchive::findDirectory
void fn_8007C6F4(JKRArcName* self, const char* name);                         // JKRArchive::CArcName::store
SDIFileEntry* fn_8007C640(JKRArchive* self, void* resource);                  // JKRArchive::findPtrResource

/* JKRArchive's virtual functions, for calls through the vtable. */
#pragma cplusplus on
class JKRFileLoader {
public:
    /* 0x08 */ virtual ~JKRFileLoader();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual u8 becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* path);
    /* 0x1C */ virtual u32 readResource(void* buffer, u32 size, const char* path);
    /* 0x20 */ virtual u32 readResource(void* buffer, u32 size, u32 type, const char* path);
    /* 0x24 */ virtual void removeResourceAll();
    /* 0x28 */ virtual u8 removeResource(void* resource);
    /* 0x2C */ virtual u8 detachResource(void* resource);
    /* 0x30 */ virtual u32 getResSize(const void* resource) const;
    /* 0x34 */ virtual u32 countFile(const char* path) const;
    /* 0x38 */ virtual void* getFirstFile(const char* path) const;
};

class JKRArchiveBase : public JKRFileLoader {
public:
    /* 0x3C */ virtual u32 getExpandedResSize(const void* resource) const;
    /* 0x40 */ virtual void* fetchResource(SDIFileEntry* fileEntry, u32* returnSize) = 0;
    /* 0x44 */ virtual void* fetchResource(void* buffer, u32 bufferSize, SDIFileEntry* fileEntry, u32* returnSize) = 0;
    /* 0x48 */ virtual void setExpandSize(SDIFileEntry* fileEntry, u32 expandSize);
    /* 0x4C */ virtual u32 getExpandSize(SDIFileEntry* fileEntry) const;
};
#pragma cplusplus reset

/* JKRArchive::SDirEntry */
typedef struct SDirEntry {
    /* 0x0 */ u8 mFlags;
    /* 0x2 */ u16 mId;
    /* 0x4 */ const char* mName;
} SDirEntry;

SDIFileEntry* fn_8007C140(JKRArchive* self, u32 type, const char* name);        // JKRArchive::findTypeResource
SDIFileEntry* fn_8007C234(JKRArchive* self, const char* path, u32 directoryId); // JKRArchive::findFsResource
SDIFileEntry* fn_8007C574(JKRArchive* self, u32 index);                         // JKRArchive::findIdxResource

typedef struct JKRArcFinder {
    /* 0x00 */ u8 unk_0x0[0x10];
    /* 0x10 */ u8 mIsAvailable;
    /* 0x11 */ u8 mIsDir;
    /* 0x14 */ JKRArchive* mArchive;
    /* 0x18 */ s32 mStartIndex;
    /* 0x1C */ s32 mEndIndex;
    /* 0x20 */ s32 mNextIndex;
} JKRArcFinder; // size 0x24

extern u8 lbl_80498CB0[];        // JKRMemArchive's vtable
extern JSUPtrList lbl_8052E844;  // JKRFileLoader::sVolumeList

u8 fn_80087010(JSUPtrList* self, JSUPtrLink* link);                                             // JSUPtrList::prepend
u8 fn_8007D4B8(JKRArchive* self, s32 entryNum);                                                 // JKRMemArchive::open
JKRArcFinder* fn_80082F8C(JKRArcFinder* self, JKRArchive* archive, s32 startIndex, s32 numEntries); // JKRArcFinder's constructor

typedef struct JKRThread {
    /* 0x00 */ JKRDisposer mDisposer;
    /* 0x18 */ u8 unk_0x18[0x14];
    /* 0x2C */ OSThread* mThreadRecord;
    /* 0x30 */ u8 unk_0x30[0x4C];
} JKRThread; // size 0x7C

typedef struct JKRAramStream {
    /* 0x00 */ JKRThread mThread;
} JKRAramStream; // size 0x7C

typedef struct JKRAramStreamCommand {
    /* 0x00 */ s32 mType; /* 1: read, 2: write */
    /* 0x04 */ u32 mAramAddress;
    /* 0x08 */ u32 mSize;
    /* 0x0C */ u32 unk_0xC;
    /* 0x10 */ void* mStream;
    /* 0x14 */ u32 mOffset;
    /* 0x18 */ u32* mReturnSize;
    /* 0x1C */ u8* mTransferBuffer;
    /* 0x20 */ u32 mTransferBufferSize;
    /* 0x24 */ JKRHeap* mHeap;
    /* 0x28 */ u8 mAllocatedTransferBuffer;
    /* 0x2C */ u32 unk_0x2C;
    /* 0x30 */ OSMessageQueue mMessageQueue;
    /* 0x50 */ OSMessage mMessage;
    /* 0x54 */ u32 unk_0x54;
    /* 0x58 */ u32 unk_0x58;
} JKRAramStreamCommand; // size 0x5C

extern u8* lbl_8053A7E4;      // JKRAramStream::sTransBuffer
extern u32 lbl_8053A7E8;      // JKRAramStream::sTransSize
extern JKRHeap* lbl_8053A7EC; // JKRAramStream::sTransHeap

#pragma cplusplus on
class JSURandomInputStream {
public:
    /* 0x08 */ virtual ~JSURandomInputStream();
    /* 0x0C */ virtual s32 getAvailable() const;
    /* 0x10 */ virtual s32 skip(s32 count);
    /* 0x14 */ virtual u32 readData(void* buffer, s32 size);
    /* 0x18 */ virtual s32 getLength() const;
    /* 0x1C */ virtual s32 getPosition() const;
};
#pragma cplusplus reset

/* JKRFile's virtual functions, for calls through the vtable. */
#pragma cplusplus on
class JKRFile {
public:
    /* 0x08 */ virtual ~JKRFile();
    /* 0x0C */ virtual u8 open(const char* path);
    /* 0x10 */ virtual void close();
    /* 0x14 */ virtual s32 readData(void* addr, s32 length, s32 offset);
    /* 0x18 */ virtual s32 writeData(const void* addr, s32 length, s32 offset);
    /* 0x1C */ virtual s32 getFileSize() const;
};
#pragma cplusplus reset

#pragma cplusplus on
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

extern "C" {
u32 fn_8007A9A8(u32 address, u32 size, JKRHeap* heap, s32 compression,
                void** outBuffer); /* JKRAramArchive::fetchResource_subroutine */
u32 fn_80080414(s32 entryNum, u32 offset, u32 size, JKRHeap* heap, s32 fileCompression, s32 archiveCompression,
                void** outBuffer); /* JKRDvdArchive::fetchResource_subroutine */

/* The same, into a buffer the caller provides */
u32 fn_80084A44(u8* src, u32 srcLength, u8* dst, u32 dstLength, int compression); /* JKRMemArchive */
u32 fn_8007A8E8(u32 address, u32 size, void* buffer, u32 bufferSize, s32 compression); /* JKRAramArchive */
u32 fn_80080214(s32 entryNum, u32 offset, u32 size, void* dst, u32 dstLength, s32 fileCompression,
                s32 archiveCompression); /* JKRDvdArchive */

void fn_800842AC(void* dst, void* src, u32 size); /* JKRHeap::copyMemory */

extern const char lbl_8045E1C0[];  /* "JKRCompArchive.cpp" */
extern const char lbl_8045E1D4[];  /* "illegal archive." */
extern const char lbl_8053B6E8[3]; /* "%s" */
}

extern "C" {
void DCInvalidateRange(void* addr, u32 length);
void* fn_800795F0(u32 address, void* buffer, u32 size, s32 expandSwitch, u32 bufferSize, JKRHeap* heap, s32 id,
                  u32* resourceSize); /* JKRAram::aramToMainRam */
void* fn_80080828(s32 entryNum, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap, s32 allocDirection,
                  u32 offset, s32* compression, u32* returnSize); /* JKRDvdRipper::loadToMainRAM */

extern const char lbl_8045E1C0[]; /* "JKRCompArchive.cpp" */
extern const char lbl_8045E1E8[]; /* "illegal resource." */
extern const char lbl_8053B6E8[3]; /* "%s" */
}

/* Size of the data once expanded, from the header of a SZP / SZS file */
inline u32 JKRDecompExpandSize(const u8* src) {
    return (src[4] << 24) | (src[5] << 16) | (src[6] << 8) | src[7];
}

/* JSystem's JKRCompArchive; member names from there */
struct JKRCompArchive {
    /* 0x00 */ JKRArchive mArchive;
    /* 0x64 */ u32 mMemPart; /* address of the part of the data kept in main memory */
    /* 0x68 */ JKRAramBlock* mAramPart;
    /* 0x6C */ u32 mDvdOffset; /* where the data left on the disc starts in the file */
    /* 0x70 */ JKRFile* mDvdFile;
    /* 0x74 */ u32 mSizeOfMemPart;
    /* 0x78 */ u32 mSizeOfAramPart;
    /* 0x7C */ u32 unk_0x7C;
}; // size 0x80
#pragma cplusplus reset

extern u8 lbl_80498B90[];             // JKRFile's vtable
extern u8 lbl_80498D60[];             // JKRDvdFile's vtable
extern JSUPtrList lbl_8052E820;       // JKRDvdFile::sDvdList
extern const char lbl_8045E200[];     // "JKRDvdFile.cpp"
extern const char lbl_8045E210[];
extern const char lbl_8053B6F0[3];    // "%s"

void fn_80043530(OSMutex* mutex);                                       // OSInitMutex
BOOL fn_80048474(const char* fileName, DVDFileInfo* fileInfo);          // DVDOpen
BOOL fn_8004853C(DVDFileInfo* fileInfo);                                // DVDClose
s32 fn_8004A9EC(DVDFileInfo* fileInfo);                                 // DVDGetCommandBlockStatus
void fn_8008A324(const char* file, int line, const char* format, ...);  // JUTException::panic_f

extern OSMessage lbl_80498C20[4];     // JKRAramStream::sMessageBuffer
extern OSMessageQueue lbl_80498C30;   // JKRAramStream::sMessageQueue
extern u8 lbl_80498C50[];             // JKRAramStream's vtable
extern JKRAramStream* lbl_8053A7E0;   // JKRAramStream::sAramStreamObject

s32 fn_80045D44(OSThread* thread);                                                 // OSResumeThread
JKRThread* fn_80085474(JKRThread* self, u32 stackSize, s32 messageCount, s32 priority); // JKRThread's constructor
JKRAramStream* fn_8007B704(JKRAramStream* self, s32 priority);
JKRAramStreamCommand* fn_8007BC24(JKRAramStreamCommand* self);                     // JKRAramStreamCommand's constructor
s32 fn_8007B824(JKRAramStreamCommand* command);                                    // JKRAramStream::readFromAram
s32 fn_8007B82C(JKRAramStreamCommand* command);                                    // JKRAramStream::writeToAram
void fn_8007BBD0(u8* buffer, u32 size, JKRHeap* heap);                             // JKRAramStream::setTransBuffer

JKRAramStream* fn_8007B694(s32 priority) {
    if (lbl_8053A7E0 == NULL) {
        JKRAramStream* stream = (JKRAramStream*)fn_8008440C(sizeof(JKRAramStream), lbl_8053A8A8, 0);

        if (stream != NULL) {
            stream = fn_8007B704(stream, priority);
        }
        lbl_8053A7E0 = stream;
        fn_8007BBD0(NULL, 0, NULL);
    }
    return lbl_8053A7E0;
}

JKRAramStream* fn_8007B704(JKRAramStream* self, s32 priority) {
    fn_80085474(&self->mThread, 0x4000, 0x10, priority);
    self->mThread.mDisposer.vtbl = lbl_80498C50;
    fn_80045D44(self->mThread.mThreadRecord);
    return self;
}

void* fn_80085674(void* self, s16 flag);
void* fn_8007B754(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_80498C50;
        fn_80085674(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void* fn_8007B7B4(void* self) {
    JKRAramStreamCommand* command;

    fn_80042EBC(&lbl_80498C30, lbl_80498C20, 4);
    for (;;) {
        fn_80042FE4(&lbl_80498C30, (OSMessage*)&command, 1);
        switch (command->mType) {
        case 1:
            fn_8007B824(command);
            break;
        case 2:
            fn_8007B82C(command);
            break;
        }
    }
}

s32 fn_8007B824(JKRAramStreamCommand* command) {
    return 1;
}

/* JKRHeap's virtual functions, for calls through the vtable. */
#pragma cplusplus on
class JKRHeapBase {
public:
    /* 0x08 */ virtual ~JKRHeapBase();
    /* 0x0C */ virtual void callAllDisposer();
    /* 0x10 */ virtual u32 getHeapType();
    /* 0x14 */ virtual bool check();
    /* 0x18 */ virtual bool dump_sort();
    /* 0x1C */ virtual bool dump();
};

extern "C" {
extern const char lbl_8045E190[]; // "JKRAramStream.cpp"
extern const char lbl_8045E1A4[]; // ":::Cannot alloc memory\n"
extern const char lbl_8053B6E0[3]; // "%s"

void* fn_80083868(u32 size, int alignment, JKRHeap* heap);                              // JKRHeap::alloc
void* fn_800838C8(JKRHeap* heap, u32 size, int alignment);                              // JKRHeap::alloc
BOOL fn_8007B268(s32 direction, u32 source, u32 destination, u32 length, void* block); // JKRAramPiece::orderSync
s32 fn_80086AF8(JSURandomInputStream* self, void* buffer, s32 length);                  // JSUInputStream::read
s32 fn_80086D7C(JSURandomInputStream* self, s32 offset, s32 whence);                    // JSURandomInputStream::seek
}

inline void* JKRAllocFromHeap(JKRHeap* heap, u32 size, int alignment) {
    return fn_80083868(size, alignment, heap);
}

inline void* JKRAllocFromSysHeap(u32 size, int alignment) {
    return fn_800838C8(lbl_8053A8A8, size, alignment);
}

inline void JKRFree(void* ptr) {
    fn_800838F4(ptr, 0);
}

/* JKRAramStream::writeToAram */
extern "C" s32 fn_8007B82C(JKRAramStreamCommand* command) {
    u32 size = command->mSize;
    u32 offset = command->mOffset;
    u32 writtenLength = 0;
    u32 destination = command->mAramAddress;
    u8* buffer = command->mTransferBuffer;
    u32 bufferSize = command->mTransferBufferSize;
    JKRHeap* heap = command->mHeap;

    if (buffer != 0) {
        bufferSize = bufferSize != 0 ? bufferSize : 0x8000;
        command->mTransferBufferSize = bufferSize;
        command->mAllocatedTransferBuffer = false;
    } else {
        bufferSize = bufferSize != 0 ? bufferSize : 0x8000;
        if (heap != 0) {
            buffer = (u8*)JKRAllocFromHeap(heap, bufferSize, -0x20);
            command->mTransferBuffer = buffer;
        } else {
            buffer = (u8*)JKRAllocFromSysHeap(bufferSize, -0x20);
            command->mTransferBuffer = buffer;
        }
        command->mTransferBufferSize = bufferSize;
        command->mAllocatedTransferBuffer = true;
    }

    if (buffer == 0) {
        if (heap == 0) {
            ((JKRHeapBase*)lbl_8053A8AC)->dump();
        } else {
            ((JKRHeapBase*)heap)->dump();
        }
        fn_8008A324(lbl_8045E190, 172, lbl_8053B6E0, lbl_8045E1A4);
    }

    if (buffer != 0) {
        fn_80086D7C((JSURandomInputStream*)command->mStream, offset, 0);
        while (size != 0) {
            u32 length = size > bufferSize ? bufferSize : size;

            if (fn_80086AF8((JSURandomInputStream*)command->mStream, buffer, length) == 0) {
                writtenLength = 0;
                break;
            }
            fn_8007B268(0, (u32)buffer, destination, length, 0);
            size -= length;
            writtenLength += length;
            destination += length;
            if (command->mReturnSize != 0) {
                *command->mReturnSize += length;
            }
        }
        if (command->mAllocatedTransferBuffer) {
            JKRFree(buffer);
            command->mAllocatedTransferBuffer = false;
        }
    }
    fn_80042F1C(&command->mMessageQueue, (OSMessage)writtenLength, 0);
    return writtenLength;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_8007BA18(const JSURandomInputStream* self) {
    return self->getLength() - self->getPosition();
}

#pragma cplusplus reset

/* JKRAramStream::write_StreamToAram_Async */
JKRAramStreamCommand* fn_8007BA74(void* stream, u32 address, u32 size, u32 offset, u32* returnSize) {
    JKRAramStreamCommand* command =
        (JKRAramStreamCommand*)fn_8008440C(sizeof(JKRAramStreamCommand), lbl_8053A8A8, -4);

    if (command != NULL) {
        command = fn_8007BC24(command);
    }
    command->mType = 2;
    command->mAramAddress = address;
    command->mSize = size;
    command->mStream = stream;
    command->unk_0x2C = 0;
    command->mOffset = offset;
    command->mTransferBuffer = lbl_8053A7E4;
    command->mHeap = lbl_8053A7EC;
    command->mTransferBufferSize = lbl_8053A7E8;
    command->mReturnSize = returnSize;
    if (returnSize != NULL) {
        *returnSize = 0;
    }
    fn_80042EBC(&command->mMessageQueue, &command->mMessage, 1);
    fn_80042F1C(&lbl_80498C30, command, 1);
    return command;
}

/* JKRAramStream::sync */
JKRAramStreamCommand* fn_8007BB3C(JKRAramStreamCommand* command, BOOL isNonBlocking) {
    OSMessage message;

    if (!isNonBlocking) {
        fn_80042FE4(&command->mMessageQueue, &message, 1);
        if (message == NULL) {
            return NULL;
        }
        return command;
    }
    if (!fn_80042FE4(&command->mMessageQueue, &message, 0)) {
        return NULL;
    }
    if (message == NULL) {
        return NULL;
    }
    return command;
}

void fn_8007BBD0(u8* buffer, u32 size, JKRHeap* heap) {
    lbl_8053A7E4 = NULL;
    lbl_8053A7E8 = 0x8000;
    lbl_8053A7EC = NULL;
    if (buffer != NULL) {
        lbl_8053A7E4 = (u8*)(((u32)buffer + 0x1F) & ~0x1F);
    }
    if (size != 0) {
        lbl_8053A7E8 = size & ~0x1F;
    }
    if (heap != NULL && buffer == NULL) {
        lbl_8053A7EC = heap;
    }
}

JKRAramStreamCommand* fn_8007BC24(JKRAramStreamCommand* self) {
    self->mAllocatedTransferBuffer = FALSE;
    return self;
}

JKRArchive* fn_8007BC30(JKRArchive* self) {
    fn_80083120(self);
    self->mDisposer.vtbl = lbl_80498C60;
    self->mIsMounted = FALSE;
    self->mMountDirection = 1;
    return self;
}

JKRArchive* fn_8007BC7C(JKRArchive* self, s32 entryNum, s32 mountMode) {
    fn_80083120(self);
    self->mDisposer.vtbl = lbl_80498C60;
    self->mIsMounted = FALSE;
    self->mMountMode = mountMode;
    self->mMountCount = 1;
    self->unk_0x58 = 1;
    self->mHeap = fn_80083B50(self);
    if (self->mHeap == NULL) {
        self->mHeap = lbl_8053A8AC;
    }
    self->mEntryNum = entryNum;
    if (lbl_8053A8A0 == NULL) {
        lbl_8053A8A0 = self;
        lbl_8053A7F0 = 0;
    }
    return self;
}

JKRArchive* fn_8007BD24(JKRArchive* self, s16 shouldDelete) {
    if (self != NULL) {
        self->mDisposer.vtbl = lbl_80498C60;
        fn_80083178(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
/* JKRArchive::CArcName's constructor */
extern "C" JKRArcName* fn_8007C0EC(JKRArcName* self, const char** name, char endChar) {
    *name = fn_8007C78C(self, *name, endChar);
    return self;
}

/* JKRArchive::CArcName::getString */
extern "C" const char* fn_8007C130(const JKRArcName* self) {
    return self->mString;
}

/* JKRArchive::CArcName::getHash */
extern "C" u16 fn_8007C138(const JKRArcName* self) {
    return self->mHash;
}

/* JKRArchive::isSameName */
extern "C" bool fn_8007BD84(const JKRArchive* self, JKRArcName* name, u32 nameOffset, u16 nameHash) {
    u16 hash = fn_8007C138(name);

    if (hash != nameHash) {
        return false;
    }
    return fn_8006D828(self->mStringTable + nameOffset, fn_8007C130(name)) == 0;
}

extern "C" SDIDirEntry* fn_8007BDD0(JKRArchive* self, const char* path, u32 directoryId) {
    if (path == 0) {
        return self->mNodes + directoryId;
    }

    JKRArcName arcName;
    fn_8007C0EC(&arcName, &path, '/');
    SDIDirEntry* dirEntry = self->mNodes + directoryId;
    SDIFileEntry* fileEntry = self->mFiles + dirEntry->firstFileIndex;

    for (s32 i = 0; i < dirEntry->numEntries; i++) {
        if (fn_8007BD84(self, &arcName, fileEntry->typeFlagsAndNameOffset & 0xFFFFFF, fileEntry->hash)) {
            if ((fileEntry->typeFlagsAndNameOffset >> 24) & 2) {
                return fn_8007BDD0(self, path, fileEntry->dataOffset);
            }
            break;
        }
        fileEntry++;
    }
    return 0;
}
#pragma cplusplus reset

#pragma cplusplus reset

/* JKRArchive::findResType */
static inline SDIDirEntry* JKRArchive_findResType(JKRArchive* self, u32 type) {
    SDIDirEntry* node = self->mNodes;
    u32 i;

    for (i = 0; i < self->mArcInfoBlock->numNodes; i++) {
        if (node->type == type) {
            return node;
        }
        node++;
    }
    return NULL;
}

#pragma cplusplus on
extern "C" SDIFileEntry* fn_8007C140(JKRArchive* self, u32 type, const char* name) {
    if (type != 0) {
        JKRArcName arcName;
        SDIDirEntry* dirEntry;

        fn_8007C6F4(&arcName, name);
        dirEntry = JKRArchive_findResType(self, type);
        if (dirEntry != 0) {
            const JKRArchive* archive = self;
            SDIFileEntry* fileEntry = &self->mFiles[dirEntry->firstFileIndex];

            for (s32 i = 0; i < dirEntry->numEntries; i++) {
                if (fn_8007BD84(archive, &arcName, fileEntry->typeFlagsAndNameOffset & 0xFFFFFF, fileEntry->hash)) {
                    return fileEntry;
                }
                fileEntry++;
            }
        }
    }
    return 0;
}

#pragma cplusplus on
struct JKRArchiveMember {
    JKRArchive mArchive;

    bool isSameName(JKRArcName& name, u32 nameOffset, u16 nameHash) const {
        u16 hash = fn_8007C138(&name);

        if (hash != nameHash) {
            return false;
        }
        return fn_8006D828(mArchive.mStringTable + nameOffset, fn_8007C130(&name)) == 0;
    }
};

extern "C" SDIFileEntry* fn_8007C234(JKRArchive* self, const char* path, u32 directoryId) {
    if (path != 0) {
        JKRArcName arcName;
        fn_8007C0EC(&arcName, &path, '/');
        SDIDirEntry* dirEntry = &self->mNodes[directoryId];
        SDIFileEntry* fileEntry = &self->mFiles[dirEntry->firstFileIndex];

        for (int i = 0; i < dirEntry->numEntries; fileEntry++, i++) {
            if (fn_8007BD84(self, &arcName, fileEntry->typeFlagsAndNameOffset & 0xFFFFFF, fileEntry->hash)) {
                if ((fileEntry->typeFlagsAndNameOffset >> 24) & 2) {
                    return fn_8007C234(self, path, fileEntry->dataOffset);
                }
                if (path == 0) {
                    return fileEntry;
                }
                return 0;
            }
        }
    }
    return 0;
}
#pragma cplusplus reset

#pragma cplusplus reset
SDIFileEntry* fn_8007C574(JKRArchive* self, u32 index) {
    if (index < self->mArcInfoBlock->numFileEntries) {
        return &self->mFiles[index];
    }
    return NULL;
}

#pragma cplusplus on
extern "C" SDIFileEntry* fn_8007C59C(JKRArchive* const self, const char* name) {
    SDIFileEntry* fileEntry = self->mFiles;
    JKRArcName arcName;

    fn_8007C6F4(&arcName, name);
    for (u32 i = 0; i < self->mArcInfoBlock->numFileEntries; fileEntry++, i++) {
        if (fn_8007BD84(self, &arcName, fileEntry->typeFlagsAndNameOffset & 0xFFFFFF, fileEntry->hash)) {
            return fileEntry;
        }
    }
    return 0;
}
#pragma cplusplus reset

/* JKRArchive::findPtrResource */
/* Its callers are in other files in the original, so it isn't inlined: drop dont_inline once this file is split. */
#pragma dont_inline on
SDIFileEntry* fn_8007C640(JKRArchive* self, void* resource) {
    SDIFileEntry* fileEntry = self->mFiles;
    u32 i;

    for (i = 0; i < self->mArcInfoBlock->numFileEntries; fileEntry++, i++) {
        if (fileEntry->data == resource) {
            return fileEntry;
        }
    }
    return NULL;
}
#pragma dont_inline reset

/* JKRArchive::findIdResource */
SDIFileEntry* fn_8007C674(JKRArchive* self, u16 id) {
    SDIFileEntry* fileEntry;
    u32 i;

    if (id != 0xFFFF) {
        fileEntry = &self->mFiles[id];
        if (fileEntry->fileID == id && ((fileEntry->typeFlagsAndNameOffset >> 24) & 1)) {
            return fileEntry;
        }
        fileEntry = self->mFiles;
        for (i = 0; i < self->mArcInfoBlock->numFileEntries; fileEntry++, i++) {
            if (fileEntry->fileID == id && ((fileEntry->typeFlagsAndNameOffset >> 24) & 1)) {
                return fileEntry;
            }
        }
    }
    return NULL;
}

void fn_8007C6F4(JKRArcName* self, const char* name) {
    s32 length = 0;

    self->mHash = 0;
    while (*name != '\0') {
        s32 c = fn_8006A36C(*name);

        self->mHash = c + self->mHash * 3;
        if (length < 0x100) {
            self->mString[length++] = c;
        }
        name++;
    }
    self->mLength = length;
    self->mString[length] = '\0';
}

#pragma cplusplus on
extern "C" const char* fn_8007C78C(JKRArcName* self, const char* name, char endChar) {
    s32 length = 0;
    char last;

    self->mHash = 0;
    while (*name != '\0' && *name != endChar) {
        s32 c = fn_8006A36C(*name);

        self->mHash = c + self->mHash * 3;
        if (length < 0x100) {
            self->mString[length++] = c;
        }
        name++;
    }
    last = *name;
    self->mLength = length;
    self->mString[length] = '\0';
    if (last == '\0') {
        return 0;
    }
    return name + 1;
}
#pragma cplusplus reset
void fn_8007C854(JKRArchive* self, SDIFileEntry* fileEntry, u32 expandSize) {
    int index = fileEntry - self->mFiles;

    if (self->mExpandedSize == NULL || index >= self->mArcInfoBlock->numFileEntries) {
        return;
    }
    self->mExpandedSize[index] = expandSize;
}

s32 fn_8007C8A0(JKRArchive* self, SDIFileEntry* fileEntry) {
    u32 index = fileEntry - self->mFiles;

    if (self->mExpandedSize == NULL || index >= self->mArcInfoBlock->numFileEntries) {
        return 0;
    }
    return self->mExpandedSize[index];
}

/* JKRArchive::check_mount_already */
#pragma cplusplus on
extern "C" JKRArchive* fn_8007C8F0(s32 entryNum, JKRHeap* heap) {
    JSUPtrLink* link;
    JKRHeap* mountHeap = heap;

    if (mountHeap == 0) {
        mountHeap = lbl_8053A8AC;
    }
    for (link = lbl_8052E844.mHead; link != 0; link = link->mNext) {
        JKRArchive* archive = (JKRArchive*)link->mObject;

        if (archive->mVolumeType == 'RARC' && archive->mEntryNum == entryNum && archive->mHeap == mountHeap) {
            archive->mMountCount++;
            return archive;
        }
    }
    return 0;
}
#pragma cplusplus reset

JKRArchive* fn_8007C95C(const char* path, s32 mountMode, JKRHeap* heap, s32 mountDirection) {
    s32 entryNum = fn_8004810C(path);

    if (entryNum < 0) {
        return NULL;
    }
    return fn_8007C9C0(entryNum, mountMode, heap, mountDirection);
}

#pragma cplusplus on
extern "C" JKRArchive* fn_8007C9C0(s32 entryNum, s32 mountMode, JKRHeap* heap, s32 mountDirection) {
    JKRArchive* archive;
    s32 alignment;
    JKRArchive* mounted = fn_8007C8F0(entryNum, heap);

    if (mounted != 0) {
        return mounted;
    }

    if (mountDirection == 1) {
        alignment = 4;
    } else {
        alignment = -4;
    }

    switch (mountMode) {
    case 1: {
        JKRArchive* memArchive = (JKRArchive*)fn_8008440C(0x70, heap, alignment);
        if (memArchive != 0) {
            memArchive = fn_800845F0(memArchive, entryNum, mountDirection);
        }
        archive = memArchive;
        break;
    }
    case 2: {
        JKRArchive* aramArchive = (JKRArchive*)fn_8008440C(0x6C, heap, alignment);
        if (aramArchive != 0) {
            aramArchive = fn_80079F38(aramArchive, entryNum, mountDirection);
        }
        archive = aramArchive;
        break;
    }
    case 3: {
        JKRArchive* dvdArchive = (JKRArchive*)fn_8008440C(0x6C, heap, alignment);
        if (dvdArchive != 0) {
            dvdArchive = fn_8007FB68(dvdArchive, entryNum, mountDirection);
        }
        archive = dvdArchive;
        break;
    }
    case 4: {
        JKRArchive* compArchive = (JKRArchive*)fn_8008440C(0x80, heap, alignment);
        if (compArchive != 0) {
            compArchive = fn_8007D2B8(compArchive, entryNum, mountDirection);
        }
        archive = compArchive;
        break;
    }
    }

    if (archive != 0 && archive->mMountMode == 0) {
        delete (JKRFileLoader*)archive;
        archive = 0;
    }
    return archive;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_8007CB98(JKRArchive* self, const char* path) {
    SDIDirEntry* dirEntry;

    if (*path == '/') {
        path++;
        if (*path == '\0') {
            path = 0;
        }
        dirEntry = fn_8007BDD0(self, path, 0);
    } else {
        dirEntry = fn_8007BDD0(self, path, lbl_8053A7F0);
    }

    bool found = dirEntry != 0;
    if (found) {
        lbl_8053A8A0 = self;
        lbl_8053A7F0 = dirEntry - self->mNodes;
    }
    return found;
}

/* JKRArchive::getDirEntry. The original has the find*Resource functions in another file (JKRArchivePri):
 * drop the dont_inline pragmas from here on once this file is split at fn_8007C8F0. */
#pragma dont_inline on
extern "C" BOOL fn_8007CC20(JKRArchive* self, SDirEntry* dirEntry, u32 index) {
    SDIFileEntry* fileEntry = fn_8007C574(self, index);
    const char* stringTable;

    if (fileEntry == 0) {
        return FALSE;
    }
    stringTable = self->mStringTable;
    dirEntry->mFlags = fileEntry->typeFlagsAndNameOffset >> 24;
    dirEntry->mId = fileEntry->fileID;
    dirEntry->mName = stringTable + (fileEntry->typeFlagsAndNameOffset & 0xFFFFFF);
    return TRUE;
}
#pragma dont_inline reset
extern "C" void* fn_8007CC98(u32 type, const char* name, JKRFileLoader* archive) {
    void* resource = 0;
    JSUPtrLink* link;

    if (archive != 0) {
        return archive->getResource(type, name);
    }
    for (link = lbl_8052E844.mHead; link != 0; link = link->mNext) {
        if (((JKRArchive*)link->mObject)->mVolumeType == 'RARC') {
            resource = ((JKRFileLoader*)link->mObject)->getResource(type, name);
            if (resource != 0) {
                break;
            }
        }
    }
    return resource;
}

#pragma cplusplus on
extern "C" void* fn_8007CD50(JKRArchive* self, const char* path) {
    SDIFileEntry* fileEntry;

    if (*path == '/') {
        path++;
        fileEntry = fn_8007C234(self, path, 0);
    } else {
        fileEntry = fn_8007C234(self, path, lbl_8053A7F0);
    }
    if (fileEntry != 0) {
        return ((JKRArchiveBase*)self)->fetchResource(fileEntry, 0);
    }
    return 0;
}
#pragma cplusplus reset

/* JKRArchive::getResource(type, name) */
#pragma dont_inline on
extern "C" void* fn_8007CDCC(JKRArchive* self, u32 type, const char* name) {
    SDIFileEntry* fileEntry;

    if (type == 0 || type == '????') {
        fileEntry = fn_8007C59C(self, name);
    } else {
        fileEntry = fn_8007C140(self, type, name);
    }
    if (fileEntry != 0) {
        return ((JKRArchiveBase*)self)->fetchResource(fileEntry, 0);
    }
    return 0;
}
#pragma dont_inline reset

/* The original has the find functions in their own file, so they aren't inlined here:
 * drop dont_inline once this file is split. */
#pragma dont_inline on
#pragma cplusplus on
extern "C" u32 fn_8007CE4C(JKRArchive* self, void* buffer, u32 bufferSize, u32 type, const char* name) {
    SDIFileEntry* fileEntry;

    if (type == 0 || type == '????') {
        fileEntry = fn_8007C59C(self, name);
    } else {
        fileEntry = fn_8007C140(self, type, name);
    }
    if (fileEntry != 0) {
        u32 size;

        ((JKRArchiveBase*)self)->fetchResource(buffer, bufferSize, fileEntry, &size);
        return size;
    }
    return 0;
}
#pragma cplusplus on
extern "C" u32 fn_8007CEF8(JKRArchive* self, void* buffer, u32 bufferSize, const char* path) {
    SDIFileEntry* fileEntry;

    if (*path == '/') {
        path++;
        fileEntry = fn_8007C234(self, path, 0);
    } else {
        fileEntry = fn_8007C234(self, path, lbl_8053A7F0);
    }
    if (fileEntry != 0) {
        u32 size;

        ((JKRArchiveBase*)self)->fetchResource(buffer, bufferSize, fileEntry, &size);
        return size;
    }
    return 0;
}
#pragma cplusplus reset
extern "C" u32 fn_8007CF9C(JKRArchive* self, void* buffer, u32 bufferSize, u16 id) {
    SDIFileEntry* fileEntry = fn_8007C674(self, id);

    if (fileEntry != 0) {
        u32 size;

        ((JKRArchiveBase*)self)->fetchResource(buffer, bufferSize, fileEntry, &size);
        return size;
    }
    return 0;
}
#pragma cplusplus reset
#pragma dont_inline reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

void fn_8007D018(JKRArchive* self) {
    if (self->mArcInfoBlock != NULL && self->mMountMode != 1) {
        SDIFileEntry* fileEntry = self->mFiles;
        u32 i;

        for (i = 0; i < self->mArcInfoBlock->numFileEntries; fileEntry++, i++) {
            if (fileEntry->data != NULL) {
                fn_800838F4(fileEntry->data, self->mHeap);
                fileEntry->data = NULL;
            }
        }
    }
}

/* The original has fn_8007C640 in another file (JKRArchivePri), so it isn't inlined here:
 * drop dont_inline once this file is split at fn_8007C8F0. */
#pragma dont_inline on
BOOL fn_8007D0B0(JKRArchive* self, void* resource) {
    SDIFileEntry* fileEntry = fn_8007C640(self, resource);

    if (fileEntry == NULL) {
        return FALSE;
    }
    fileEntry->data = NULL;
    fn_800838F4(resource, self->mHeap);
    return TRUE;
}

BOOL fn_8007D110(JKRArchive* self, void* resource) {
    SDIFileEntry* fileEntry = fn_8007C640(self, resource);

    if (fileEntry == NULL) {
        return FALSE;
    }
    fileEntry->data = NULL;
    return TRUE;
}

u32 fn_8007D14C(JKRArchive* self, void* resource) {
    SDIFileEntry* fileEntry = fn_8007C640(self, resource);

    if (fileEntry == NULL) {
        return -1;
    }
    return fileEntry->dataSize;
}
#pragma dont_inline reset

u32 fn_8007D180(JKRArchive* self, const char* path) {
    SDIDirEntry* dirEntry;

    if (*path == '/') {
        path++;
        if (*path == '\0') {
            path = NULL;
        }
        dirEntry = fn_8007BDD0(self, path, 0);
    } else {
        dirEntry = fn_8007BDD0(self, path, lbl_8053A7F0);
    }
    if (dirEntry != NULL) {
        return dirEntry->numEntries;
    }
    return 0;
}

/* JKRArchive::getFirstFile */
#pragma cplusplus on
extern "C" JKRArcFinder* fn_8007D1E0(JKRArchive* self, const char* path) {
    SDIDirEntry* dirEntry;

    if (*path == '/') {
        path++;
        if (*path == '\0') {
            path = 0;
        }
        dirEntry = fn_8007BDD0(self, path, 0);
    } else {
        dirEntry = fn_8007BDD0(self, path, lbl_8053A7F0);
    }
    if (dirEntry != 0) {
        JKRArcFinder* finder = (JKRArcFinder*)fn_8008440C(sizeof(JKRArcFinder), lbl_8053A8A8, 0);

        if (finder != 0) {
            finder = fn_80082F8C(finder, self, dirEntry->firstFileIndex, dirEntry->numEntries);
        }
        return finder;
    }
    return 0;
}
#pragma cplusplus reset

/* JKRArchive::getExpandedResSize */
#pragma cplusplus on
extern "C" u32 fn_8007D28C(const JKRFileLoader* self, const void* resource) {
    return self->getResSize(resource);
}
#pragma cplusplus reset

/* The original has JKRMemArchive in its own file, so JKRArchive's constructor isn't inlined here. */
#pragma dont_inline on
JKRArchive* fn_8007D2B8(JKRArchive* self, s32 entryNum, s32 mountDirection) {
    fn_8007BC7C(self, entryNum, 4);
    self->mDisposer.vtbl = lbl_80498CB0;
    self->mMountDirection = mountDirection;
    if (!fn_8007D4B8(self, entryNum)) {
        return self;
    }
    self->mVolumeType = 'RARC';
    self->mVolumeName = self->mStringTable + self->mNodes->nameOffset;
    fn_80087010(&lbl_8052E844, &self->mFileLoaderLink);
    self->mIsMounted = TRUE;
    return self;
}

#pragma cplusplus on
extern "C" JKRCompArchive* fn_8007D368(JKRCompArchive* self, s16 shouldDelete) {
    if (self != NULL) {
        self->mArchive.mDisposer.vtbl = lbl_80498CB0;
        if (self->mArchive.mArcInfoBlock != NULL) {
            SDIFileEntry* fileEntry = self->mArchive.mFiles;

            for (u32 i = 0; i < self->mArchive.mArcInfoBlock->numFileEntries; i++) {
                u32 flags = fileEntry->typeFlagsAndNameOffset >> 24;

                if (!(flags & 0x10) && fileEntry->data != NULL) {
                    fn_800838F4(fileEntry->data, self->mArchive.mHeap);
                }
                fileEntry++;
            }
            fn_800838F4(self->mArchive.mArcInfoBlock, self->mArchive.mHeap);
            self->mArchive.mArcInfoBlock = 0;
        }
        if (self->mAramPart != NULL) {
            delete self->mAramPart;
        }
        if (self->mArchive.mExpandedSize != NULL) {
            fn_800838F4(self->mArchive.mExpandedSize, 0);
            self->mArchive.mExpandedSize = 0;
        }
        if (self->mDvdFile != NULL) {
            delete self->mDvdFile;
        }
        fn_80087298(&lbl_8052E844, &self->mArchive.mFileLoaderLink);
        self->mArchive.mIsMounted = FALSE;
        fn_8007BD24(&self->mArchive, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma dont_inline reset

/* JKRCompArchive::fetchResource */
extern "C" void* fn_8007DA34(JKRCompArchive* self, SDIFileEntry* fileEntry, u32* resourceSize) {
    u32 localSize;
    u32 fileSize;
    s32 compression;

    fileSize = fileEntry->dataSize;
    compression = JKRConvertAttrToCompressionType(fileEntry->typeFlagsAndNameOffset >> 24);
    if (resourceSize == 0) {
        resourceSize = &localSize;
    }

    if (fileEntry->data == 0) {
        u32 flags = fileEntry->typeFlagsAndNameOffset >> 24;

        if (flags & 0x10) {
            fileEntry->data = (void*)(self->mMemPart + fileEntry->dataOffset);
            *resourceSize = fileSize;
        } else if (flags & 0x20) {
            void* buffer;
            u32 size = fn_8007A9A8(fileEntry->dataOffset + self->mAramPart->getAddress() - self->mSizeOfMemPart,
                                   fileSize, self->mArchive.mHeap, compression, &buffer);

            *resourceSize = size;
            fileEntry->data = buffer;
            if (compression == 2) {
                ((JKRArchiveBase*)self)->setExpandSize(fileEntry, *resourceSize);
            }
        } else if (flags & 0x40) {
            void* buffer;
            u32 size = fn_80080414(self->mArchive.mEntryNum, self->mDvdOffset + fileEntry->dataOffset,
                                   fileEntry->dataSize, self->mArchive.mHeap, compression,
                                   self->mArchive.mCompression, &buffer);

            if (resourceSize != 0) {
                *resourceSize = size;
            }
            fileEntry->data = buffer;
            if (compression == 2) {
                ((JKRArchiveBase*)self)->setExpandSize(fileEntry, *resourceSize);
            }
        }
    } else if (resourceSize != 0) {
        *resourceSize = fileEntry->dataSize;
    }
    return fileEntry->data;
}

extern "C" void* fn_8007DBC4(JKRCompArchive* self, void* buffer, u32 bufferSize, SDIFileEntry* fileEntry, u32* resourceSize) {
    u32 size = 0;
    u32 fileSize = fileEntry->dataSize;
    u32 alignedSize = (fileSize + 0x1F) & ~0x1F;
    u32 flags = fileEntry->typeFlagsAndNameOffset >> 24;
    s32 compression = JKRConvertAttrToCompressionType(flags);

    if (fileEntry->data != 0) {
        if (compression == 2) {
            u32 expandSize = ((JKRArchiveBase*)self)->getExpandSize(fileEntry);
            if (expandSize != 0) {
                fileSize = expandSize;
            }
        }
        if (fileSize > bufferSize) {
            fileSize = bufferSize;
        }
        fn_800842AC(buffer, fileEntry->data, fileSize);
        size = fileSize;
    } else if (flags & 0x10) {
        size = fn_80084A44((u8*)(self->mMemPart + fileEntry->dataOffset), alignedSize, (u8*)buffer,
                           bufferSize & ~0x1F, compression);
    } else if (flags & 0x20) {
        size = fn_8007A8E8(fileEntry->dataOffset + self->mAramPart->getAddress() - self->mSizeOfMemPart, alignedSize,
                           buffer, bufferSize & ~0x1F, compression);
    } else if (flags & 0x40) {
        size = fn_80080214(self->mArchive.mEntryNum, self->mDvdOffset + fileEntry->dataOffset, alignedSize, buffer,
                           bufferSize & ~0x1F, compression, self->mArchive.mCompression);
    } else {
        fn_8008A324(lbl_8045E1C0, 776, lbl_8053B6E8, lbl_8045E1D4);
    }
    if (resourceSize != 0) {
        *resourceSize = size;
    }
    return buffer;
}

#pragma cplusplus reset
#pragma dont_inline on

void fn_8007DD58(JKRArchive* self) {
    if (self->mArcInfoBlock != NULL && self->mMountMode != 1) {
        SDIFileEntry* fileEntry = self->mFiles;
        u32 i;

        /* fileEntry never advances in the original: only the first entry is freed. */
        for (i = 0; i < self->mArcInfoBlock->numFileEntries; i++) {
            u32 flags = fileEntry->typeFlagsAndNameOffset >> 24;

            if (fileEntry->data != NULL) {
                if (!(flags & 0x10)) {
                    fn_800838F4(fileEntry->data, self->mHeap);
                }
                fileEntry->data = NULL;
            }
        }
    }
}

BOOL fn_8007DDFC(JKRArchive* self, void* resource) {
    SDIFileEntry* fileEntry = fn_8007C640(self, resource);

    if (fileEntry == NULL) {
        return FALSE;
    }
    if (!((fileEntry->typeFlagsAndNameOffset >> 24) & 0x10)) {
        fn_800838F4(resource, self->mHeap);
    }
    fileEntry->data = NULL;
    return TRUE;
}

#pragma dont_inline off
#pragma cplusplus on
/* JKRCompArchive::getExpandedResSize */
extern "C" u32 fn_8007DE70(const JKRCompArchive* self, const void* resource) {
    if (self->mArchive.mExpandedSize == 0) {
        return ((const JKRArchiveBase*)self)->getResSize(resource);
    }
    SDIFileEntry* fileEntry = fn_8007C640((JKRArchive*)&self->mArchive, (void*)resource);
    if (fileEntry == 0) {
        return -1;
    }
    u32 flags = fileEntry->typeFlagsAndNameOffset >> 24;
    if (!(flags & 0x04)) {
        return ((const JKRArchiveBase*)self)->getResSize(resource);
    }
    if (flags & 0x10) {
        return JKRDecompExpandSize((const u8*)resource);
    }
    u8 headerBuffer[0x40];
    u8* header = (u8*)(((u32)headerBuffer + 0x1F) & ~0x1F);
    if (flags & 0x20) {
        fn_800795F0(fileEntry->dataOffset + self->mAramPart->getAddress(), header, 0x20, 0, 0, 0, -1, 0);
        DCInvalidateRange(header, 0x20);
    } else if (flags & 0x40) {
        fn_80080828(self->mArchive.mEntryNum, header, 2, 0x20, 0, 1, self->mDvdOffset + fileEntry->dataOffset, 0, 0);
        DCInvalidateRange(header, 0x20);
    } else {
        fn_8008A324(lbl_8045E1C0, 943, lbl_8053B6E8, lbl_8045E1E8);
    }
    u32 expandSize = JKRDecompExpandSize(header);
    ((JKRArchiveBase*)self)->setExpandSize(fileEntry, expandSize);
    return expandSize;
}
#pragma cplusplus reset
#pragma dont_inline reset

#pragma dont_inline reset

typedef struct JKRDecomp {
    /* 0x00 */ JKRThread mThread;
} JKRDecomp; // size 0x7C

extern JKRDecomp* lbl_8053A7F8; // JKRDecomp::sDecompObject

JKRDecomp* fn_8007E094(JKRDecomp* self, s32 priority); // JKRDecomp's constructor

JKRDecomp* fn_8007E034(s32 priority) {
    if (lbl_8053A7F8 == NULL) {
        JKRDecomp* decomp = (JKRDecomp*)fn_8008440C(sizeof(JKRDecomp), lbl_8053A8A8, 0);

        if (decomp != NULL) {
            decomp = fn_8007E094(decomp, priority);
        }
        lbl_8053A7F8 = decomp;
    }
    return lbl_8053A7F8;
}

JKRDecomp* fn_8007E094(JKRDecomp* self, s32 priority) {
    fn_80085474(&self->mThread, 0x4000, 0x10, priority);
    self->mThread.mDisposer.vtbl = lbl_80498D40;
    fn_80045D44(self->mThread.mThreadRecord);
    return self;
}

extern void* lbl_80498D40[];
void* fn_8007E0E4(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_80498D40;
        fn_80085674(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void* fn_8007E144(void* self) {
    OSMessage message;
    JKRDecompCommand* command;

    fn_80042EBC(&lbl_80498D20, lbl_80498D00, 8);
    for (;;) {
        fn_80042FE4(&lbl_80498D20, &message, 1);
        command = (JKRDecompCommand*)message;
        fn_8007E2DC(command->mSrcBuffer, command->mDstBuffer, command->mSrcLength, command->mDstLength);

        if (command->unk_0x20 != 0) {
            if (command->unk_0x20 == 1) {
                fn_8007B248(command->mAMCommand);
            }
            continue;
        }

        if (command->mCallback != NULL) {
            command->mCallback((u32)command);
            continue;
        }

        if (command->unk_0x1C != NULL) {
            fn_80042F1C(command->unk_0x1C, (OSMessage)1, 0);
        } else {
            fn_80042F1C(&command->mMessageQueue, (OSMessage)1, 0);
        }
    }
}

void fn_8007E20C(JKRDecompCommand* command) {
    fn_80042F1C(&lbl_80498D20, command, 0);
}

s32 fn_8007E23C(u8* src, u8* dst, u32 srcLength, u32 dstLength) {
    OSMessage message;
    JKRDecompCommand* command;

    command = (JKRDecompCommand*)fn_8008440C(sizeof(JKRDecompCommand), lbl_8053A8A8, -4);
    if (command != NULL) {
        command = fn_8007E668(command);
    }
    command->mSrcBuffer = src;
    command->mDstBuffer = dst;
    command->mSrcLength = srcLength;
    command->mDstLength = dstLength;
    command->mCallback = NULL;
    fn_8007E20C(command);
    fn_80042FE4(&command->mMessageQueue, &message, 1);
    fn_8007E6B8(command, 1);
    return 1;
}

void fn_8007E2DC(u8* src, u8* dst, u32 srcLength, u32 dstLength) {
    s32 compression = fn_8007E5F0(src);

    if (compression == 1) {
        fn_8007E368(src, dst, srcLength, dstLength);
    } else if (compression == 2) {
        fn_8007E50C(src, dst, srcLength, dstLength);
    }
}

void fn_8007E368(u8* src, u8* dst, u32 srcLength, u32 skipCount) {
    s32 srcChunkOffset;
    s32 count;
    s32 dstOffset;
    s32 linkLength;
    s32 linkInfo;
    s32 offset;
    s32 i;
    s32 decodedSize;
    s32 linkTableOffset;
    s32 srcDataOffset;
    u32 bitsLeft;
    u32 chunkBits;

    decodedSize = READ_U32_BE(src, 4);
    linkTableOffset = READ_U32_BE(src, 8);
    srcDataOffset = READ_U32_BE(src, 12);
    dstOffset = 0;
    bitsLeft = 0;
    srcChunkOffset = 16;

    if (srcLength == 0) {
        return;
    }
    if (skipCount > decodedSize) {
        return;
    }

    do {
        if (bitsLeft == 0) {
            chunkBits = READ_U32_BE(src, srcChunkOffset);
            srcChunkOffset += 4;
            bitsLeft = 32;
        }
        if (chunkBits & 0x80000000) {
            if (skipCount == 0) {
                dst[dstOffset] = src[srcDataOffset];
                srcLength--;
                if (srcLength == 0) {
                    return;
                }
            } else {
                skipCount--;
            }
            dstOffset++;
            srcDataOffset++;
        } else {
            linkInfo = (src[linkTableOffset] << 8) | src[linkTableOffset + 1];
            linkTableOffset += 2;
            linkLength = linkInfo >> 12;
            offset = dstOffset - (linkInfo & 0xFFF);
            if (linkLength == 0) {
                count = src[srcDataOffset++] + 0x12;
            } else {
                count = linkLength + 2;
            }
            if (count > decodedSize - dstOffset) {
                count = decodedSize - dstOffset;
            }
            for (i = 0; i < count; i++, dstOffset++, offset++) {
                if (skipCount == 0) {
                    dst[dstOffset] = dst[offset - 1];
                    srcLength--;
                    if (srcLength == 0) {
                        return;
                    }
                } else {
                    skipCount--;
                }
            }
        }
        chunkBits <<= 1;
        bitsLeft--;
    } while (dstOffset < decodedSize);
}

void fn_8007E50C(u8* src, u8* dst, u32 srcLength, u32 skipCount) {
    s32 copyCount;
    s32 numBytes;
    u8* decompEnd;
    u8* copySource;
    s32 validBitCount = 0;
    u32 currCodeByte;
    u8* curSrc;

    decompEnd = dst + *(u32*)(src + 4) - skipCount;
    if (srcLength == 0) {
        return;
    }
    if (skipCount > *(u32*)src) {
        return;
    }
    curSrc = src + 0x10;
    do {
        if (validBitCount == 0) {
            currCodeByte = *curSrc;
            validBitCount = 8;
            curSrc++;
        }
        if (currCodeByte & 0x80) {
            if (skipCount == 0) {
                *dst = *curSrc;
                srcLength--;
                dst++;
                if (srcLength == 0) {
                    return;
                }
            } else {
                skipCount--;
            }
            curSrc++;
        } else {
            copySource = dst - (curSrc[1] | (curSrc[0] & 0xF) << 8);
            numBytes = curSrc[0] >> 4;
            curSrc += 2;
            if (numBytes == 0) {
                copyCount = *curSrc + 0x12;
                curSrc++;
            } else {
                copyCount = numBytes + 2;
            }
            do {
                if (skipCount == 0) {
                    *dst = copySource[-1];
                    srcLength--;
                    dst++;
                    if (srcLength == 0) {
                        return;
                    }
                } else {
                    skipCount--;
                }
                copyCount--;
                copySource++;
            } while (copyCount != 0);
        }
        currCodeByte <<= 1;
        validBitCount--;
    } while (dst != decompEnd);
}

#pragma cplusplus on
extern "C" s32 fn_8007E5F0(u8* src) {
    if (src[0] == 'Y' && src[1] == 'a' && src[3] == '0') {
        if (src[2] == 'y') {
            return 1; /* SZP */
        }
        if (src[2] == 'z') {
            return 2; /* SZS */
        }
    }
    if (src[0] == 'A' && src[1] == 'S' && src[2] == 'R') {
        return 3; /* ASR */
    }
    return 0;
}
#pragma cplusplus reset
JKRDecompCommand* fn_8007E668(JKRDecompCommand* self) {
    fn_80042EBC(&self->mMessageQueue, &self->mMessage, 1);
    self->mCallback = NULL;
    self->unk_0x1C = NULL;
    self->mThis = self;
    self->unk_0x20 = 0;
    return self;
}

JKRDecompCommand* fn_8007E6B8(JKRDecompCommand* self, s16 shouldDelete) {
    if (self != NULL) {
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JKRDisposer* fn_8007E6F4(JKRDisposer* self) {
    self->vtbl = lbl_80498D50;
    fn_80086E2C(&self->mLink, self);
    self->mHeap = fn_80083B50(self);
    if (self->mHeap != NULL) {
        fn_80086F58(&self->mHeap->mDisposerList, &self->mLink);
    }
    return self;
}

JKRDisposer* fn_8007E75C(JKRDisposer* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_80498D50;
        if (self->mHeap != NULL) {
            fn_80087298(&self->mHeap->mDisposerList, &self->mLink);
        }
        if (&self->mLink != NULL) {
            fn_80086E44(&self->mLink, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

