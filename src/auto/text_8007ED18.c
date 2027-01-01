/* Functions from 0x8007ED18 to 0x8007FAD0, found by decomp-toolkit. */
#include "common.h"

#pragma use_lmw_stmw on

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;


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

typedef struct OSMutex {
    /* 0x00 */ u8 unk_0x0[0x18];
} OSMutex; // size 0x18

typedef struct DVDFileInfo {
    /* 0x00 */ u8 unk_0x0[0x34];
    /* 0x34 */ u32 length;
    /* 0x38 */ void* callback;
} DVDFileInfo; // size 0x3C

typedef struct JKRAramStreamCommand JKRAramStreamCommand;

#pragma cplusplus on
/* For deleting an object through its vtable. */
class JKRVirtualObject {
public:
    /* 0x08 */ virtual ~JKRVirtualObject();
};
#pragma cplusplus reset

typedef struct OSThread OSThread;
typedef struct JKRAramHeap JKRAramHeap;

typedef struct JKRAramBlock {
    /* 0x00 */ u8 unk_0x0[0x14];
    /* 0x14 */ u32 mAddress;
} JKRAramBlock;

typedef struct JKRAram {
    /* 0x00 */ u8 unk_0x0[0x94];
    /* 0x94 */ JKRAramHeap* mAramHeap;
    /* 0x98 */ u8 unk_0x98[0xC];
} JKRAram; // size 0xA4

typedef struct JKRDvdFile {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 unk_0x4[0x18];
    /* 0x1C */ OSMutex mMutex;
    /* 0x34 */ OSMutex unk_0x34;
    /* 0x4C */ JKRAramBlock* unk_0x4C;
    /* 0x50 */ OSThread* unk_0x50; /* the thread that is loading the file */
    /* 0x54 */ void* unk_0x54; /* deleted through its vtable */
    /* 0x58 */ u32 unk_0x58;
    /* 0x5C */ DVDFileInfo mFileInfo;
    /* 0x98 */ u8 unk_0x98[0x60];
} JKRDvdFile; // size 0xF8

/* JKRDvdAramRipper's command */
typedef struct JKRADCommand {
    /* 0x00 */ JSUPtrLink mLink;
    /* 0x10 */ u8 unk_0x10[0x18];
    /* 0x28 */ JKRDvdFile* mDvdFile;
    /* 0x2C */ u32 unk_0x2C;
    /* 0x30 */ JKRAramBlock* mBlock;
    /* 0x34 */ s32 mExpandSwitch;
    /* 0x38 */ void (*mCallback)(struct JKRADCommand* command);
    /* 0x3C */ u32 mOffset;
    /* 0x40 */ u32 mMaxSize;
    /* 0x44 */ u32* mReturnSize;
    /* 0x48 */ s32 unk_0x48;
    /* 0x4C */ u8 unk_0x4C; /* 1: the command owns mDvdFile */
    /* 0x50 */ JKRAramStreamCommand* mStreamCommand;
} JKRADCommand;

extern u8 lbl_80539D68;          // JKRDvdAramRipper::errorRetry
extern u8* lbl_8053A800;         // szpBuf
extern u8* lbl_8053A804;         // szpEnd
extern u32 lbl_8053A820;         // srcOffset
extern u32 lbl_8053A824;         // transLeft
extern u8* lbl_8053A828;         // srcLimit
extern JKRDvdFile* lbl_8053A82C; // srcFile
extern JSUPtrList lbl_8052E82C;  // JKRDvdAramRipper::sDvdAramAsyncList

void fn_80043568(OSMutex* mutex);                                                     // OSLockMutex
void fn_80043644(OSMutex* mutex);                                                     // OSUnlockMutex
s32 fn_80048874(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, s32 prio); // DVDReadPrio
void fn_8004C228(void);                                                               // VIWaitForRetrace
JKRAramStreamCommand* fn_8007BB3C(JKRAramStreamCommand* command, BOOL isNonBlocking); // JKRAramStream::sync
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object);                              // JSUPtrLink::JSUPtrLink
void* fn_80086E44(JSUPtrLink* self, s16 shouldDelete);                                // JSUPtrLink::~JSUPtrLink
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);                                   // JSUPtrList::remove

