/* Functions from 0x8003F610 to 0x80066EA8, found by decomp-toolkit. */
#include "common.h"
#include "stdarg.h"

#pragma readonly_strings on

// Dolphin SDK OS.c
typedef u8 __OSException;
typedef struct OSContext OSContext;
typedef void (*__OSExceptionHandler)(__OSException exception, OSContext* context);

extern __OSExceptionHandler* OSExceptionTable_8053A3F4;

// Dolphin SDK db.c
typedef struct DBInterface {
    /* 0x00 */ u32 bPresent;
    /* 0x04 */ u32 exceptionMask;
    /* 0x08 */ void (*ExceptionDestination)(void);
    /* 0x0C */ void* exceptionReturn;
} DBInterface; // size 0x10

#define OS_CURRENT_CONTEXT_PADDR 0x00C0
#define OSPhysicalToCached(paddr) ((void*)((u32)(paddr) + 0x80000000))

extern DBInterface* __DBInterface;
extern void OSDumpContext(OSContext* context);
extern void PPCHalt(void);

// Dolphin SDK OSAlloc.c (0x80040A58-0x80040C6C)
#define ALIGNMENT 32
#define HEADERSIZE 32
#define ROUND_UP_32(n) (((u32)(n) + ALIGNMENT - 1) & ~(ALIGNMENT - 1))
#define ROUND_DOWN_32(n) ((u32)(n) & ~(ALIGNMENT - 1))

typedef struct Cell {
    struct Cell* prev;
    struct Cell* next;
    s32 size;
} Cell;

typedef struct HeapDesc {
    s32 size;
    Cell* free;
    Cell* allocated;
} HeapDesc;

extern volatile s32 lbl_80539C00; // __OSCurrHeap
extern HeapDesc* lbl_8053A418;    // HeapArray
extern s32 lbl_8053A41C;          // NumHeaps
extern void* lbl_8053A420;        // ArenaStart
extern void* lbl_8053A424;        // ArenaEnd

// DLInsert
extern Cell* fn_80040A58(Cell* list, Cell* cell);

// Dolphin SDK OSMutex.c
typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;

typedef struct OSThreadQueue {
    OSThread* head;
    OSThread* tail;
} OSThreadQueue;

typedef struct OSMutexLink {
    OSMutex* next;
    OSMutex* prev;
} OSMutexLink;

typedef struct OSMutexQueue {
    OSMutex* head;
    OSMutex* tail;
} OSMutexQueue;

struct OSMutex {
    OSThreadQueue queue;
    OSThread* thread;
    s32 count;
    OSMutexLink link;
};

typedef struct OSCond {
    OSThreadQueue queue;
} OSCond;

struct OSThread {
    u8 unk_0x0[0x2D0];
    s32 priority;
    s32 base;
    u8 unk_0x2D8[0x1C];
    OSMutexQueue queueMutex;
};

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern s32 OSDisableScheduler(void);
extern s32 OSEnableScheduler(void);
extern void OSInitThreadQueue(OSThreadQueue* queue);
extern void fn_80043568(OSMutex* mutex);       // OSLockMutex
extern OSThread* fn_80045214(void);            // OSGetCurrentThread
extern s32 fn_8004533C(OSThread* thread);      // __OSGetEffectivePriority
extern void fn_8004613C(OSThreadQueue* queue); // OSSleepThread
extern void fn_80046228(OSThreadQueue* queue); // OSWakeupThread

// Dolphin SDK OSReboot.c
extern BOOL lbl_8053A450; // Prepared

// Dolphin SDK fstload.c
typedef struct DVDCommandBlock DVDCommandBlock;
typedef struct DVDDiskID DVDDiskID;
typedef void (*DVDCBCallback)(s32 result, DVDCommandBlock* block);

struct DVDDiskID {
    /* 0x00 */ char gameName[4];
    /* 0x04 */ char company[2];
    /* 0x06 */ u8 diskNumber;
    /* 0x07 */ u8 gameVersion;
    /* 0x08 */ u8 streaming;
    /* 0x09 */ u8 streamingBufSize;
    /* 0x0A */ u8 padding[22];
}; // size 0x20

