/* Functions from 0x8007B694 to 0x8007ECD4, found by decomp-toolkit. */
#include "common.h"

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
} JKRArchive;

extern u32 lbl_8053A7F0; // JKRArchive::sCurrentDirID

void fn_800838F4(void* ptr, JKRHeap* heap);                                   // JKRHeap::free
SDIDirEntry* fn_8007BDD0(JKRArchive* self, const char* path, u32 directoryId); // JKRArchive::findDirectory
SDIFileEntry* fn_8007C640(JKRArchive* self, void* resource);                  // JKRArchive::findPtrResource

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
} JKRAramStreamCommand;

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

/* What JKRDvdFile adds to them. */
class JKRDvdFileVirtual : public JKRFile {
public:
    /* 0x20 */ virtual u8 openEntry(s32 entryNum);
};
#pragma cplusplus reset

extern u8 lbl_80498B90[];             // JKRFile's vtable
extern u8 lbl_80498D60[];             // JKRDvdFile's vtable

JKRDisposer* fn_8007E6F4(JKRDisposer* self); // JKRDisposer's constructor
void fn_8007E9A0(JKRDvdFile* self);          // JKRDvdFile::initiate

#pragma cplusplus on
/* JKRFile's data and its inline constructor. */
class JKRFileData {
public:
    JKRFileData() {
        fn_8007E6F4(&mDisposer);
        mDisposer.vtbl = lbl_80498B90;
        mIsAvailable = FALSE;
    }

    /* 0x00 */ JKRDisposer mDisposer;
    /* 0x18 */ u8 mIsAvailable;
}; // size 0x1C

/* What JKRDvdFile's constructors share. */
class JKRDvdFileData : public JKRFileData {
public:
    JKRDvdFileData() {
        mDisposer.vtbl = lbl_80498D60;
        fn_80086E2C(&((JKRDvdFile*)this)->mDvdLink, this);
        fn_8007E9A0((JKRDvdFile*)this);
    }
};

inline void* operator new(u32 size, void* ptr) { return ptr; }
#pragma cplusplus reset

/* JKRFile's data, the start of a JKRDvdFile. */
typedef struct JKRFileBase {
    /* 0x00 */ JKRDisposer mDisposer;
    /* 0x18 */ u8 mIsAvailable;
} JKRFileBase; // size 0x1C

/* JKRFile's constructor. */
static inline JKRFileBase* JKRFileBase_ct(JKRFileBase* self) {
    fn_8007E6F4(&self->mDisposer);
    self->mDisposer.vtbl = lbl_80498B90;
    self->mIsAvailable = FALSE;
    return self;
}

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
s32 fn_8007B824(JKRAramStreamCommand* command);                                    // JKRAramStream::readFromAram
s32 fn_8007B82C(JKRAramStreamCommand* command);                                    // JKRAramStream::writeToAram
void fn_8007BBD0(u8* buffer, u32 size, JKRHeap* heap);                             // JKRAramStream::setTransBuffer

#pragma cplusplus on
extern "C" JKRDvdFile* fn_8007E7E0(JKRDvdFile* self) {
    ((JKRFileData*)self)->JKRFileData::JKRFileData();
    self->mDisposer.vtbl = lbl_80498D60;
    fn_80086E2C(&self->mDvdLink, self);
    fn_8007E9A0(self);
    return self;
}

extern "C" JKRDvdFile* fn_8007E854(JKRDvdFile* self, s32 entryNum) {
    JKRFileBase_ct((JKRFileBase*)self);
    self->mDisposer.vtbl = lbl_80498D60;
    fn_80086E2C(&self->mDvdLink, self);
    fn_8007E9A0(self);
    self->mIsAvailable = ((JKRDvdFileVirtual*)self)->openEntry(entryNum);
    if (self->mIsAvailable) {
        return self;
    }
    return self;
}

extern "C" JKRDvdFile* fn_8007E904(JKRDvdFile* self, s16 shouldDelete) {
    if (self != NULL) {
        self->mDisposer.vtbl = lbl_80498D60;
        ((JKRFile*)self)->close();
        if (&self->mDvdLink != NULL) {
            fn_80086E44(&self->mDvdLink, 0);
        }
        if (self != NULL) {
            self->mDisposer.vtbl = lbl_80498B90;
            fn_8007E75C(&self->mDisposer, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

void fn_8007E9A0(JKRDvdFile* self) {
    self->mThis = self;
    fn_80043530(&self->mMutex);
    fn_80043530(&self->unk_0x34);
    fn_80042EBC(&self->mMessageQueue, &self->mMessage, 1);
    fn_80042EBC(&self->unk_0x9C, &self->unk_0xBC, 1);
    self->mThread = NULL;
    self->unk_0x50 = 0;
    self->unk_0x58 = 0;
}

u8 fn_8007EA0C(JKRDvdFile* self, const char* path) {
    if (!self->mIsAvailable) {
        self->mIsAvailable = fn_80048474(path, &self->mFileInfo) != FALSE;
        if (self->mIsAvailable) {
            fn_80086F58(&lbl_8052E820, &self->mDvdLink);
            fn_8004A9EC(&self->mFileInfo);
        }
    }
    return self->mIsAvailable;
}

u8 fn_8007EA84(JKRDvdFile* self, const char* path) {
    if (!self->mIsAvailable) {
        self->mIsAvailable = fn_80048400(path, &self->mFileInfo) != FALSE;
        if (self->mIsAvailable) {
            fn_80086F58(&lbl_8052E820, &self->mDvdLink);
            fn_8004A9EC(&self->mFileInfo);
        }
    }
    return self->mIsAvailable;
}

void fn_8007EAFC(JKRDvdFile* self) {
    if (self->mIsAvailable) {
        if (fn_8004853C(&self->mFileInfo)) {
            self->mIsAvailable = FALSE;
            fn_80087298(&lbl_8052E820, &self->mDvdLink);
        } else {
            fn_8008A324(lbl_8045E200, 213, lbl_8053B6F0, lbl_8045E210);
        }
    }
}

s32 fn_8007EB7C(JKRDvdFile* self, void* addr, s32 length, s32 offset) {
    s32 result;

    fn_80043568(&self->mMutex);
    if (self->mThread != NULL) {
        fn_80043644(&self->mMutex);
        return -1;
    }
    self->mThread = fn_80045214();
    result = -1;
    if (fn_80048784(&self->mFileInfo, addr, length, offset, fn_8007EC9C, 2)) {
        result = fn_8007EC48(self);
    }
    self->mThread = NULL;
    fn_80043644(&self->mMutex);
    return result;
}

s32 fn_8007EC40(void) {
    return -1;
}

s32 fn_8007EC48(JKRDvdFile* self) {
    OSMessage message;

    fn_80043568(&self->mMutex);
    fn_80042FE4(&self->mMessageQueue, &message, 1);
    self->mThread = NULL;
    fn_80043644(&self->mMutex);
    return (s32)message;
}

void fn_8007EC9C(s32 result, DVDFileInfo* fileInfo) {
    fn_80042F1C(&((JKRDvdFileInfo*)fileInfo)->mFile->mMessageQueue, (OSMessage)result, 0);
}

u32 fn_8007ECCC(JKRDvdFile* self) {
    return self->mFileInfo.length;
}