typedef struct JKRHeap JKRHeap;
typedef void (*JKRADCommandCallback)(JKRADCommand* command);

extern u8* lbl_8053A814;      // dmaBuf
extern u8* lbl_8053A81C;      // dmaCurrent
extern JKRHeap* lbl_8053A8A8; // sSystemHeap

extern u32 lbl_80539D6C;      // JKRDvdAramRipper::sSZSBufferSize
extern u8* lbl_8053A808;      // refBuf
extern u8* lbl_8053A80C;      // refEnd
extern u8* lbl_8053A810;      // refCurrent
extern u8* lbl_8053A818;      // dmaEnd
extern u32 lbl_8053A830;      // fileOffset
extern u32 lbl_8053A834;      // readCount
extern u32 lbl_8053A838;      // maxDest
extern u8 lbl_8053A83C;       // whether decompMutex is initialized
extern u32* lbl_8053A840;     // tsPtr
extern u32 lbl_8053A844;      // tsArea
extern OSMutex lbl_804BA004;  // decompMutex

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
void fn_80043530(OSMutex* mutex);                          // OSInitMutex
void* fn_800838C8(JKRHeap* heap, u32 size, int alignment); // JKRHeap::alloc
void fn_800838F4(void* ptr, JKRHeap* heap);                // JKRHeap::free

static inline void* JKRAllocFromSysHeap(u32 size, int alignment) {
    return fn_800838C8(lbl_8053A8A8, size, alignment);
}

static inline void JKRFree(void* ptr) {
    fn_800838F4(ptr, 0);
}

u8* fn_8007F8C8(void);                                     // firstSrcData
s32 fn_8007F648(u8* src, u32 address);                     // decompSZS_subroutine
u8* fn_8007F97C(u8* src);                                  // nextSrcData
u32 fn_8007FA68(u32 address);                              // dmaBufferFlush

void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);                             // operator new
BOOL fn_8007B268(s32 direction, u32 source, u32 destination, u32 length, void* block); // JKRAramPiece::orderSync

#pragma cplusplus on
extern "C" {
JKRADCommand* fn_8007EEAC(JKRDvdFile* file, u32 address, s32 expandSwitch, JKRADCommandCallback callback, u32 offset,
                          u32 maxSize, u32* returnSize);         // JKRDvdAramRipper::loadToAram_Async
JKRADCommand* fn_8007EF58(JKRADCommand* command);                // JKRDvdAramRipper::callCommand_Async
BOOL fn_8007F324(JKRADCommand* command, BOOL isNonBlocking);     // JKRDvdAramRipper::syncAram
JKRADCommand* fn_8007F404(JKRADCommand* self);                   // JKRADCommand::JKRADCommand
JKRADCommand* fn_8007F444(JKRADCommand* self, s16 shouldDelete); // JKRADCommand::~JKRADCommand
JKRDvdFile* fn_8007E7E0(JKRDvdFile* self);                       // JKRDvdFile::JKRDvdFile
JKRDvdFile* fn_8007E904(JKRDvdFile* self, s16 shouldDelete);     // JKRDvdFile::~JKRDvdFile
u8 fn_8007EA84(JKRDvdFile* self, s32 entryNum);                  // JKRDvdFile::open
void* fn_8007EE08(JKRDvdFile* file, u32 address, s32 expandSwitch, u32 offset, u32 maxSize,
                  u32* returnSize); // JKRDvdAramRipper::loadToAram
}

extern "C" {
extern JKRAram* lbl_8053A7A0;                                                                 // JKRAram::sAramObject
OSThread* fn_80045214(void);                                                                  // OSGetCurrentThread
void DCInvalidateRange(void* addr, u32 length);
JKRAramBlock* fn_8007B030(JKRAramHeap* self, u32 size, s32 allocMode);                        // JKRAramHeap::alloc
JKRAramStreamCommand* fn_8007BA74(void* stream, u32 address, u32 size, u32 offset, u32* returnSize); // JKRAramStream::write_StreamToAram_Async
s32 fn_8007E5F0(u8* src);                                                                     // JKRDecomp::checkCompressed
s32 fn_8007F4D0(JKRDvdFile* file, u32 address, u32 fileSize, u32 maxDest, u32 fileOffset, u32 srcOffset,
                u32* returnSize);                                                             // JKRDecompressFromDVDToAram
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);                                           // JSUPtrList::append
void* fn_800874D0(void* self, JKRDvdFile* file);                                              // JSUFileInputStream::JSUFileInputStream
}