struct DVDCommandBlock {
    /* 0x00 */ DVDCommandBlock* next;
    /* 0x04 */ DVDCommandBlock* prev;
    /* 0x08 */ u32 command;
    /* 0x0C */ s32 state;
    /* 0x10 */ u32 offset;
    /* 0x14 */ u32 length;
    /* 0x18 */ void* addr;
    /* 0x1C */ u32 currTransferSize;
    /* 0x20 */ u32 transferredSize;
    /* 0x24 */ DVDDiskID* id;
    /* 0x28 */ DVDCBCallback callback;
    /* 0x2C */ void* userData;
}; // size 0x30

// Dolphin SDK dvd.c
typedef void (*DVDLowCallback)(u32 intType);

extern DVDCommandBlock* executing_8053A508;
extern DVDCommandBlock DummyCommandBlock_804B5920;
extern volatile BOOL FatalErrorFlag_8053A520;
extern volatile u32 lbl_8053A528;   // Canceling
extern DVDCBCallback lbl_8053A52C;  // CancelCallback
extern u32 lbl_8053A538;            // LastError
extern volatile s32 lbl_8053A53C;   // NumInternalRetry

extern BOOL fn_80047C84(DVDLowCallback callback); // DVDLowRequestError
extern void fn_80048C4C(void);                    // StateTimeout
extern void fn_80048D5C(u32 intType);             // cbForStateGettingError
extern void fn_8004B56C(void);                    // __DVDPrintFatalMessage
extern void cbForStateError(u32 intType);
extern void stateReady(void);
extern void __DVDStoreErrorCode(u32 error);

// Dolphin SDK dvderror.c
typedef struct OSSramEx {
    /* 0x00 */ u8 flashID[2][12];
    /* 0x18 */ u32 wirelessKeyboardID;
    /* 0x1C */ u16 wirelessPadID[4];
    /* 0x24 */ u8 dvdErrorCode;
    /* 0x25 */ u8 padding0;
    /* 0x26 */ u16 flashIDCheckSum[2];
    /* 0x2A */ u8 padding1[2];
} OSSramEx; // size 0x2C

extern OSSramEx* __OSLockSramEx(void);
extern BOOL __OSUnlockSramEx(BOOL commit);
extern u8 ErrorCode2Num(u32 errorCode);

// Dolphin SDK dvdidutils.c
extern int fn_8006D7E8(const char* str1, const char* str2, u32 n); // strncmp

typedef struct DVDBB2 {
    /* 0x00 */ u32 bootFilePosition;
    /* 0x04 */ u32 FSTPosition;
    /* 0x08 */ u32 FSTLength;
    /* 0x0C */ u32 FSTMaxLength;
    /* 0x10 */ void* FSTAddress;
    /* 0x14 */ u32 userPosition;
    /* 0x18 */ u32 userLength;
    /* 0x1C */ u32 padding0;
} DVDBB2; // size 0x20

extern s32 lbl_8053A558; // status
extern DVDBB2* bb2_8053A55C;
extern DVDDiskID* idTmp_8053A560;

extern BOOL fn_8004A678(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback); // DVDReadAbsAsyncForBS
extern BOOL DVDReadDiskID(DVDCommandBlock* block, DVDDiskID* diskID, DVDCBCallback callback);
extern void DVDReset(void);

// Dolphin SDK dvd.c (DVDInit, disc change states)
typedef void (*__OSInterruptHandler)(s16 interrupt, OSContext* context);

typedef struct OSBootInfo {
    /* 0x00 */ DVDDiskID DVDDiskID;
    /* 0x20 */ u32 magic;
    /* 0x24 */ u32 version;
    /* 0x28 */ u32 memorySize;
    /* 0x2C */ u32 consoleType;
    /* 0x30 */ void* arenaLo;
    /* 0x34 */ void* arenaHi;
    /* 0x38 */ void* FSTLocation;
    /* 0x3C */ u32 FSTMaxLength;
} OSBootInfo; // size 0x40

