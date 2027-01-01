/* JSystem's JKRDvdRipper (JKRDvdRipper.cpp): 0x80080774 to 0x800813BC. */
#include "common.h"

#pragma use_lmw_stmw on
#pragma readonly_strings on

typedef struct JKRHeap JKRHeap;

typedef struct OSMutex {
    /* 0x00 */ u8 unk_0x0[0x18];
} OSMutex; // size 0x18

extern OSMutex lbl_804BA02C; // decompMutex

typedef struct DVDFileInfo {
    /* 0x00 */ u8 unk_0x0[0x34];
    /* 0x34 */ u32 length;
    /* 0x38 */ void* callback;
} DVDFileInfo; // size 0x3C

typedef struct JKRDvdFile {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 unk_0x4[0x14];
    /* 0x18 */ u8 mIsAvailable;
    /* 0x19 */ u8 unk_0x19[0x43];
    /* 0x5C */ DVDFileInfo mFileInfo;
    /* 0x98 */ u8 unk_0x98[0x60];
} JKRDvdFile; // size 0xF8

extern u8 lbl_80539D70;          // JKRDvdRipper::errorRetry
extern u8* lbl_8053A848;         // szpBuf
extern u8* lbl_8053A84C;         // szpEnd
extern u32 lbl_8053A85C;         // srcOffset
extern u32 lbl_8053A860;         // transLeft
extern u8* lbl_8053A864;         // srcLimit
extern JKRDvdFile* lbl_8053A868; // srcFile
extern u32 lbl_80539D74;         // JKRDvdRipper::sSZSBufferSize
extern u8* lbl_8053A850;         // refBuf
extern u8* lbl_8053A854;         // refEnd
extern u8* lbl_8053A858;         // refCurrent
extern u32 lbl_8053A86C;         // fileOffset
extern u32 lbl_8053A870;         // readCount
extern u32 lbl_8053A874;         // maxDest
extern u8 lbl_8053A878;          // whether decompMutex is initialised
extern u32* lbl_8053A87C;        // tsPtr
extern u32 lbl_8053A880;         // tsArea
extern JKRHeap* lbl_8053A8A8;    // JKRHeap::sSystemHeap

void DCInvalidateRange(void* addr, u32 length);
s32 fn_80048874(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, s32 prio); // DVDReadPrio
void fn_8004C228(void);                                                               // VIWaitForRetrace
JKRDvdFile* fn_8007E7E0(JKRDvdFile* self);                                            // JKRDvdFile::JKRDvdFile
JKRDvdFile* fn_8007E904(JKRDvdFile* self, s16 shouldDelete);                          // JKRDvdFile::~JKRDvdFile
u8 fn_8007EA0C(JKRDvdFile* self, const char* path);                                   // JKRDvdFile::open

u8 fn_8007EA84(JKRDvdFile* self, s32 entryNum); // JKRDvdFile::open

#pragma cplusplus on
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

/* A JKRDvdFile on the stack: constructed here, closed and destroyed when it goes out of scope. */
class JKRLocalDvdFile {
public:
    JKRLocalDvdFile() { fn_8007E7E0(&mFile); }
    ~JKRLocalDvdFile() { fn_8007E904(&mFile, -1); }

    /* 0x00 */ JKRDvdFile mFile;
};
#pragma cplusplus reset

// JKRDvdRipper::loadToMainRAM, from a path, from an entry number and from an open file
void* fn_80080828(s32 entryNum, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap, s32 allocDirection,
                  u32 offset, s32* compression, u32* returnSize);
void* fn_80080774(const char* path, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap, s32 allocDirection,
                  u32 offset, s32* compression, u32* returnSize);
void* fn_800808DC(JKRDvdFile* file, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap, s32 allocDirection,
                  u32 offset, s32* compression, u32* returnSize);
u8* fn_800811D4(void);    // firstSrcData
u8* fn_800812A8(u8* src); // nextSrcData

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
void fn_80040FEC(u8* addr, u32 nBytes);                    // DCStoreRangeNoSync
void fn_80043530(OSMutex* mutex);                          // OSInitMutex
void fn_80043568(OSMutex* mutex);                          // OSLockMutex
void fn_80043644(OSMutex* mutex);                          // OSUnlockMutex
void* fn_800838C8(JKRHeap* heap, u32 size, int alignment); // JKRHeap::alloc
void fn_800838F4(void* ptr, JKRHeap* heap);                // JKRHeap::free
s32 fn_80080F1C(u8* src, u8* dst);                         // decompSZS_subroutine
void* fn_80083868(u32 size, int alignment, JKRHeap* heap); // JKRHeap::alloc
s32 fn_8007E5F0(u8* src);                                  // JKRDecomp::checkCompressed
s32 fn_8007E23C(u8* src, u8* dst, u32 srcLength, u32 dstLength);       // JKRDecomp::orderSync
void fn_8008A324(const char* file, int line, const char* format, ...); // JUTException::panic_f