/* JKRFile's virtual functions, as called on a JKRDvdFile. */
class JKRFile {
public:
    /* 0x08 */ virtual ~JKRFile();
    /* 0x0C */ virtual bool open(const char* path);
    /* 0x10 */ virtual void close();
    /* 0x14 */ virtual s32 readData(void* addr, s32 length, s32 offset);
    /* 0x18 */ virtual s32 writeData(const void* addr, s32 length, s32 offset);
    /* 0x1C */ virtual s32 getFileSize() const;
};

// new (JKRHeap::sSystemHeap, -4) JSUFileInputStream(file)
static inline void* newFileInputStream(JKRDvdFile* file) {
    void* stream = fn_8008440C(0x10, lbl_8053A8A8, -4);
    if (stream != 0) {
        stream = fn_800874D0(stream, file);
    }
    return stream;
}

static inline u8 isErrorRetry(void) {
    return lbl_80539D68;
}

static inline JKRAramBlock* JKRAllocFromAram(u32 size, s32 allocMode) {
    return fn_8007B030(lbl_8053A7A0->mAramHeap, size, allocMode);
}

// JKRDecomp::checkCompressed, with ASR archives treated as uncompressed
static inline s32 checkCompressed_noASR(u8* src) {
    s32 compression = fn_8007E5F0(src);
    if (compression == 3) {
        compression = 0;
    }
    return compression;
}

// size of the expanded data, from an SZP / SZS header
static inline u32 getExpandSize(u8* src) {
    return (src[4] << 24) | (src[5] << 16) | (src[6] << 8) | src[7];
}

/* A JKRDvdFile on the stack. */
class JKRLocalDvdFile {
public:
    JKRLocalDvdFile() { fn_8007E7E0(&mFile); }
    ~JKRLocalDvdFile() { fn_8007E904(&mFile, -1); }

    /* 0x00 */ JKRDvdFile mFile;
};
#pragma cplusplus reset