extern const char* __DVDVersion;
extern OSBootInfo* bootInfo_8053A510;
extern DVDDiskID* IDShouldBe_8053A50C;
extern BOOL FirstTimeInBootrom_8053A544;
extern BOOL DVDInitialized_8053A548;
extern void (*lbl_8053A54C)(void); // LastState
extern OSThreadQueue __DVDThreadQueue;
extern DVDBB2 BB2_804B58E0;

extern void OSRegisterVersion(const char* id);
extern void OSReport(const char* msg, ...);
extern void fn_80041FB4(const char* file, int line, const char* msg, ...); // OSPanic
extern __OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, __OSInterruptHandler handler);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void __DVDFSInit(void);
extern void __DVDClearWaitingQueue(void);
extern void __DVDInitWA(void);
extern void __DVDInterruptHandler(s16 interrupt, OSContext* context);
extern void __fstLoad(void);
extern BOOL fn_800477FC(void* addr, u32 length, u32 offset, DVDLowCallback callback); // DVDLowRead
extern void fn_80048A80(void);        // stateReadingFST
extern void fn_80048B14(u32 intType); // cbForStateReadingFST
extern void fn_80048C80(void);        // StateGettingError

// Dolphin SDK dvdfs.c
typedef struct DVDFileInfo DVDFileInfo;
typedef void (*DVDCallback)(s32 result, DVDFileInfo* fileInfo);

struct DVDFileInfo {
    /* 0x00 */ DVDCommandBlock cb;
    /* 0x30 */ u32 startAddr;
    /* 0x34 */ u32 length;
    /* 0x38 */ DVDCallback callback;
}; // size 0x3C

typedef struct FSTEntry {
    /* 0x00 */ u32 isDirAndStringOff;
    /* 0x04 */ u32 parentOrPosition;
    /* 0x08 */ u32 nextEntryOrLength;
} FSTEntry; // size 0xC

#define entryIsDir(i) (((FstStart_8053A4EC[i].isDirAndStringOff & 0xFF000000) == 0) ? FALSE : TRUE)

extern FSTEntry* FstStart_8053A4EC;
extern u32 lbl_8053A4F8; // currentDirectory

extern u32 fn_80048560(u32 entry, char* path, u32 maxlen); // entryToPath
extern BOOL fn_8004A59C(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback, s32 prio); // DVDReadAbsAsyncPrio
extern void fn_80048844(s32 result, DVDCommandBlock* block); // cbForReadAsync

// Dolphin SDK vi.c
typedef void (*VIRetraceCallback)(u32 retraceCount);

typedef struct VITiming {
    /* 0x00 */ u8 equ;
    /* 0x02 */ u16 acv;
    /* 0x04 */ u16 prbOdd;
    /* 0x06 */ u16 prbEven;
    /* 0x08 */ u16 psbOdd;
    /* 0x0A */ u16 psbEven;
    /* 0x0C */ u8 bs1;
    /* 0x0D */ u8 bs2;
    /* 0x0E */ u8 bs3;
    /* 0x0F */ u8 bs4;
    /* 0x10 */ u16 be1;
    /* 0x12 */ u16 be2;
    /* 0x14 */ u16 be3;
    /* 0x16 */ u16 be4;
    /* 0x18 */ u16 nhlines;
    /* 0x1A */ u16 hlw;
    /* 0x1C */ u8 hsy;
    /* 0x1D */ u8 hcs;
    /* 0x1E */ u8 hce;
    /* 0x1F */ u8 hbe640;
    /* 0x20 */ u16 hbs640;
    /* 0x22 */ u8 hbeCCIR656;
    /* 0x24 */ u16 hbsCCIR656;
} VITiming; // size 0x26

typedef struct VIData {
    /* 0x00 */ char version[0x44];
    /* 0x44 */ VITiming timing[10];
} VIData;