static inline DVDFileInfo* JKRDvdFile_getFileInfo(JKRDvdFile* self) {
    return &self->mFileInfo;
}

static inline u8 isErrorRetry(void) {
    return lbl_80539D70;
}

static inline void* JKRAllocFromHeap(JKRHeap* heap, u32 size, int alignment) {
    return fn_80083868(size, alignment, heap);
}

static inline void JKRFree(void* ptr) {
    fn_800838F4(ptr, 0);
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
// JKRDecompressFromDVD
s32 fn_80080DA8(JKRDvdFile* file, u8* dst, u32 fileSize, u32 maxDest, u32 fileOffset, u32 srcOffset, u32* returnSize);

#pragma cplusplus on
extern "C" void* fn_80080774(const char* path, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap,
                             s32 allocDirection, u32 offset, s32* compression, u32* returnSize) {
    JKRLocalDvdFile file;

    if (!fn_8007EA0C(&file.mFile, path)) {
        return 0;
    }
    return fn_800808DC(&file.mFile, dst, expandSwitch, dstLength, heap, allocDirection, offset, compression,
                       returnSize);
}

#pragma cplusplus on
extern "C" void* fn_80080828(s32 entryNum, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap,
                             s32 allocDirection, u32 offset, s32* compression, u32* returnSize) {
    JKRLocalDvdFile file;

    if (!fn_8007EA84(&file.mFile, entryNum)) {
        return 0;
    }
    return fn_800808DC(&file.mFile, dst, expandSwitch, dstLength, heap, allocDirection, offset, compression,
                       returnSize);
}

#pragma cplusplus on
extern "C" void* fn_800808DC(JKRDvdFile* file, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap,
                             s32 allocDirection, u32 offset, s32* compression, u32* returnSize) {
    s32 fileSize;
    bool allocated = false;
    s32 type = 0;
    u32 expandSize;
    u8* src = 0;

    fileSize = (((JKRFile*)file)->getFileSize() + 0x1F) & ~0x1F;
    if (expandSwitch == 1) {
        u8 buffer[0x40];
        u8* header = (u8*)(((u32)buffer + 0x1F) & ~0x1F);

        while (TRUE) {
            s32 result = fn_80048874(JKRDvdFile_getFileInfo(file), header, 0x20, 0, 2);
            if (result >= 0) {
                break;
            }
            if (result == -3 || !isErrorRetry()) {
                return 0;
            }
            fn_8004C228();
        }
        DCInvalidateRange(header, 0x20);
        type = checkCompressed_noASR(header);
        expandSize = getExpandSize(header);
    }

    if (compression != 0) {
        *compression = type;
    }

    if (expandSwitch == 1 && type != 0) {
        if (dstLength != 0 && expandSize > dstLength) {
            expandSize = dstLength;
        }
        if (dst == 0) {
            dst = (u8*)JKRAllocFromHeap(heap, expandSize, allocDirection == 1 ? 0x20 : -0x20);
            allocated = true;
        }
        if (dst == 0) {
            return 0;
        }
        if (type == 1) {
            src = (u8*)JKRAllocFromHeap(heap, fileSize, 0x20);
            if (src == 0 && allocated == true) {
                JKRFree(dst);
                return 0;
            }
        }
    } else {
        if (dst == 0) {
            u32 size = fileSize - offset;
            if (dstLength != 0 && size > dstLength) {
                size = dstLength;
            }
            dst = (u8*)JKRAllocFromHeap(heap, size, allocDirection == 1 ? 0x20 : -0x20);
            allocated = true;
        }
        if (dst == 0) {
            return 0;
        }
    }

    if (type == 0) {
        s32 fileType = 0;

        if (offset != 0) {
            u8 buffer[0x40];
            u8* header = (u8*)(((u32)buffer + 0x1F) & ~0x1F);

            while (TRUE) {
                s32 result = fn_80048874(JKRDvdFile_getFileInfo(file), header, 0x20, offset, 2);
                if (result >= 0) {
                    break;
                }
                if (result == -3 || !isErrorRetry()) {
                    if (allocated == true) {
                        JKRFree(dst);
                    }
                    return 0;
                }
                fn_8004C228();
            }
            DCInvalidateRange(header, 0x20);
            fileType = checkCompressed_noASR(header);
        }

        if (fileType == 0 || expandSwitch == 2 || expandSwitch == 0) {
            s32 size = fileSize - offset;
            if (dstLength != 0 && dstLength < size) {
                size = dstLength;
            }
            while (TRUE) {
                s32 result = fn_80048874(JKRDvdFile_getFileInfo(file), dst, size, offset, 2);
                if (result >= 0) {
                    break;
                }
                if (result == -3 || !isErrorRetry()) {
                    if (allocated == true) {
                        JKRFree(dst);
                    }
                    return 0;
                }
                fn_8004C228();
            }
            if (returnSize != 0) {
                *returnSize = size;
            }
            return dst;
        } else if (fileType == 2) {
            fn_80080DA8(file, dst, fileSize, dstLength, 0, offset, returnSize);
        } else {
            fn_8008A324("JKRDvdRipper.cpp", 323, "%s", "Sorry, not applied for SZP archive.");
        }
        return dst;
    } else if (type == 1) {
        if (offset != 0) {
            fn_8008A324("JKRDvdRipper.cpp", 333, "%s", "Not support SZP with offset read");
        }
        while (TRUE) {
            s32 result = fn_80048874(JKRDvdFile_getFileInfo(file), src, fileSize, 0, 2);
            if (result >= 0) {
                break;
            }
            if (result == -3 || !isErrorRetry()) {
                if (allocated == true) {
                    JKRFree(dst);
                }
                JKRFree(src);
                return 0;
            }
            fn_8004C228();
        }
        DCInvalidateRange(src, fileSize);
        fn_8007E23C(src, dst, expandSize, offset);
        JKRFree(src);
        if (returnSize != 0) {
            *returnSize = expandSize;
        }
        return dst;
    } else if (type == 2) {
        if (fn_80080DA8(file, dst, fileSize, expandSize, offset, 0, returnSize) != 0u) {
            if (allocated) {
                JKRFree(dst);
            }
            dst = 0;
        }
        return dst;
    } else if (allocated) {
        JKRFree(dst);
        dst = 0;
    }
    return 0;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_80080DA8(JKRDvdFile* file, u8* dst, u32 fileSize, u32 maxDest, u32 fileOffset, u32 srcOffset,
                           u32* returnSize) {
    BOOL level = OSDisableInterrupts();
    u32 bufferSize;
    u8* src;
    s32 result;

    if (!lbl_8053A878) {
        fn_80043530(&lbl_804BA02C);
        lbl_8053A878 = TRUE;
    }
    OSRestoreInterrupts(level);
    fn_80043568(&lbl_804BA02C);

    bufferSize = lbl_80539D74;
    lbl_8053A848 = (u8*)fn_800838C8(lbl_8053A8A8, bufferSize, -0x20);
    lbl_8053A84C = lbl_8053A848 + bufferSize;
    if (fileOffset != 0) {
        lbl_8053A850 = (u8*)fn_800838C8(lbl_8053A8A8, 0x1120, -4);
        lbl_8053A854 = lbl_8053A850 + 0x1120;
        lbl_8053A858 = lbl_8053A850;
    } else {
        lbl_8053A850 = 0;
    }
    lbl_8053A868 = file;
    lbl_8053A85C = srcOffset;
    lbl_8053A860 = fileSize - srcOffset;
    lbl_8053A86C = fileOffset;
    lbl_8053A870 = 0;
    lbl_8053A874 = maxDest;
    lbl_8053A87C = returnSize != 0 ? returnSize : &lbl_8053A880;
    *lbl_8053A87C = 0;

    src = fn_800811D4();
    if (src != 0) {
        result = fn_80080F1C(src, dst);
    } else {
        result = -1;
    }
    fn_800838F4(lbl_8053A848, 0);
    if (lbl_8053A850 != 0) {
        fn_800838F4(lbl_8053A850, 0);
    }
    fn_80040FEC(dst, *lbl_8053A87C);
    fn_80043644(&lbl_804BA02C);
    return result;
}

#pragma cplusplus on
extern "C" s32 fn_80080F1C(u8* src, u8* dst) {
    u8* endPtr;
    u8* copySource;
    s32 validBitCount = 0;
    s32 currCodeByte = 0;
    s32 numBytes;
    u32 dist;
    u32 writeCount = 0;

    if (src[0] != 'Y' || src[1] != 'a' || src[2] != 'z' || src[3] != '0') {
        return -1;
    }

    endPtr = dst + (*(u32*)(src + 4) - lbl_8053A86C);
    if (endPtr > dst + lbl_8053A874) {
        endPtr = dst + lbl_8053A874;
    }
    src += 0x10;

    do {
        if (validBitCount == 0) {
            if (src > lbl_8053A864 && lbl_8053A860 != 0) {
                src = fn_800812A8(src);
                if (src == 0) {
                    return -1;
                }
            }
            currCodeByte = *src;
            validBitCount = 8;
            src++;
        }
        if (currCodeByte & 0x80) {
            if (lbl_8053A86C != 0) {
                if (lbl_8053A870 >= lbl_8053A86C) {
                    *dst = *src;
                    dst++;
                    writeCount++;
                    if (dst == endPtr) {
                        break;
                    }
                }
                *(lbl_8053A858++) = *src;
                if (lbl_8053A858 == lbl_8053A854) {
                    lbl_8053A858 = lbl_8053A850;
                }
                src++;
            } else {
                *dst = *src;
                dst++;
                src++;
                writeCount++;
                if (dst == endPtr) {
                    break;
                }
            }
            lbl_8053A870++;
        } else {
            dist = src[1] | ((src[0] & 0x0F) << 8);
            numBytes = src[0] >> 4;
            src += 2;
            if (lbl_8053A86C != 0) {
                copySource = lbl_8053A858 - dist - 1;
                if (copySource < lbl_8053A850) {
                    copySource += lbl_8053A854 - lbl_8053A850;
                }
            } else {
                copySource = dst - dist - 1;
            }
            if (numBytes == 0) {
                numBytes = *src + 0x12;
                src++;
            } else {
                numBytes += 2;
            }
            if (lbl_8053A86C != 0) {
                do {
                    if (lbl_8053A870 >= lbl_8053A86C) {
                        *dst = *copySource;
                        dst++;
                        writeCount++;
                        if (dst == endPtr) {
                            break;
                        }
                    }
                    *(lbl_8053A858++) = *copySource;
                    if (lbl_8053A858 == lbl_8053A854) {
                        lbl_8053A858 = lbl_8053A850;
                    }
                    copySource++;
                    if (copySource == lbl_8053A854) {
                        copySource = lbl_8053A850;
                    }
                    lbl_8053A870++;
                    numBytes--;
                } while (numBytes != 0);
            } else {
                do {
                    *dst = *copySource;
                    dst++;
                    writeCount++;
                    if (dst == endPtr) {
                        break;
                    }
                    copySource++;
                    lbl_8053A870++;
                    numBytes--;
                } while (numBytes != 0);
            }
        }
        currCodeByte <<= 1;
        validBitCount--;
    } while (dst < endPtr);

    *lbl_8053A87C = writeCount;
    return 0;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset
u8* fn_800811D4(void) {
    u8* buffer;
    u32 length;
    u32 size;

    lbl_8053A864 = lbl_8053A84C - 0x19;
    buffer = lbl_8053A848;
    length = lbl_8053A84C - lbl_8053A848;
    size = lbl_8053A860 < length ? lbl_8053A860 : length;
    while (TRUE) {
        s32 result = fn_80048874(&lbl_8053A868->mFileInfo, buffer, size, lbl_8053A85C, 2);
        if (result >= 0) {
            break;
        }
        if (result == -3 || !lbl_80539D70) {
            return NULL;
        }
        fn_8004C228();
    }
    DCInvalidateRange(buffer, size);
    lbl_8053A85C += size;
    lbl_8053A860 -= size;
    return buffer;
}

u8 fn_800813B4(void);
u8* fn_800812A8(u8* src) {
    u8* buffer;
    u32 limit = lbl_8053A84C - src;
    u32 size;

    if (limit & 0x1F) {
        buffer = lbl_8053A848 + 0x20 - (limit & 0x1F);
    } else {
        buffer = lbl_8053A848;
    }
    memcpy(buffer, src, limit);
    size = lbl_8053A84C - (buffer + limit);
    if (size > lbl_8053A860) {
        size = lbl_8053A860;
    }
    while (TRUE) {
        s32 result = fn_80048874(&lbl_8053A868->mFileInfo, buffer + limit, size, lbl_8053A85C, 2);
        if (result >= 0) {
            break;
        }
        // The original tests the function's address here instead of calling it.
        if (result == -3 || !fn_800813B4) {
            return NULL;
        }
        fn_8004C228();
    }
    DCInvalidateRange(buffer + limit, size);
    lbl_8053A85C += size;
    lbl_8053A860 -= size;
    if (lbl_8053A860 == 0) {
        lbl_8053A864 = buffer + limit + size;
    }
    return buffer;
}

u8 fn_800813B4(void) {
    return lbl_80539D70;
}