extern void* fn_80086EDC(GlobalObject* object, s16 flag);
extern void dtor_80084580(void* ptr);
void* fn_8007ED18(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_80086EDC(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

#pragma cplusplus on
extern "C" void* fn_8007ED6C(s32 entryNum, u32 address, s32 expandSwitch, u32 offset, u32 maxSize, u32* returnSize) {
    JKRLocalDvdFile file;

    if (!fn_8007EA84(&file.mFile, entryNum)) {
        return NULL;
    }
    return fn_8007EE08(&file.mFile, address, expandSwitch, offset, maxSize, returnSize);
}
#pragma cplusplus reset

void* fn_8007EE08(JKRDvdFile* file, u32 address, s32 expandSwitch, u32 offset, u32 maxSize, u32* returnSize) {
    JKRADCommand* command = fn_8007EEAC(file, address, expandSwitch, NULL, offset, maxSize, returnSize);
    void* block;

    fn_8007F324(command, FALSE);
    if (command->unk_0x48 < 0) {
        fn_8007F444(command, 1);
        return NULL;
    }
    if (address != 0) {
        fn_8007F444(command, 1);
        return (void*)-1;
    }
    block = command->mBlock;
    fn_8007F444(command, 1);
    return block;
}

JKRADCommand* fn_8007EEAC(JKRDvdFile* file, u32 address, s32 expandSwitch, JKRADCommandCallback callback, u32 offset,
                          u32 maxSize, u32* returnSize) {
    JKRADCommand* command = (JKRADCommand*)fn_8008440C(sizeof(JKRADCommand), lbl_8053A8A8, -4);

    if (command != NULL) {
        command = fn_8007F404(command);
    }
    command->mDvdFile = file;
    command->unk_0x2C = address;
    command->mBlock = NULL;
    command->mExpandSwitch = expandSwitch;
    command->mCallback = callback;
    command->mOffset = offset;
    command->mMaxSize = maxSize;
    command->mReturnSize = returnSize;
    if (fn_8007EF58(command) == NULL) {
        fn_8007F444(command, 1);
        return NULL;
    }
    return command;
}

#pragma cplusplus on
extern "C" JKRADCommand* fn_8007EF58(JKRADCommand* command) {
    bool result = true;
    JKRDvdFile* dvdFile = command->mDvdFile;
    s32 compression = 0;
    u32 expandSize;
    u32 fileSize;
    void* stream;

    fn_80043568(&dvdFile->unk_0x34);
    if (command->mReturnSize != 0) {
        *command->mReturnSize = 0;
    }

    if (dvdFile->unk_0x50 != 0) {
        result = false;
    } else {
        dvdFile->unk_0x50 = fn_80045214();
        stream = fn_8008440C(0x10, lbl_8053A8A8, -4);
        if (stream != 0) {
            stream = fn_800874D0(stream, dvdFile);
        }
        dvdFile->unk_0x54 = stream;

        fileSize = ((JKRFile*)dvdFile)->getFileSize();
        if (command->mMaxSize != 0 && fileSize > command->mMaxSize) {
            fileSize = command->mMaxSize;
        }
        fileSize = (fileSize + 0x1F) & ~0x1F;

        if (command->mExpandSwitch == 1) {
            u8 buffer[0x40];
            u8* header = (u8*)(((u32)buffer + 0x1F) & ~0x1F);

            while (TRUE) {
                s32 readResult = fn_80048874(&dvdFile->mFileInfo, header, 0x20, 0, 2);
                if (readResult >= 0) {
                    break;
                }
                if (!isErrorRetry()) {
                    delete (JKRVirtualObject*)stream;
                    return 0;
                }
                fn_8004C228();
            }
            DCInvalidateRange(header, 0x20);
            compression = checkCompressed_noASR(header);
            expandSize = getExpandSize(header);
            if (command->mMaxSize != 0 && expandSize > command->mMaxSize) {
                expandSize = command->mMaxSize;
            }
        }

        if (compression == 0) {
            command->mExpandSwitch = 0;
        }

        if (command->mExpandSwitch == 1) {
            if (command->unk_0x2C == 0 && command->mBlock == 0) {
                command->mBlock = JKRAllocFromAram(expandSize, 0);
                if (command->mBlock != 0) {
                    command->unk_0x2C = command->mBlock->mAddress;
                }
                dvdFile->unk_0x4C = command->mBlock;
            }
            if (command->mBlock != 0) {
                command->unk_0x2C = command->mBlock->mAddress;
            }
            if (command->unk_0x2C == 0) {
                dvdFile->unk_0x50 = 0;
                return 0;
            }
        } else {
            if (command->unk_0x2C == 0 && command->mBlock == 0) {
                command->mBlock = JKRAllocFromAram(fileSize, 0);
            }
            if (command->mBlock != 0) {
                command->unk_0x2C = command->mBlock->mAddress;
            }
            if (command->unk_0x2C == 0) {
                dvdFile->unk_0x50 = 0;
                return 0;
            }
        }

        if (compression == 0) {
            command->mStreamCommand = fn_8007BA74(stream, command->unk_0x2C, fileSize - command->mOffset,
                                                  command->mOffset, command->mReturnSize);
        } else if (compression == 1) {
            command->mStreamCommand = fn_8007BA74(stream, command->unk_0x2C, fileSize - command->mOffset,
                                                  command->mOffset, command->mReturnSize);
        } else if (compression == 2) {
            command->mStreamCommand = 0;
            fn_8007F4D0(command->mDvdFile, command->unk_0x2C, fileSize, expandSize, command->mOffset, 0,
                        command->mReturnSize);
        }

        if (command->mCallback == 0) {
            fn_80086F58(&lbl_8052E82C, &command->mLink);
        } else {
            command->mCallback(command);
        }
    }

    fn_80043644(&dvdFile->unk_0x34);
    return result == true ? command : 0;
}
#pragma cplusplus reset

extern void* lbl_80499028[];
extern void* lbl_80499090[];
void* fn_80086A9C(void* self, s16 shouldDelete);
void* fn_8007F2B4(void** self, s16 shouldDelete) {
    if (self != NULL) {
        *self = lbl_80499090;
        if (self != NULL) {
            *self = lbl_80499028;
            fn_80086A9C(self, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" BOOL fn_8007F324(JKRADCommand* command, BOOL isNonBlocking) {
    JKRDvdFile* dvdFile = command->mDvdFile;

    fn_80043568(&dvdFile->unk_0x34);
    if (command->mStreamCommand != NULL) {
        JKRAramStreamCommand* result = fn_8007BB3C(command->mStreamCommand, isNonBlocking);
        command->unk_0x48 = result ? 0 : -1;
        if (isNonBlocking && !result) {
            fn_80043644(&dvdFile->unk_0x34);
            return FALSE;
        }
    }
    fn_80087298(&lbl_8052E82C, &command->mLink);
    if (command->mStreamCommand != NULL) {
        dtor_80084580(command->mStreamCommand);
    }
    delete (JKRVirtualObject*)dvdFile->unk_0x54;
    dvdFile->unk_0x50 = 0;
    fn_80043644(&dvdFile->unk_0x34);
    return TRUE;
}
#pragma cplusplus reset

JKRADCommand* fn_8007F404(JKRADCommand* self) {
    fn_80086E2C(&self->mLink, self);
    self->unk_0x48 = 0;
    self->unk_0x4C = 0;
    return self;
}

#pragma cplusplus on
extern "C" JKRADCommand* fn_8007F444(JKRADCommand* self, s16 shouldDelete) {
    if (self != NULL) {
        if (self->unk_0x4C == 1) {
            delete (JKRVirtualObject*)self->mDvdFile;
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

extern "C" s32 fn_8007F4D0(JKRDvdFile* file, u32 address, u32 fileSize, u32 maxDest, u32 fileOffset, u32 srcOffset,
                           u32* returnSize) {
    BOOL level = OSDisableInterrupts();
    u32 bufferSize;
    u8* src;
    s32 result;

    if (!lbl_8053A83C) {
        fn_80043530(&lbl_804BA004);
        lbl_8053A83C = TRUE;
    }
    OSRestoreInterrupts(level);
    fn_80043568(&lbl_804BA004);

    bufferSize = lbl_80539D6C;
    lbl_8053A800 = (u8*)JKRAllocFromSysHeap(bufferSize, 0x20);
    lbl_8053A804 = lbl_8053A800 + bufferSize;
    lbl_8053A808 = (u8*)JKRAllocFromSysHeap(0x1120, 0);
    lbl_8053A80C = lbl_8053A808 + 0x1120;
    lbl_8053A810 = lbl_8053A808;
    lbl_8053A814 = (u8*)JKRAllocFromSysHeap(0x100, 0x20);
    lbl_8053A818 = lbl_8053A814 + 0x100;
    lbl_8053A81C = lbl_8053A814;
    lbl_8053A82C = file;
    lbl_8053A820 = srcOffset;
    lbl_8053A824 = fileSize - srcOffset;
    lbl_8053A830 = fileOffset;
    lbl_8053A834 = 0;
    lbl_8053A838 = maxDest;
    lbl_8053A840 = returnSize != NULL ? returnSize : &lbl_8053A844;
    *lbl_8053A840 = 0;

    src = fn_8007F8C8();
    if (src != NULL) {
        result = fn_8007F648(src, address);
    } else {
        result = -1;
    }
    JKRFree(lbl_8053A800);
    JKRFree(lbl_8053A808);
    JKRFree(lbl_8053A814);
    fn_80043644(&lbl_804BA004);
    return result;
}

s32 fn_8007F648(u8* src, u32 address) {
    u32 endAddress;
    u8* copySource;
    s32 validBitCount = 0;
    s32 currCodeByte = 0;
    s32 numBytes;
    u32 writeCount = 0;
    u32 dmaAddress = address;

    if (src[0] != 'Y' || src[1] != 'a' || src[2] != 'z' || src[3] != '0') {
        return -1;
    }

    endAddress = address + (*(u32*)(src + 4) - lbl_8053A830);
    if (endAddress > address + lbl_8053A838) {
        endAddress = address + lbl_8053A838;
    }
    src += 0x10;

    do {
        if (validBitCount == 0) {
            if (src > lbl_8053A828 && lbl_8053A824 != 0) {
                src = fn_8007F97C(src);
            }
            currCodeByte = *src;
            validBitCount = 8;
            src++;
        }
        if (currCodeByte & 0x80) {
            if (lbl_8053A834 >= lbl_8053A830) {
                *(lbl_8053A81C++) = *src;
                address++;
                writeCount++;
                if (lbl_8053A81C == lbl_8053A818) {
                    dmaAddress += fn_8007FA68(dmaAddress);
                }
                if (address == endAddress) {
                    break;
                }
            }
            *(lbl_8053A810++) = *src;
            if (lbl_8053A810 == lbl_8053A80C) {
                lbl_8053A810 = lbl_8053A808;
            }
            src++;
            lbl_8053A834++;
        } else {
            s32 code = src[0];
            u32 dist = src[1] | ((code & 0x0F) << 8);
            numBytes = code >> 4;
            src += 2;
            copySource = lbl_8053A810 - dist - 1;
            if (copySource < lbl_8053A808) {
                copySource += lbl_8053A80C - lbl_8053A808;
            }
            if (numBytes == 0) {
                numBytes = *src + 0x12;
                src++;
            } else {
                numBytes += 2;
            }
            do {
                if (lbl_8053A834 >= lbl_8053A830) {
                    *(lbl_8053A81C++) = *copySource;
                    address++;
                    writeCount++;
                    if (lbl_8053A81C == lbl_8053A818) {
                        dmaAddress += fn_8007FA68(dmaAddress);
                    }
                    if (address == endAddress) {
                        break;
                    }
                }
                *(lbl_8053A810++) = *copySource;
                if (lbl_8053A810 == lbl_8053A80C) {
                    lbl_8053A810 = lbl_8053A808;
                }
                copySource++;
                if (copySource == lbl_8053A80C) {
                    copySource = lbl_8053A808;
                }
                lbl_8053A834++;
                numBytes--;
            } while (numBytes != 0);
        }
        currCodeByte <<= 1;
        validBitCount--;
    } while (address < endAddress);

    fn_8007FA68(dmaAddress);
    *lbl_8053A840 = writeCount;
    return 0;
}

#pragma cplusplus reset

u8* fn_8007F8C8(void) {
    u8* buffer;
    u32 length;
    u32 size;

    lbl_8053A828 = lbl_8053A804 - 0x19;
    buffer = lbl_8053A800;
    length = lbl_8053A804 - lbl_8053A800;
    size = lbl_8053A824 < length ? lbl_8053A824 : length;
    while (TRUE) {
        s32 result = fn_80048874(&lbl_8053A82C->mFileInfo, buffer, size, 0, 2);
        if (result >= 0) {
            break;
        }
        if (!lbl_80539D68) {
            return NULL;
        }
        fn_8004C228();
    }
    lbl_8053A820 += size;
    lbl_8053A824 -= size;
    return buffer;
}

u8* fn_8007F97C(u8* src) {
    u8* buffer;
    u32 limit = lbl_8053A804 - src;
    u32 size;

    if (limit & 0x1F) {
        buffer = lbl_8053A800 + 0x20 - (limit & 0x1F);
    } else {
        buffer = lbl_8053A800;
    }
    memcpy(buffer, src, limit);
    size = lbl_8053A804 - (buffer + limit);
    if (size > lbl_8053A824) {
        size = lbl_8053A824;
    }
    while (TRUE) {
        s32 result = fn_80048874(&lbl_8053A82C->mFileInfo, buffer + limit, size, lbl_8053A820, 2);
        if (result >= 0) {
            break;
        }
        if (!lbl_80539D68) {
            return NULL;
        }
        fn_8004C228();
    }
    lbl_8053A820 += size;
    lbl_8053A824 -= size;
    if (lbl_8053A824 == 0) {
        lbl_8053A828 = buffer + limit + size;
    }
    return buffer;
}

u32 fn_8007FA68(u32 address) {
    u32 length;

    if (lbl_8053A81C == lbl_8053A814) {
        return 0;
    }
    length = (lbl_8053A81C - lbl_8053A814 + 0x1F) & ~0x1F;
    fn_8007B268(0, (u32)lbl_8053A814, address, length, NULL);
    lbl_8053A81C = lbl_8053A814;
    return length;
}