typedef enum VITVMode {
    VI_TVMODE_NTSC_INT = 0,
    VI_TVMODE_NTSC_DS = 1,
    VI_TVMODE_NTSC_PROG = 2,
    VI_TVMODE_NTSC_3D = 3,
    VI_TVMODE_PAL_INT = 4,
    VI_TVMODE_PAL_DS = 5,
    VI_TVMODE_MPAL_INT = 8,
    VI_TVMODE_MPAL_DS = 9,
    VI_TVMODE_DEBUG_PAL_INT = 16,
    VI_TVMODE_DEBUG_PAL_DS = 17,
    VI_TVMODE_EURGB60_INT = 20,
    VI_TVMODE_EURGB60_DS = 21,
    VI_TVMODE_GCA_INT = 24,
    VI_TVMODE_GCA_PROG = 26
} VITVMode;

extern VIData lbl_804963E8;
extern VIRetraceCallback lbl_8053A57C;
extern void (*lbl_8053A550)(void);

// MetroTRK debugger, DDH (EXI2) communication
typedef struct CircleBuffer {
    /* 0x00 */ u8* readPtr;
    /* 0x04 */ u8* writePtr;
    /* 0x08 */ u8* start;
    /* 0x0C */ u32 size;
    /* 0x10 */ s32 bytesToRead;
    /* 0x14 */ u32 bytesToWrite;
    /* 0x18 */ u32 unk_0x18;
    /* 0x1C */ u32 unk_0x1C;
} CircleBuffer; // size 0x20

#define DDH_ERR_NOT_INITIALIZED -0x2711
#define DDH_ERR_ALREADY_INITIALIZED -0x2715
#define DDH_BUFFER_SIZE 0x800

extern BOOL lbl_8053A708;                    // gIsInitialized
extern u8 lbl_804B8638[DDH_BUFFER_SIZE];     // gRecvBuf
extern CircleBuffer lbl_804B8E38;            // gRecvCB

extern void MWTRACE(u8 level, const char* format, ...);
extern s32 fn_80066784(CircleBuffer* cb, void* data, u32 size);       // CircleBufferReadBytes
extern s32 fn_8006688C(CircleBuffer* cb, void* data, u32 size);       // CircleBufferWriteBytes
extern void fn_80066994(CircleBuffer* cb, void* buffer, u32 size);    // CircleBufferInitialize
extern s32 fn_800669E4(void* cb);                                     // CBGetBytesAvailableForRead
extern void fn_800705E0(void* inputPendingPtr, void* callback);       // EXI2_Init
extern s32 fn_800705E8(void);                                         // EXI2_Poll
extern s32 fn_800705F0(void* data, u32 size);                         // EXI2_ReadN
extern s32 fn_800705F8(const void* data, u32 size);                   // EXI2_WriteN

// MetroTRK debugger, GDEV communication
#define GDEV_BUFFER_SIZE 0x500

extern BOOL lbl_8053A710;                    // gIsInitialized
extern u8 lbl_804B8E58[GDEV_BUFFER_SIZE];    // gRecvBuf
extern CircleBuffer lbl_804B9358;            // gRecvCB

extern void fn_80070618(void);                         // DBClose
extern s32 fn_80070620(const void* data, u32 size);    // DBWrite
extern s32 fn_80070880(void* data, u32 size);          // DBRead
extern s32 fn_8007090C(void);                          // DBQueryData
extern void fn_800709FC(void* inputPendingPtr, void* callback); // DBInitComm

// MetroTRK debugger, GDEV communication
#define GDEV_BUFFER_SIZE 0x500

extern BOOL lbl_8053A710;                    // gIsInitialized
extern u8 lbl_804B8E58[GDEV_BUFFER_SIZE];    // gRecvBuf
extern CircleBuffer lbl_804B9358;            // gRecvCB

extern void fn_80066D88(void* section);                               // MWExitCriticalSection
extern void fn_80066DAC(void* section);                               // MWEnterCriticalSection
extern void fn_80066DDC(void* section);                               // MWInitializeCriticalSection
extern void fn_8007061C(void);                                        // DBClose
extern s32 fn_80070620(const void* data, u32 size);                   // DBWrite
extern s32 fn_80070880(void* data, u32 size);                         // DBRead
extern s32 fn_8007090C(void);                                         // DBQueryData
extern void fn_800709A8(void);                                        // DBInitInterrupts
extern void fn_800709FC(void* inputPendingPtr, void* callback);       // DBInitComm

static inline BOOL DVDConvertEntrynumToPath(s32 entrynum, char* path, u32 maxlen) {
    u32 loc = fn_80048560(entrynum, path, maxlen);

    if (loc == maxlen) {
        path[maxlen - 1] = '\0';
        return FALSE;
    }

    if (entryIsDir(entrynum)) {
        if (loc == maxlen - 1) {
            path[loc] = '\0';
            return FALSE;
        }
        path[loc++] = '/';
    }

    path[loc] = '\0';
    return TRUE;
}

static inline Cell* DLExtract(Cell* list, Cell* cell) {
    if (cell->next != NULL) {
        cell->next->prev = cell->prev;
    }
    if (cell->prev == NULL) {
        return cell->next;
    }
    cell->prev->next = cell->next;
    return list;
}

extern void* memcpy(void* dst, const void* src, u32 n);
s32 fn_80066784(CircleBuffer* cb, void* data, u32 size) {
    u32 bytesToEnd;

    if (size > cb->bytesToRead) {
        return -1;
    }

    fn_80066DAC(&cb->unk_0x18);
    bytesToEnd = cb->size - (cb->readPtr - cb->start);

    if (size < bytesToEnd) {
        memcpy(data, cb->readPtr, size);
        cb->readPtr += size;
    } else {
        memcpy(data, cb->readPtr, bytesToEnd);
        memcpy((u8*)data + bytesToEnd, cb->start, size - bytesToEnd);
        cb->readPtr = cb->start + size - bytesToEnd;
    }

    if (cb->size == cb->readPtr - cb->start) {
        cb->readPtr = cb->start;
    }

    cb->bytesToWrite += size;
    cb->bytesToRead -= size;
    fn_80066D88(&cb->unk_0x18);
    return 0;
}

s32 fn_8006688C(CircleBuffer* cb, void* data, u32 size) {
    u32 bytesToEnd;

    if (size > cb->bytesToWrite) {
        return -1;
    }

    fn_80066DAC(&cb->unk_0x18);
    bytesToEnd = cb->size - (cb->writePtr - cb->start);

    if (bytesToEnd >= size) {
        memcpy(cb->writePtr, data, size);
        cb->writePtr += size;
    } else {
        memcpy(cb->writePtr, data, bytesToEnd);
        memcpy(cb->start, (u8*)data + bytesToEnd, size - bytesToEnd);
        cb->writePtr = cb->start + size - bytesToEnd;
    }

    if (cb->size == cb->writePtr - cb->start) {
        cb->writePtr = cb->start;
    }

    cb->bytesToWrite -= size;
    cb->bytesToRead += size;
    fn_80066D88(&cb->unk_0x18);
    return 0;
}

void fn_80066994(CircleBuffer* cb, void* buffer, u32 size) {
    cb->start = buffer;
    cb->size = size;
    cb->readPtr = cb->start;
    cb->writePtr = cb->start;
    cb->bytesToRead = 0;
    cb->bytesToWrite = cb->size;
    fn_80066DDC(&cb->unk_0x18);
}

s32 fn_800669E4(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x10);
}

s32 gdev_cc_initinterrupts(void) {
    fn_800709A8();
    return 0;
}

// The circle buffer functions belong to another original file: drop dont_inline once this one is split.
#pragma dont_inline on
s32 gdev_cc_peek(void) {
    u8 buffer[GDEV_BUFFER_SIZE];
    s32 poll = fn_8007090C();

    if (poll <= 0) {
        return 0;
    }

    if (fn_80070880(buffer, poll) == 0) {
        fn_8006688C(&lbl_804B9358, buffer, poll);
    } else {
        return -0x2719;
    }

    return poll;
}
#pragma dont_inline reset

s32 gdev_cc_post_stop(void) {
    fn_8007061C();
    return 0;
}

s32 gdev_cc_pre_continue(void) {
    fn_80070618();
    return 0;
}

s32 gdev_cc_write(const u8* data, s32 size) {
    s32 written;
    s32 remaining = size;
    const u8* ptr = data;

    if (!lbl_8053A710) {
        MWTRACE(8, "cc not initialized\n");
        return DDH_ERR_NOT_INITIALIZED;
    }

    MWTRACE(8, "cc_write : Output data 0x%08x %ld bytes\n", data, size);

    while (remaining > 0) {
        MWTRACE(1, "cc_write sending %ld bytes\n", remaining);
        written = fn_80070620(ptr, remaining);
        if (written == 0) {
            break;
        }
        ptr += written;
        remaining -= written;
    }

    return 0;
}

#pragma use_lmw_stmw on
#pragma dont_inline on
s32 gdev_cc_read(void* data, u32 size) {
    u8 buffer[GDEV_BUFFER_SIZE];
    s32 originalSize;
    u32 result;
    s32 expectedSize;
    s32 poll;

    result = 0;
    if (!lbl_8053A710) {
        return DDH_ERR_NOT_INITIALIZED;
    }

    MWTRACE(1, "Expected packet size : 0x%08x (%ld)\n", size, size);
    originalSize = size;
    expectedSize = size;

    while ((u32)fn_800669E4(&lbl_804B9358) < expectedSize) {
        result = 0;
        poll = fn_8007090C();
        if (poll != 0) {
            result = fn_80070880(buffer, expectedSize);
            if (result == 0) {
                fn_8006688C(&lbl_804B9358, buffer, poll);
            }
        }
    }

    if (result == 0) {
        fn_80066784(&lbl_804B9358, data, originalSize);
    } else {
        MWTRACE(8, "cc_read : error reading bytes from EXI2 %ld\n", result);
    }

    return result;
}
#pragma dont_inline reset
#pragma use_lmw_stmw reset

s32 gdev_cc_close(void) {
    return 0;
}

s32 gdev_cc_open(void) {
    if (lbl_8053A710) {
        return DDH_ERR_ALREADY_INITIALIZED;
    }

    lbl_8053A710 = TRUE;
    return 0;
}

s32 gdev_cc_shutdown(void) {
    return 0;
}

#pragma dont_inline on
s32 gdev_cc_initialize(void* inputPendingPtr, void* callback) {
    MWTRACE(1, "CALLING EXI2_Init\n");
    fn_800709FC(inputPendingPtr, callback);
    MWTRACE(1, "DONE CALLING EXI2_Init\n");
    fn_80066994(&lbl_804B9358, lbl_804B8E58, GDEV_BUFFER_SIZE);
    return 0;
}
#pragma dont_inline reset
void MWTRACE(u8 level, const char* format, ...) {
}

void fn_80066D88(void* section) {
    OSRestoreInterrupts(*(BOOL*)section);
}

void fn_80066DAC(void* section) {
    *(BOOL*)section = OSDisableInterrupts();
}

// MWInitializeCriticalSection
void fn_80066DDC(void* section) {
}

void* __va_arg(struct __va_list_struct* list, int type) {
    char* addr;
    char* reg = &list->gpr;
    int g_reg = list->gpr;
    int maxsize = 8;
    int size = 4;
    int increment = 1;
    int even = 0;
    int fpr_offset = 0;
    int regsize = 4;

    if (type == 3) {
        reg = &list->fpr;
        g_reg = list->fpr;
        size = 8;
        fpr_offset = 32;
        regsize = 8;
    }

    if (type == 2) {
        size = 8;
        maxsize--;
        if (g_reg & 1) {
            even = 1;
        }
        increment = 2;
    }

    if (g_reg < maxsize) {
        g_reg += even;
        addr = list->reg_save_area + fpr_offset + (g_reg * regsize);
        *reg = g_reg + increment;
    } else {
        *reg = 8;
        addr = list->input_arg_area;
        addr = (char*)(((u32)addr + (size - 1)) & ~(size - 1));
        list->input_arg_area = addr + size;
    }

    if (type == 0) {
        addr = *(char**)addr;
    }

    return addr;
}

