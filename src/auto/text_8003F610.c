/* Functions from 0x8003F610 to 0x80066EA8, found by decomp-toolkit. */
#include "common.h"
#include "stdarg.h"

#define offsetof(type, member) ((u32) & (((type*)0)->member))

// Dolphin SDK vec.c
typedef struct Vec {
    f32 x, y, z;
} Vec;

extern void fn_8004704C(const Vec* src, Vec* unit);  // PSVECNormalize
extern f32 fn_800470D4(const Vec* a, const Vec* b);  // PSVECDotProduct

// Dolphin SDK OS.c
typedef u8 __OSException;
typedef struct OSContext OSContext;
typedef void (*__OSExceptionHandler)(__OSException exception, OSContext* context);

extern __OSExceptionHandler* OSExceptionTable_8053A3F4;

// Dolphin SDK OSContext.c
struct OSContext {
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
}; // size 0x2C8

#define __OSFPUContext (*(OSContext**)0x800000D8)

typedef struct DVDDriveInfo {
    /* 0x00 */ u16 revisionLevel;
    /* 0x02 */ u16 deviceCode;
    /* 0x04 */ u32 releaseDate;
    /* 0x08 */ u8 padding[24];
} DVDDriveInfo; // size 0x20

#define __OSDeviceCode (*(u16*)0x800030E6)

extern DVDDriveInfo DriveInfo_804B4D00;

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
extern BOOL DBVerbose;
extern void __DBExceptionDestination(void);
extern void OSDumpContext(OSContext* context);
extern void PPCHalt(void);

// Dolphin SDK OSCache.c
extern u32 PPCMfl2cr(void);
extern void PPCMtl2cr(u32 newL2cr);
extern void fn_800411C8(void* destAddr, void* srcAddr, u32 numBlocks); // LCStoreBlocks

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

typedef struct OSThreadLink {
    OSThread* next;
    OSThread* prev;
} OSThreadLink;

enum {
    OS_THREAD_STATE_READY = 1,
    OS_THREAD_STATE_RUNNING = 2,
    OS_THREAD_STATE_WAITING = 4,
    OS_THREAD_STATE_MORIBUND = 8
};

#define OS_THREAD_ATTR_DETACH 1

struct OSThread {
    /* 0x000 */ OSContext context;
    /* 0x2C8 */ u16 state;
    /* 0x2CA */ u16 attr;
    /* 0x2CC */ s32 suspend;
    /* 0x2D0 */ s32 priority;
    /* 0x2D4 */ s32 base;
    /* 0x2D8 */ void* val;
    /* 0x2DC */ OSThreadQueue* queue;
    /* 0x2E0 */ OSThreadLink link;
    /* 0x2E8 */ OSThreadQueue queueJoin;
    /* 0x2F0 */ OSMutex* mutex;
    /* 0x2F4 */ OSMutexQueue queueMutex;
    /* 0x2FC */ OSThread* linkActiveNext;
    /* 0x300 */ OSThread* linkActivePrev;
    /* 0x304 */ u8* stackBase;
    /* 0x308 */ u32* stackEnd;
    /* 0x30C */ s32 error;
    /* 0x310 */ void* specific[2];
}; // size 0x318

#define __OSCurrentThread (*(OSThread**)0x800000E4)
#define __OSActiveThreadQueue (*(OSThreadQueue*)0x800000DC)

#define OS_THREAD_STACK_MAGIC 0xDEADBABE
#define OS_PRIORITY_MIN 0
#define OS_PRIORITY_MAX 31

typedef void (*OSSwitchThreadCallback)(OSThread* from, OSThread* to);

// OSThread.c's .bss, addressed from its first symbol
typedef struct OSThreadBss {
    /* 0x000 */ OSThreadQueue RunQueue[32];
    /* 0x100 */ OSThread IdleThread;
    /* 0x418 */ OSThread DefaultThread;
    /* 0x730 */ OSContext IdleContext;
} OSThreadBss;

extern volatile u32 RunQueueBits_8053A488;
extern volatile BOOL RunQueueHint_8053A48C;
extern OSThreadBss RunQueue_804B4E18;
extern OSSwitchThreadCallback SwitchThreadCallback_80539C20;
extern u8 _stack_addr[];
extern u8 _stack_end[];

static inline void SetRun(OSThread* thread) {
    OSThread* prev;

    thread->queue = &RunQueue_804B4E18.RunQueue[thread->priority];
    prev = thread->queue->tail;
    if (prev == NULL) {
        thread->queue->head = thread;
    } else {
        prev->link.next = thread;
    }
    thread->link.prev = prev;
    thread->link.next = NULL;
    thread->queue->tail = thread;
    RunQueueBits_8053A488 |= 1 << (31 - thread->priority);
    RunQueueHint_8053A48C = TRUE;
}

extern OSThread* fn_80045378(OSThread* thread, s32 priority); // SetEffectivePriority
extern OSThread* SelectThread(BOOL yield);

extern u32 fn_800419AC(void); // OSGetStackPointer

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern s32 OSDisableScheduler(void);
extern s32 OSEnableScheduler(void);
extern BOOL OSEnableInterrupts(void);
extern s32 Reschedule_8053A490;
extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);
extern u32 fn_80041854(OSContext* context);    // OSSaveContext

// OSClearContext, as inlined in OSContext.c
static inline void ClearContext(OSContext* context) {
    context->mode = 0;
    context->state = 0;
    if (context == __OSFPUContext) {
        __OSFPUContext = NULL;
    }
}

extern void OSLoadContext(OSContext* context);
extern void OSInitThreadQueue(OSThreadQueue* queue);
extern void OSClearStack(u8 val);
extern void fn_80043568(OSMutex* mutex);       // OSLockMutex
extern OSThread* fn_80045214(void);            // OSGetCurrentThread
extern s32 fn_8004533C(OSThread* thread);      // __OSGetEffectivePriority
extern void fn_80045538(OSThread* thread, s32 priority); // __OSPromoteThread
extern void fn_8004613C(OSThreadQueue* queue); // OSSleepThread
extern void fn_80046228(OSThreadQueue* queue); // OSWakeupThread

// Dolphin SDK OSMessage.c
typedef void* OSMessage;

typedef struct OSMessageQueue {
    /* 0x00 */ OSThreadQueue queueSend;
    /* 0x08 */ OSThreadQueue queueReceive;
    /* 0x10 */ OSMessage* msgArray;
    /* 0x14 */ s32 msgCount;
    /* 0x18 */ s32 firstIndex;
    /* 0x1C */ s32 usedCount;
} OSMessageQueue; // size 0x20

#define OS_MESSAGE_BLOCK 1

// Dolphin SDK OSLink.c
typedef struct OSModuleInfo OSModuleInfo;

typedef struct OSModuleQueue {
    /* 0x0 */ OSModuleInfo* head;
    /* 0x4 */ OSModuleInfo* tail;
} OSModuleQueue; // size 0x8

OSModuleQueue __OSModuleInfoList : 0x800030C8;
const void* __OSStringTable : 0x800030D0;

// Dolphin SDK OSMemory.c
typedef u16 OSError;
typedef void (*OSErrorHandler)(OSError error, OSContext* context, ...);

#define OS_ERROR_PROTECTION 15
#define OS_ERROR_FPE 16

extern OSErrorHandler __OSErrorTable[];

// Dolphin SDK OSThread.c (OSCreateThread)
#define OS_CONTEXT_STATE_FPSAVED 1
#define OS_CONTEXT_STATE_EXC 2
#define MSR_FE0 0x0800
#define MSR_FE1 0x0100
#define FPSCR_ENABLE_BITS 0xF8
#define FPSCR_NI 0x04

// Dolphin SDK OSError.c
#define MSR_FP 0x2000 // floating-point available
#define FPSCR_EXCEPTION_BITS 0x9FFA0700 // FX, OX, UX, ZX, XX, every VX cause and FI

#define MSR_RI 0x0002 // recoverable exception
#define SRR1_PROGRAM_FPE 0x00100000 // program exception raised by a floating-point exception

extern volatile s16 __OSLastInterrupt;
extern volatile u32 __OSLastInterruptSrr0;
extern volatile s64 __OSLastInterruptTime;
extern void OSSaveFPUContext(OSContext* context);

extern u32 lbl_80539C10; // __OSFpscrEnableBits
extern void fn_800419D8(OSContext* context, u32 pc, u32 newsp); // OSInitContext
extern void fn_80045A04(void* val); // OSExitThread
extern void __OSUnhandledException(__OSException exception, OSContext* context, u32 dsisr, u32 dar);

// Dolphin SDK OSReboot.c
extern BOOL lbl_8053A450; // Prepared

// Dolphin SDK OSReset.c
typedef BOOL (*OSResetFunction)(BOOL final);
typedef struct OSResetFunctionInfo OSResetFunctionInfo;

struct OSResetFunctionInfo {
    /* 0x00 */ OSResetFunction func;
    /* 0x04 */ u32 priority;
    /* 0x08 */ OSResetFunctionInfo* next;
    /* 0x0C */ OSResetFunctionInfo* prev;
}; // size 0x10

typedef struct OSResetFunctionQueue {
    /* 0x00 */ OSResetFunctionInfo* head;
    /* 0x04 */ OSResetFunctionInfo* tail;
} OSResetFunctionQueue; // size 0x08

extern OSResetFunctionQueue ResetFunctionQueue_8053A458;

#define ENQUEUE_INFO(info, queue)                      \
    do {                                               \
        OSResetFunctionInfo* __prev = (queue)->tail;   \
        if (__prev == NULL) {                          \
            (queue)->head = (info);                    \
        } else {                                       \
            __prev->next = (info);                     \
        }                                              \
        (info)->prev = __prev;                         \
        (info)->next = NULL;                           \
        (queue)->tail = (info);                        \
    } while (0)

#define ENQUEUE_INFO_PRIO(info, queue)                               \
    do {                                                             \
        OSResetFunctionInfo* __prev;                                 \
        OSResetFunctionInfo* __next;                                 \
        for (__next = (queue)->head;                                 \
             __next != NULL && __next->priority <= (info)->priority; \
             __next = __next->next) {                                \
        }                                                            \
        if (__next == NULL) {                                        \
            ENQUEUE_INFO(info, queue);                               \
        } else {                                                     \
            (info)->next = __next;                                   \
            __prev = __next->prev;                                   \
            __next->prev = (info);                                   \
            (info)->prev = __prev;                                   \
            if (__prev == NULL) {                                    \
                (queue)->head = (info);                              \
            } else {                                                 \
                __prev->next = (info);                               \
            }                                                        \
        }                                                            \
    } while (0)

// Dolphin SDK OSResetSW.c
typedef void (*OSResetCallback)(void);

#define OS_INTERRUPTMASK_PI_RSW 0x200
#define OS_RESETCODE_RESTART 0x80000000

volatile u32 __PIRegs[12] : 0xCC003000;

extern OSResetCallback lbl_8053A468; // ResetCallback
extern BOOL lbl_8053A46C;            // Down
extern BOOL lbl_8053A470;            // LastState
extern s64 lbl_8053A478;             // HoldUp
extern s64 lbl_8053A480;             // HoldDown
extern s64 __OSStartTime;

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
extern BOOL lbl_8053A51C; // AutoFinishing
extern void (*lbl_80539C48)(DVDCommandBlock* block, DVDLowCallback callback); // checkOptionalCommand
extern void fn_80049F64(u32 intType); // cbForStateBusy
extern BOOL fn_80047D10(DVDDriveInfo* info, DVDLowCallback callback); // DVDLowInquiry
extern BOOL fn_80047DAC(u32 subcmd, u32 length, u32 offset, DVDLowCallback callback); // DVDLowAudioStream
extern BOOL fn_80047E44(u32 subcmd, DVDLowCallback callback); // DVDLowRequestAudioStatus

// Dolphin SDK dvdlow.c
extern BOOL WaitingCoverClose_8053A4BC;
extern BOOL lbl_8053A4C0; // Breaking
extern volatile u32 WorkAroundType_8053A4C4;
extern u32 WorkAroundSeekLocation_8053A4C8;

// Dolphin SDK dvderror.c
typedef struct OSSramEx {
    /* 0x00 */ u8 flashID[2][12];
    /* 0x18 */ u32 wirelessKeyboardID;
    /* 0x1C */ u16 wirelessPadID[4];
    /* 0x24 */ u8 dvdErrorCode;
    /* 0x25 */ u8 padding0;
    /* 0x26 */ u8 flashIDCheckSum[2];
    /* 0x28 */ u16 gbs;
    /* 0x2A */ u8 padding1[2];
} OSSramEx; // size 0x2C

// Dolphin SDK OSRtc.c
typedef struct OSSram {
    /* 0x00 */ u16 checkSum;
    /* 0x02 */ u16 checkSumInv;
    /* 0x04 */ u32 ead0;
    /* 0x08 */ u32 ead1;
    /* 0x0C */ u32 counterBias;
    /* 0x10 */ s8 displayOffsetH;
    /* 0x11 */ u8 ntd;
    /* 0x12 */ u8 language;
    /* 0x13 */ u8 flags;
} OSSram; // size 0x14

typedef struct SramControlBlock {
    /* 0x00 */ u8 sram[0x40];
    /* 0x40 */ u32 offset;
    /* 0x44 */ BOOL enabled;
    /* 0x48 */ BOOL locked;
    /* 0x4C */ BOOL sync;
} SramControlBlock;

extern SramControlBlock Scb_804B4DC0;
extern BOOL fn_80044800(BOOL commit, u32 offset); // UnlockSram
extern BOOL fn_800444F4(void* buffer, u32 offset, u32 size); // WriteSram

static inline void* LockSram(u32 offset) {
    BOOL enabled = OSDisableInterrupts();

    if (Scb_804B4DC0.locked) {
        OSRestoreInterrupts(enabled);
        return NULL;
    }

    Scb_804B4DC0.enabled = enabled;
    Scb_804B4DC0.locked = TRUE;
    return Scb_804B4DC0.sram + offset;
}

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
extern void DVDLowReset(void);
extern volatile BOOL ResetRequired_8053A540;
extern volatile u32 ResumeFromHere_8053A530;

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
extern void (*lbl_8053A54C)(); // LastState (some states take the command block, some nothing)
extern volatile u32 CurrCommand_8053A524;
extern void* memcpy(void* dst, const void* src, u32 n);
extern int fn_8006AEE4(const void* s1, const void* s2, u32 n); // memcmp
extern void DCInvalidateRange(void* addr, u32 length);
extern void DCFlushRange(void* addr, u32 length);
extern BOOL fn_8004B474(const DVDDiskID* id1, const DVDDiskID* id2); // DVDCompareDiskID
extern BOOL DVDLowStopMotor(DVDLowCallback callback);
extern BOOL DVDLowWaitCoverClose(DVDLowCallback callback);
extern volatile u32 CancelLastError_8053A534;
extern BOOL __DVDCheckWaitingQueue(void);
extern DVDCommandBlock* __DVDPopWaitingQueue(void);
extern void cbForStateMotorStopped(u32 intType);
extern BOOL fn_80047ED0(BOOL enable, u32 size, DVDLowCallback callback); // DVDLowAudioBufferConfig
extern void fn_80049350(DVDCommandBlock* block); // stateCheckID3
extern void fn_80049384(DVDCommandBlock* block); // stateCheckID2a
extern void fn_8004942C(DVDCommandBlock* block); // stateCheckID2
extern void fn_80049464(u32 intType);            // cbForStateCheckID1
extern void fn_80049578(u32 intType);            // cbForStateCheckID2
extern void fn_8004965C(u32 intType);            // cbForStateCheckID3
extern OSThreadQueue __DVDThreadQueue;
extern volatile BOOL PauseFlag_8053A514;
extern volatile BOOL PausingFlag_8053A518;
extern BOOL fn_8004AB44(DVDCommandBlock* block, DVDCBCallback callback); // DVDCancelAsync
extern void fn_8004AE6C(s32 result, DVDCommandBlock* block); // cbForCancelSync
extern DVDBB2 BB2_804B58E0;

extern void OSRegisterVersion(const char* id);
extern void OSReport(const char* msg, ...);
extern void fn_80041FB4(const char* file, int line, const char* msg, ...); // OSPanic
extern __OSInterruptHandler* InterruptHandlerTable_8053A430;
extern void ExternalInterruptHandler(__OSException exception, OSContext* context);
extern __OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, __OSInterruptHandler handler);
extern u32 __OSMaskInterrupts(u32 mask);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern u32 fn_80042728(u32 mask, u32 current); // SetInterruptMask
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

extern OSBootInfo* BootInfo_8053A4E8;
extern FSTEntry* FstStart_8053A4EC;
extern char* FstStringStart_8053A4F0;
extern u32 MaxEntryNum_8053A4F4;
extern u32 lbl_8053A4F8; // currentDirectory

extern u32 __DVDLongFileNameFlag;
extern int fn_8006A36C(int c); // tolower

static inline BOOL isSame(const char* path, const char* string) {
    while (*string != '\0') {
        if (fn_8006A36C(*path++) != fn_8006A36C(*string++)) {
            return FALSE;
        }
    }

    if ((*path == '/') || (*path == '\0')) {
        return TRUE;
    }

    return FALSE;
}

extern s32 fn_8004810C(const char* path);          // DVDConvertPathToEntrynum
extern BOOL fn_800486C0(char* path, u32 maxlen);   // DVDGetCurrentDir
extern s32 fn_8004ADC0(DVDCommandBlock* block);    // DVDCancel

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

typedef struct VIPositionInfo {
    /* 0x00 */ u16 DispPosX;
    /* 0x02 */ u16 DispPosY;
    /* 0x04 */ u16 DispSizeX;
    /* 0x06 */ u16 DispSizeY;
    /* 0x08 */ u16 AdjustedDispPosX;
    /* 0x0A */ u16 AdjustedDispPosY;
    /* 0x0C */ u16 AdjustedDispSizeY;
    /* 0x0E */ u16 AdjustedPanPosY;
    /* 0x10 */ u16 AdjustedPanSizeY;
    /* 0x12 */ u16 FBSizeX;
    /* 0x14 */ u16 FBSizeY;
    /* 0x16 */ u16 PanPosX;
    /* 0x18 */ u16 PanPosY;
    /* 0x1A */ u16 PanSizeX;
    /* 0x1C */ u16 PanSizeY;
    /* 0x20 */ u32 FBMode;
    /* 0x24 */ u32 nonInter;
    /* 0x28 */ u32 tv;
    /* 0x2C */ u8 wordPerLine;
    /* 0x2D */ u8 std;
    /* 0x2E */ u8 wpl;
    /* 0x30 */ u32 bufAddr;
    /* 0x34 */ u32 tfbb;
    /* 0x38 */ u32 bfbb;
    /* 0x3C */ u8 xof;
    /* 0x40 */ BOOL black;
    /* 0x44 */ BOOL threeD;
    /* 0x48 */ u32 rbufAddr;
    /* 0x4C */ u32 rtfbb;
    /* 0x50 */ u32 rbfbb;
    /* 0x54 */ VITiming* timing;
} VIPositionInfo; // size 0x58

// vi.c's .bss
typedef struct VIBss {
    /* 0x00 */ volatile u16 regs[59];
    /* 0x78 */ volatile u16 shdwRegs[59] __attribute__((aligned(8)));
    /* 0xF0 */ VIPositionInfo HorVer __attribute__((aligned(8)));
} VIBss;

volatile u16 __DSPRegs[32] : 0xCC005000;
volatile u16 __VIRegs[59] : 0xCC002000;
volatile u32 __DIRegs[16] : 0xCC006000;
volatile u32 __AIRegs[8] : 0xCC006C00;
volatile u16 __MEMRegs[64] : 0xCC004000;
volatile u32 __EXIRegs[16] : 0xCC006800;

// Dolphin SDK OSInterrupt.c
#define OS_INTERRUPTMASK(interrupt) (0x80000000 >> (interrupt))

#define OS_INTERRUPTMASK_MEM_0 OS_INTERRUPTMASK(0)
#define OS_INTERRUPTMASK_MEM_1 OS_INTERRUPTMASK(1)
#define OS_INTERRUPTMASK_MEM_2 OS_INTERRUPTMASK(2)
#define OS_INTERRUPTMASK_MEM_3 OS_INTERRUPTMASK(3)
#define OS_INTERRUPTMASK_MEM_ADDRESS OS_INTERRUPTMASK(4)
#define OS_INTERRUPTMASK_MEM 0xF8000000
#define OS_INTERRUPTMASK_DSP_AI OS_INTERRUPTMASK(5)
#define OS_INTERRUPTMASK_DSP_ARAM OS_INTERRUPTMASK(6)
#define OS_INTERRUPTMASK_DSP_DSP OS_INTERRUPTMASK(7)
#define OS_INTERRUPTMASK_DSP 0x07000000
#define OS_INTERRUPTMASK_AI_AI OS_INTERRUPTMASK(8)
#define OS_INTERRUPTMASK_AI OS_INTERRUPTMASK_AI_AI
#define OS_INTERRUPTMASK_EXI_0_EXI OS_INTERRUPTMASK(9)
#define OS_INTERRUPTMASK_EXI_0_TC OS_INTERRUPTMASK(10)
#define OS_INTERRUPTMASK_EXI_0_EXT OS_INTERRUPTMASK(11)
#define OS_INTERRUPTMASK_EXI_0 0x00700000
#define OS_INTERRUPTMASK_EXI_1_EXI OS_INTERRUPTMASK(12)
#define OS_INTERRUPTMASK_EXI_1_TC OS_INTERRUPTMASK(13)
#define OS_INTERRUPTMASK_EXI_1_EXT OS_INTERRUPTMASK(14)
#define OS_INTERRUPTMASK_EXI_1 0x000E0000
#define OS_INTERRUPTMASK_EXI_2_EXI OS_INTERRUPTMASK(15)
#define OS_INTERRUPTMASK_EXI_2_TC OS_INTERRUPTMASK(16)
#define OS_INTERRUPTMASK_EXI_2 0x00018000
#define OS_INTERRUPTMASK_PI_CP OS_INTERRUPTMASK(17)
#define OS_INTERRUPTMASK_PI_PE_TOKEN OS_INTERRUPTMASK(18)
#define OS_INTERRUPTMASK_PI_PE_FINISH OS_INTERRUPTMASK(19)
#define OS_INTERRUPTMASK_PI_SI OS_INTERRUPTMASK(20)
#define OS_INTERRUPTMASK_PI_DI OS_INTERRUPTMASK(21)
#define OS_INTERRUPTMASK_PI_ERROR OS_INTERRUPTMASK(23)
#define OS_INTERRUPTMASK_PI_VI OS_INTERRUPTMASK(24)
#define OS_INTERRUPTMASK_PI_DEBUG OS_INTERRUPTMASK(25)
#define OS_INTERRUPTMASK_PI_HSP OS_INTERRUPTMASK(26)
#define OS_INTERRUPTMASK_PI 0x00007FE0

extern u32 lbl_80495FA8[]; // InterruptPrioTable

// Dolphin SDK ai.c
#define AI_STREAM_START 1

extern void fn_8004F5F0(u32 state);  // AISetStreamPlayState
extern u32 fn_8004F6C8(void);        // AIGetStreamPlayState
extern u32 fn_8004F7B8(void);        // AIGetDSPSampleRate
extern u32 fn_8004F8A0(void);        // AIGetStreamSampleRate
extern void fn_8004F8B0(u8 volume);  // AISetStreamVolLeft
extern u8 fn_8004F8CC(void);         // AIGetStreamVolLeft
extern void fn_8004F8DC(u8 volume);  // AISetStreamVolRight
extern u8 fn_8004F8F8(void);         // AIGetStreamVolRight
extern void fn_8004FBF4(void);       // __AI_SRC_INIT
extern void (*lbl_8053A5F8)(u32 count); // __AIS_Callback
extern void (*lbl_8053A5FC)(void);      // __AID_Callback
extern u8* lbl_8053A600;                // __CallbackStack
extern BOOL lbl_8053A608;               // __AI_init_flag
extern BOOL lbl_8053A60C;               // __AID_Active
extern s64 lbl_8053A610;                // bound_32KHz
extern s64 lbl_8053A618;                // bound_48KHz
extern s64 lbl_8053A620;                // min_wait
extern s64 lbl_8053A628;                // max_wait
extern s64 lbl_8053A630;                // buffer
extern const char* lbl_80539C98;        // __AIVersion
extern void fn_8004FA74(s16 interrupt, OSContext* context); // __AISHandler
extern void fn_8004FAF0(s16 interrupt, OSContext* context); // __AIDHandler
extern void fn_8004FB9C(void (*callback)(void)); // __AICallbackStackSwitch

// ARAM library (names after the Dolphin SDK's ar.c)
extern void fn_8005007C(s16 interrupt, OSContext* context); // __ARHandler
extern const char* lbl_80539CA0;     // __ARVersion
extern void (*lbl_8053A638)(void);   // __AR_Callback
extern u32 lbl_8053A648;             // __AR_StackPointer
extern u32 lbl_8053A64C;             // __AR_FreeBlocks
extern u32* lbl_8053A650;            // __AR_BlockLength
extern BOOL lbl_8053A654;            // __AR_init_flag
extern void fn_80050124(void);       // __ARChecksize

#define VI_VERT_COUNT 22
#define VI_HORIZ_COUNT 23
#define VI_CLOCK_SEL 54

#define VI_BITMASK(index) (1ULL << (63 - (index)))

extern VIData lbl_804963E8;
extern VIBss lbl_804B5A08;
extern VIPositionInfo lbl_804B5AF8; // HorVer
extern VITiming* lbl_8053A5B0; // CurrTiming
extern u32 lbl_8053A5C0; // FBSet
extern volatile u32 lbl_8053A570; // flushFlag
extern volatile u32 lbl_8053A590; // changeMode
extern volatile u64 lbl_8053A598; // changed
extern volatile u32 lbl_8053A5A0; // shdwChangeMode
extern volatile u64 lbl_8053A5A8; // shdwChanged
extern void fn_8004C27C(VIPositionInfo* hv, u32* tfbb, u32* bfbb, u32* rtfbb, u32* rbfbb); // setFbbRegs
extern void fn_8004C550(u16 dispPosY, u16 dispSizeY, u8 equ, u16 acv, u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven, BOOL black); // setVerticalRegs
extern VIRetraceCallback lbl_8053A57C; // PreCB
extern VIRetraceCallback lbl_8053A580; // PostCB
extern void (*lbl_8053A584)(s16 x, s16 y); // PositionCallback
extern u32 fn_8004D184(void);              // getCurrentFieldEvenOdd
extern void fn_8004D5E0(s16* x, s16* y);   // __VIGetCurrentPosition
extern void fn_80075508(void);             // SIRefreshSamplingRate
extern void (*lbl_8053A550)(void);

static inline s32 cntlzd(u64 bit) {
    u32 hi = (u32)(bit >> 32);
    u32 lo = (u32)(bit & 0xFFFFFFFF);
    s32 value = __cntlzw(hi);

    if (value < 32) {
        return value;
    }
    return 32 + __cntlzw(lo);
}

typedef enum {
    VI_XFBMODE_SF = 0,
    VI_XFBMODE_DF = 1
} VIXFBMode;

static inline void calcFbbs(u32 bufAddr, u16 panPosX, u16 panPosY, u8 wordPerLine, VIXFBMode xfbMode, u16 dispPosY, u32* tfbb, u32* bfbb) {
    u32 bytesPerLine;
    u32 xoffInWords;
    u32 tmp;

    xoffInWords = (u32)panPosX / 16;
    bytesPerLine = (u32)wordPerLine * 32;

    *tfbb = bufAddr + xoffInWords * 32 + bytesPerLine * panPosY;
    *bfbb = (xfbMode == VI_XFBMODE_SF) ? *tfbb : (*tfbb + bytesPerLine);

    if (dispPosY % 2 == 1) {
        tmp = *tfbb;
        *tfbb = *bfbb;
        *bfbb = tmp;
    }

    *tfbb &= 0x3FFFFFFF;
    *bfbb &= 0x3FFFFFFF;
}

static inline BOOL VISetRegs(void) {
    extern u32 CurrTvMode_8053A5B4;
    extern s32 lbl_8053A5B8; // NextBufAddr
    extern s32 lbl_8053A5BC; // CurrBufAddr
    VIBss* vi = &lbl_804B5A08;
    s32 regIndex;

    if (!(lbl_8053A5A0 == 1 && fn_8004D184() == 0)) {
        while (lbl_8053A5A8) {
            regIndex = cntlzd(lbl_8053A5A8);
            __VIRegs[regIndex] = vi->shdwRegs[regIndex];
            lbl_8053A5A8 &= ~VI_BITMASK(regIndex);
        }

        lbl_8053A5A0 = 0;
        lbl_8053A5B0 = vi->HorVer.timing;
        CurrTvMode_8053A5B4 = vi->HorVer.tv;
        lbl_8053A5BC = lbl_8053A5B8;
        return TRUE;
    }
    return FALSE;
}

// Dolphin SDK card library
typedef void (*CARDCallback)(s32 chan, s32 result);

#define CARD_MAX_MOUNT_STEP 7

#define CARD_RESULT_UNLOCKED 1
#define CARD_RESULT_READY 0
#define CARD_RESULT_BUSY -1
#define CARD_RESULT_NOCARD -3
#define CARD_RESULT_NOFILE -4
#define CARD_RESULT_BROKEN -6
#define CARD_RESULT_INSSPACE -9

typedef struct OSAlarm OSAlarm;

struct OSAlarm {
    /* 0x00 */ void (*handler)(OSAlarm* alarm, OSContext* context);
    /* 0x04 */ u32 tag;
    /* 0x08 */ s64 fire;
    /* 0x10 */ OSAlarm* prev;
    /* 0x14 */ OSAlarm* next;
    /* 0x18 */ s64 period;
    /* 0x20 */ s64 start;
}; // size 0x28

// Dolphin SDK OSAlarm.c
typedef struct OSAlarmQueue {
    /* 0x00 */ OSAlarm* head;
    /* 0x04 */ OSAlarm* tail;
} OSAlarmQueue; // size 0x8

#define OS_EXCEPTION_DECREMENTER 8

extern OSAlarmQueue AlarmQueue_8053A410;
extern OSResetFunctionInfo ResetFunctionInfo_804957F0;
extern void DecrementerExceptionHandler(__OSException exception, OSContext* context);

extern volatile u32 lbl_8053A56C;        // retraceCount (vi.c)
extern OSThreadQueue lbl_8053A574;       // retraceQueue (vi.c)
extern OSAlarm lbl_804B5950;             // dvd.c alarm, checked by fn_8004B0AC
extern BOOL fn_8004809C(OSAlarm* alarm); // __DVDLowTestAlarm
extern void OSCreateAlarm(OSAlarm* alarm);
extern void OSSetAlarm(OSAlarm* alarm, s64 tick, void (*handler)(OSAlarm* alarm, OSContext* context));

#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSMillisecondsToTicks(msec) ((msec) * (OS_TIMER_CLOCK / 1000))

// dvd.c, disc ID check
extern DVDDiskID lbl_804B5900;                                       // CurrDiskID
extern BOOL fn_80047B54(DVDDiskID* diskID, DVDLowCallback callback); // DVDLowReadDiskID
extern void fn_80049868(DVDCommandBlock* block);                     // stateCheckID
extern void fn_80049898(u32 intType);                                // cbForStateCheckID1a
extern OSAlarm AlarmForTimeout_804B5878; // dvdlow.c
extern OSAlarm lbl_804B58A0;             // AlarmForWA (dvdlow.c)
extern volatile BOOL StopAtNextInt_8053A4A0;
extern DVDLowCallback Callback_8053A4A8;
extern volatile s64 LastResetEnd_8053A4B0;
extern volatile BOOL ResetOccurred_8053A4B8;
extern volatile u32 lbl_8053A4A4;  // LastLength
extern volatile s64 lbl_8053A4D8;  // LastReadIssued
extern volatile BOOL lbl_8053A4E0; // LastCommandWasRead
extern s64 __OSGetSystemTime(void);
extern void AlarmHandlerForTimeout(OSAlarm* alarm, OSContext* context);
#define OSSecondsToTicks(sec) ((sec) * OS_TIMER_CLOCK)

static inline void SetTimeoutAlarm(s64 timeout) {
    OSCreateAlarm(&AlarmForTimeout_804B5878);
    OSSetAlarm(&AlarmForTimeout_804B5878, timeout, AlarmHandlerForTimeout);
}
#define OSMicrosecondsToTicks(usec) (((usec) * (OS_TIMER_CLOCK / 125000)) / 8)
#define OSNanosecondsToTicks(nsec) (((nsec) * (OS_TIMER_CLOCK / 125000)) / 8000)

typedef struct DVDLowCommand {
    /* 0x00 */ s32 cmd;
    /* 0x04 */ void* addr;
    /* 0x08 */ u32 length;
    /* 0x0C */ u32 offset;
    /* 0x10 */ DVDLowCallback callback;
} DVDLowCommand; // size 0x14

extern DVDLowCommand CommandList_804B5810[3];
extern volatile u32 NextCommandNumber_8053A4E4;
extern BOOL fn_80047A94(u32 offset, DVDLowCallback callback); // DVDLowSeek
extern void fn_8004766C(void* addr, u32 length, u32 offset, DVDLowCallback callback); // Read
extern void __DVDLowSetWAType(u32 type, u32 location);

typedef struct DVDBuffer {
    /* 0x0 */ void* addr;
    /* 0x4 */ u32 length;
    /* 0x8 */ u32 offset;
} DVDBuffer; // size 0xC

extern OSAlarm lbl_804B5850;         // AlarmForWA
extern DVDBuffer lbl_804B58C8;       // Prev
extern DVDBuffer lbl_804B58D4;       // Curr
extern volatile s64 lbl_8053A4D0;    // LastReadFinished
extern BOOL lbl_80539C30;            // FirstRead
extern DVDDiskID* fn_8004AE90(void); // DVDGetCurrentDiskID
extern void fn_80047578(void);       // AlarmHandler
extern void fn_8004777C(void* addr, u32 length, u32 offset, DVDLowCallback callback); // SeekTwiceBeforeRead

static inline BOOL AudioBufferOn(void) {
    return fn_8004AE90()->streaming ? TRUE : FALSE;
}

/* Whether the drive has the block of cur in its cache after reading prev */
static inline BOOL HitCache(DVDBuffer* cur, DVDBuffer* prev) {
    u32 blockNumOfPrevEnd = (prev->offset + prev->length - 1) >> 15;
    u32 blockNumOfCurStart = cur->offset >> 15;
    u32 cacheBlocks = AudioBufferOn() ? 5 : 15;

    if (blockNumOfCurStart > blockNumOfPrevEnd - 2 || blockNumOfCurStart < blockNumOfPrevEnd + cacheBlocks + 3) {
        return TRUE;
    }
    return FALSE;
}

static inline void DoJustRead(void* addr, u32 length, u32 offset, DVDLowCallback callback) {
    CommandList_804B5810[0].cmd = -1;
    NextCommandNumber_8053A4E4 = 0;
    fn_8004766C(addr, length, offset, callback);
}

static inline void WaitBeforeRead(void* addr, u32 length, u32 offset, DVDLowCallback callback, s64 timeout) {
    CommandList_804B5810[0].cmd = 1;
    CommandList_804B5810[0].addr = addr;
    CommandList_804B5810[0].length = length;
    CommandList_804B5810[0].offset = offset;
    CommandList_804B5810[0].callback = callback;
    CommandList_804B5810[1].cmd = -1;
    NextCommandNumber_8053A4E4 = 0;
    OSCreateAlarm(&lbl_804B5850);
    OSSetAlarm(&lbl_804B5850, timeout, (void (*)(OSAlarm*, OSContext*))fn_80047578);
}

// dvdlow.c's .bss, addressed from its first symbol
typedef struct DVDLowBss {
    /* 0x00 */ DVDLowCommand CommandList[3];
    /* 0x40 */ OSAlarm AlarmForWA;
    /* 0x68 */ OSAlarm AlarmForTimeout;
    /* 0x90 */ OSAlarm AlarmForReset;
    /* 0xB8 */ DVDBuffer Prev;
    /* 0xC4 */ DVDBuffer Curr;
} DVDLowBss; // size 0xD0

#define DVDLOW_BSS ((DVDLowBss*)CommandList_804B5810)

extern DVDLowCallback lbl_8053A4AC; // ResetCoverCallback

/* Starts the next queued command, if there is one */
static inline BOOL ProcessNextCommand(void) {
    s32 n = NextCommandNumber_8053A4E4;

    if (CommandList_804B5810[n].cmd == 1) {
        ++NextCommandNumber_8053A4E4;
        fn_8004766C(CommandList_804B5810[n].addr, CommandList_804B5810[n].length, CommandList_804B5810[n].offset,
                    CommandList_804B5810[n].callback);
        return TRUE;
    } else if (CommandList_804B5810[n].cmd == 2) {
        ++NextCommandNumber_8053A4E4;
        fn_80047A94(CommandList_804B5810[n].offset, CommandList_804B5810[n].callback);
        return TRUE;
    }
    return FALSE;
}

extern void OSInitAlarm(void);
extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);
extern void fn_800490F0(void);           // stateGoToRetry
extern void fn_80049058(u32 intType);    // cbForUnrecoveredErrorRetry

typedef struct CARDFileInfo {
    /* 0x00 */ s32 chan;
    /* 0x04 */ s32 fileNo;
    /* 0x08 */ s32 offset;
    /* 0x0C */ s32 length;
    /* 0x10 */ u16 iBlock;
} CARDFileInfo; // size 0x14

typedef struct CARDControl {
    /* 0x000 */ BOOL attached;
    /* 0x004 */ s32 result;
    /* 0x008 */ u16 size;
    /* 0x00A */ u16 pageSize;
    /* 0x00C */ s32 sectorSize;
    /* 0x010 */ u16 cBlock;
    /* 0x012 */ u8 unk_0x12[0x2];
    /* 0x014 */ s32 latency;
    /* 0x018 */ u8 unk_0x18[0xC];
    /* 0x024 */ s32 mountStep;
    /* 0x028 */ s32 formatStep;
    /* 0x02C */ u32 scramble;
    /* 0x030 */ u8 task[0x50]; // DSPTaskInfo
    /* 0x080 */ void* workArea;
    /* 0x084 */ struct CARDDir* currentDir;
    /* 0x088 */ u16* currentFat;
    /* 0x08C */ OSThreadQueue threadQueue;
    /* 0x094 */ u8 cmd[9];
    /* 0x0A0 */ s32 cmdlen;
    /* 0x0A4 */ volatile u32 mode;
    /* 0x0A8 */ s32 retry;
    /* 0x0AC */ s32 repeat;
    /* 0x0B0 */ u32 addr;
    /* 0x0B4 */ void* buffer;
    /* 0x0B8 */ s32 xferred;
    /* 0x0BC */ u16 freeNo;
    /* 0x0BE */ u16 startBlock;
    /* 0x0C0 */ CARDFileInfo* fileInfo;
    /* 0x0C4 */ CARDCallback extCallback;
    /* 0x0C8 */ CARDCallback txCallback;
    /* 0x0CC */ CARDCallback exiCallback;
    /* 0x0D0 */ CARDCallback apiCallback;
    /* 0x0D4 */ CARDCallback xferCallback;
    /* 0x0D8 */ CARDCallback eraseCallback;
    /* 0x0DC */ CARDCallback unlockCallback;
    /* 0x0E0 */ OSAlarm alarm;
    /* 0x108 */ u32 unk_0x108;
    /* 0x10C */ DVDDiskID* diskID;
} CARDControl; // size 0x110

#define CARD_FILENAME_MAX 32
#define CARD_MAX_FILE 127
#define CARD_PAGE_SIZE 0x80
#define CARD_SEG_SIZE 0x200
#define CARD_SYSTEM_BLOCK_SIZE 0x2000
#define CARD_NUM_SYSTEM_BLOCK 5

// Indices into the file allocation table
#define CARD_FAT_AVAIL 0x0000
#define CARD_FAT_CHECKSUM 0
#define CARD_FAT_CHECKSUMINV 1
#define CARD_FAT_CHECKCODE 2
#define CARD_FAT_FREEBLOCKS 3
#define CARD_FAT_LASTSLOT 4

#define CARDIsValidBlockNo(card, iBlock) (CARD_NUM_SYSTEM_BLOCK <= (iBlock) && (iBlock) < (card)->cBlock)

typedef struct CARDDirCheck {
    /* 0x00 */ u8 padding0[0x3A];
    /* 0x3A */ s16 checkCode;
    /* 0x3C */ u16 checkSum;
    /* 0x3E */ u16 checkSumInv;
} CARDDirCheck; // size 0x40

#define CARDGetDirCheck(dir) ((CARDDirCheck*)&(dir)[CARD_MAX_FILE])

extern void fn_80040F90(void* addr, u32 size);                                    // DCStoreRange
extern s32 fn_80053048(s32 chan, u32 addr, CARDCallback callback);                // __CARDEraseSector
extern void fn_80055014(void* ptr, s32 length, u16* checkSum, u16* checkSumInv); // __CARDCheckSum

typedef struct CARDDir {
    /* 0x00 */ u8 gameName[4];
    /* 0x04 */ u8 company[2];
    /* 0x06 */ u8 padding0;
    /* 0x07 */ u8 bannerFormat;
    /* 0x08 */ u8 fileName[CARD_FILENAME_MAX];
    /* 0x28 */ u32 time;
    /* 0x2C */ u32 iconAddr;
    /* 0x30 */ u16 iconFormat;
    /* 0x32 */ u16 iconSpeed;
    /* 0x34 */ u8 permission;
    /* 0x35 */ u8 copyTimes;
    /* 0x36 */ u16 startBlock;
    /* 0x38 */ u16 length;
    /* 0x3A */ u8 padding1[2];
    /* 0x3C */ u32 commentAddr;
} CARDDir; // size 0x40

#define CARD_ICON_MAX 8

#define CARD_STAT_BANNER_NONE 0
#define CARD_STAT_BANNER_C8 1
#define CARD_STAT_BANNER_RGB5A3 2
#define CARD_STAT_BANNER_MASK 3

#define CARD_STAT_ICON_NONE 0
#define CARD_STAT_ICON_C8 1
#define CARD_STAT_ICON_RGB5A3 2
#define CARD_STAT_ICON_MASK 3

#define CARD_STAT_SPEED_FAST 1
#define CARD_STAT_SPEED_MASK 3

#define CARD_COMMENT_SIZE 64

typedef struct CARDStat {
    /* 0x00 */ char fileName[CARD_FILENAME_MAX];
    /* 0x20 */ u32 length;
    /* 0x24 */ u32 time;
    /* 0x28 */ u8 gameName[4];
    /* 0x2C */ u8 company[2];
    /* 0x2E */ u8 bannerFormat;
    /* 0x30 */ u32 iconAddr;
    /* 0x34 */ u16 iconFormat;
    /* 0x36 */ u16 iconSpeed;
    /* 0x38 */ u32 commentAddr;
    /* 0x3C */ u32 offsetBanner;
    /* 0x40 */ u32 offsetBannerTlut;
    /* 0x44 */ u32 offsetIcon[CARD_ICON_MAX];
    /* 0x64 */ u32 offsetIconTlut;
    /* 0x68 */ u32 offsetData;
} CARDStat; // size 0x6C

#define CARDGetBannerFormat(stat) ((stat)->bannerFormat & CARD_STAT_BANNER_MASK)
#define CARDGetIconFormat(stat, n) (((stat)->iconFormat >> (2 * (n))) & CARD_STAT_ICON_MASK)

extern CARDControl lbl_804B5BA0[2]; // __CARDBlock
extern u32 lbl_80496C60[8];         // SectorSizeTable
extern u16 lbl_80539CC8;            // __CARDVendorID
extern u8 lbl_80539CCA;             // __CARDPermMask
extern DVDDiskID lbl_804B5DC0;      // __CARDDiskNone
extern const char* lbl_80539CB8;    // __CARDVersion
extern u16 lbl_8053A698;            // __CARDEncode
extern OSResetFunctionInfo lbl_80496AF0; // ResetFunctionInfo (CARDBios.c)
extern void fn_80051D40(void);           // DSPInit
extern void fn_800531DC(DVDDiskID* id);  // __CARDSetDiskID

#define CARD_RESULT_WRONGDEVICE -2
#define CARD_RESULT_NOPERM -10
#define CARD_RESULT_LIMIT -11
#define CARD_RESULT_EXIST -7
#define CARD_RESULT_NOENT -8
#define CARD_RESULT_NAMETOOLONG -12
#define CARD_RESULT_ENCODING -13
#define CARD_RESULT_CANCELED -14
#define CARD_RESULT_FATAL_ERROR -128

// Round down to a multiple of align (a power of two)
#define TRUNC(n, align) (((u32)(n)) & ~((align) - 1))

#define CARD_ATTR_PUBLIC 0x04
#define CARD_ATTR_COMPANY 0x40
#define CARD_ATTR_GLOBAL 0x20

typedef struct CARDID {
    /* 0x000 */ u8 serial[32];
    /* 0x020 */ u16 deviceID;
    /* 0x022 */ u16 size;
    /* 0x024 */ u16 encode;
    /* 0x026 */ u8 padding[0x1D6];
    /* 0x1FC */ u16 checkSum;
    /* 0x1FE */ u16 checkSumInv;
} CARDID; // size 0x200

extern s32 fn_800572CC(CARDControl* card, CARDDir* ent); // __CARDAccess
extern char* fn_8006D97C(char* dst, const char* src, u32 n); // strncpy

// Dolphin SDK dsp_task.c
typedef void (*DSPCallback)(void* task);

typedef struct DSPTaskInfo {
    /* 0x00 */ volatile u32 state;
    /* 0x04 */ volatile u32 priority;
    /* 0x08 */ volatile u32 flags;
    /* 0x0C */ u16* iram_mmem_addr;
    /* 0x10 */ u32 iram_length;
    /* 0x14 */ u32 iram_addr;
    /* 0x18 */ u16* dram_mmem_addr;
    /* 0x1C */ u32 dram_length;
    /* 0x20 */ u32 dram_addr;
    /* 0x24 */ u16 dsp_init_vector;
    /* 0x26 */ u16 dsp_resume_vector;
    /* 0x28 */ DSPCallback init_cb;
    /* 0x2C */ DSPCallback res_cb;
    /* 0x30 */ DSPCallback done_cb;
    /* 0x34 */ DSPCallback req_cb;
    /* 0x38 */ struct DSPTaskInfo* next;
    /* 0x3C */ struct DSPTaskInfo* prev;
} DSPTaskInfo;

extern DSPTaskInfo* lbl_8053A68C; // __DSP_last_task
extern DSPTaskInfo* lbl_8053A690; // __DSP_first_task
extern DSPTaskInfo* lbl_8053A694; // __DSP_curr_task

// Dolphin SDK dsp.c
extern const char* lbl_80539CB0;                            // __DSPVersion
extern BOOL lbl_8053A680;                                   // __DSP_init_flag
extern DSPTaskInfo* lbl_8053A688;                           // __DSP_tmp_task
extern void fn_8003A120(s16 interrupt, OSContext* context); // __DSPHandler
extern void fn_80051E04(char* str, ...);                    // __DSP_debug_printf

// Dolphin SDK arq.c
typedef void (*ARCallback)(void);
typedef void (*ARQCallback)(u32 pointerToARQRequest);

extern ARCallback fn_8004FDD8(ARCallback callback); // ARRegisterDMACallback

typedef struct ARQRequest {
    /* 0x00 */ struct ARQRequest* next;
    /* 0x04 */ u32 owner;
    /* 0x08 */ u32 type;
    /* 0x0C */ u32 priority;
    /* 0x10 */ u32 source;
    /* 0x14 */ u32 dest;
    /* 0x18 */ u32 length;
    /* 0x1C */ ARQCallback callback;
} ARQRequest; // size 0x20

#define ARQ_TYPE_MRAM_TO_ARAM 0
#define ARQ_PRIORITY_LOW 0
#define ARQ_PRIORITY_HIGH 1
#define ARQ_CHUNK_SIZE_DEFAULT 4096

extern const char* lbl_80539CA8; // __ARQVersion
extern ARQRequest* lbl_8053A658; // __ARQRequestQueueHi
extern ARQRequest* lbl_8053A65C; // __ARQRequestTailHi
extern ARQRequest* lbl_8053A660; // __ARQRequestQueueLo
extern ARQRequest* lbl_8053A664; // __ARQRequestTailLo
extern ARQRequest* lbl_8053A668; // __ARQRequestPendingHi
extern ARQRequest* lbl_8053A66C; // __ARQRequestPendingLo
extern ARQCallback lbl_8053A670; // __ARQCallbackHi
extern ARQCallback lbl_8053A674; // __ARQCallbackLo
extern u32 lbl_8053A678;         // __ARQChunkSize
extern BOOL lbl_8053A67C;        // __ARQ_init_flag
extern void fn_80051918(void);   // __ARQServiceQueueLo
extern void fn_80051A1C(void);   // __ARQInterruptServiceRoutine

// Dolphin SDK GXInit.c
typedef struct GXTexObj {
    /* 0x00 */ u32 mode0;
    /* 0x04 */ u32 mode1;
    /* 0x08 */ u32 image0;
    /* 0x0C */ u32 image3;
    /* 0x10 */ void* userData;
    /* 0x14 */ s32 fmt;
    /* 0x18 */ u32 tlutName;
    /* 0x1C */ u16 loadCnt;
    /* 0x1E */ u8 loadFmt;
    /* 0x1F */ u8 flags;
} GXTexObj; // size 0x20

typedef struct GXTlutObj {
    /* 0x0 */ u32 tlut;
    /* 0x4 */ u32 loadTlut0;
    /* 0x8 */ u16 numEntries;
} GXTlutObj; // size 0xC

typedef struct GXTexRegion {
    /* 0x00 */ u32 image1;
    /* 0x04 */ u32 image2;
    /* 0x08 */ u32 unk_0x08;
    /* 0x0C */ u8 is32bMipmap;
    /* 0x0D */ u8 isCached;
} GXTexRegion; // size 0x10

typedef struct GXTlutRegion {
    /* 0x00 */ u32 loadTlut1;
    /* 0x04 */ GXTlutObj tlutObj;
} GXTlutRegion; // size 0x10

typedef GXTexRegion* (*GXTexRegionCallback)(GXTexObj* obj, s32 id);
typedef GXTlutRegion* (*GXTlutRegionCallback)(u32 idx);

extern void __GXFlushTextureState(void);

typedef struct GXData {
    /* 0x000 */ u16 unk_0x000;
    /* 0x002 */ u16 bpSent;
    /* 0x004 */ u16 vNum;
    /* 0x006 */ u16 vLim;
    /* 0x008 */ u32 cpEnable;
    /* 0x00C */ u32 cpStatus;
    /* 0x010 */ u32 cpClr;
    /* 0x014 */ u32 vcdLo;
    /* 0x018 */ u32 vcdHi;
    /* 0x01C */ u32 vatA[8];
    /* 0x03C */ u32 vatB[8];
    /* 0x05C */ u32 vatC[8];
    /* 0x07C */ u32 lpSize;
    /* 0x080 */ u32 matIdxA;
    /* 0x084 */ u32 matIdxB;
    /* 0x088 */ u32 indexBase[4];
    /* 0x098 */ u32 indexStride[4];
    /* 0x0A8 */ u32 ambColor[2];
    /* 0x0B0 */ u32 matColor[2];
    /* 0x0B8 */ u32 suTs0[8];
    /* 0x0D8 */ u32 suTs1[8];
    /* 0x0F8 */ u32 suScis0;
    /* 0x0FC */ u32 suScis1;
    /* 0x100 */ u32 tref[8];
    /* 0x120 */ u32 indTexOrder;
    /* 0x124 */ u32 iref;
    /* 0x128 */ u32 IndTexScale0;
    /* 0x12C */ u32 IndTexScale1;
    /* 0x130 */ u32 tevc[16];
    /* 0x170 */ u32 teva[16];
    /* 0x1B0 */ u32 tevKsel[8];
    /* 0x1D0 */ u32 cmode0;
    /* 0x1D4 */ u32 cmode1;
    /* 0x1D8 */ u32 zmode;
    /* 0x1DC */ u32 bpMask;
    /* 0x1E0 */ u32 cpDispSrc;
    /* 0x1E4 */ u32 cpDispSize;
    /* 0x1E8 */ u32 cpDispStride;
    /* 0x1EC */ u32 cpDisp;
    /* 0x1F0 */ u32 cpTexSrc;
    /* 0x1F4 */ u32 cpTexSize;
    /* 0x1F8 */ u32 cpTexStride;
    /* 0x1FC */ u32 cpTex;
    /* 0x200 */ u8 cpTexZ;
    /* 0x201 */ u8 unk_0x201[0x204 - 0x201];
    /* 0x204 */ u32 genMode;
    /* 0x208 */ GXTexRegion TexRegions0[8];
    /* 0x288 */ GXTexRegion TexRegions1[8];
    /* 0x308 */ GXTexRegion TexRegions2[8];
    /* 0x388 */ GXTlutRegion TlutRegions[20];
    /* 0x4C8 */ GXTexRegionCallback texRegionCallback;
    /* 0x4CC */ GXTlutRegionCallback tlutRegionCallback;
    /* 0x4D0 */ s32 nrmType;
    /* 0x4D4 */ u8 hasNrms;
    /* 0x4D5 */ u8 hasBiNrms;
    /* 0x4D6 */ u8 unk_0x4D6[0x4D8 - 0x4D6];
    /* 0x4D8 */ s32 projType;
    /* 0x4DC */ f32 projMtx[6];
    /* 0x4F4 */ f32 vpLeft;
    /* 0x4F8 */ f32 vpTop;
    /* 0x4FC */ f32 vpWd;
    /* 0x500 */ f32 vpHt;
    /* 0x504 */ f32 vpNearz;
    /* 0x508 */ f32 vpFarz;
    /* 0x50C */ f32 zOffset;
    /* 0x510 */ f32 zScale;
    /* 0x514 */ u32 tImage0[8];
    /* 0x534 */ u32 tMode0[8];
    /* 0x554 */ u32 texmapId[16];
    /* 0x594 */ u32 tcsManEnab;
    /* 0x598 */ u32 tevTcEnab;
    /* 0x59C */ u8 unk_0x59C[0x5A9 - 0x59C];
    /* 0x5A9 */ u8 dlSaveContext;
    /* 0x5AA */ u8 abtWaitPECopy;
    /* 0x5AB */ u8 dirtyVAT;
    /* 0x5AC */ u32 dirtyState;
} GXData;

// Dolphin SDK GXAttr.c
typedef struct GXVtxDescList {
    /* 0x0 */ s32 attr;
    /* 0x4 */ s32 type;
} GXVtxDescList; // size 0x8

typedef struct GXVtxAttrFmtList {
    /* 0x0 */ s32 attr;
    /* 0x4 */ s32 cnt;
    /* 0x8 */ s32 type;
    /* 0xC */ u8 frac;
} GXVtxAttrFmtList; // size 0x10

#define GX_VA_PNMTXIDX 0
#define GX_VA_TEX0MTXIDX 1
#define GX_VA_TEX1MTXIDX 2
#define GX_VA_TEX2MTXIDX 3
#define GX_VA_TEX3MTXIDX 4
#define GX_VA_TEX4MTXIDX 5
#define GX_VA_TEX5MTXIDX 6
#define GX_VA_TEX6MTXIDX 7
#define GX_VA_TEX7MTXIDX 8
#define GX_VA_POS 9
#define GX_VA_NRM 10
#define GX_VA_CLR0 11
#define GX_VA_CLR1 12
#define GX_VA_TEX0 13
#define GX_VA_TEX1 14
#define GX_VA_TEX2 15
#define GX_VA_TEX3 16
#define GX_VA_TEX4 17
#define GX_VA_TEX5 18
#define GX_VA_TEX6 19
#define GX_VA_TEX7 20
#define GX_VA_NBT 25
#define GX_VA_NULL 0xFF

extern void fn_8005AB38(s32 attr, s32* type); // GXGetVtxDesc
extern void fn_8005B32C(s32 fmt, s32 attr, s32* cnt, s32* type, u8* frac); // GXGetVtxAttrFmt

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

#define GX_WRITE_CP_REG(addr, val) \
    do {                           \
        GXWGFifo.u8 = 0x08;        \
        GXWGFifo.u8 = (addr);      \
        GXWGFifo.u32 = (val);      \
    } while (0)

#define GX_WRITE_XF_REG(addr, val)       \
    do {                                 \
        GXWGFifo.u8 = 0x10;              \
        GXWGFifo.u32 = 0x1000 + (addr);  \
        GXWGFifo.u32 = (val);            \
    } while (0)

// Dolphin SDK GXFifo.c
typedef struct GXFifoObj {
    /* 0x00 */ u8* base;
    /* 0x04 */ u8* top;
    /* 0x08 */ u32 size;
    /* 0x0C */ u32 hiWatermark;
    /* 0x10 */ u32 loWatermark;
    /* 0x14 */ void* rdPtr;
    /* 0x18 */ void* wrPtr;
    /* 0x1C */ s32 count;
    /* 0x20 */ u8 pad_0x20[0x60];
} GXFifoObj; // size 0x80

extern void GXSetCPUFifo(GXFifoObj* fifo);
extern void GXSetGPFifo(GXFifoObj* fifo);

extern void fn_80059D2C(GXFifoObj* fifo, void* readPtr, void* writePtr); // GXInitFifoPtrs
extern void fn_80059D9C(GXFifoObj* fifo, u32 hiWatermark, u32 loWatermark); // GXInitFifoLimits
extern GXFifoObj* fn_8005A454(void); // GXGetCPUFifo
extern GXFifoObj* fn_8005A45C(void); // GXGetGPFifo

#define GX_WRITE_BP_REG(val)  \
    do {                      \
        GXWGFifo.u8 = 0x61;   \
        GXWGFifo.u32 = (val); \
    } while (0)

// Dolphin SDK GXLight.c
typedef struct GXLightObj {
    /* 0x00 */ u32 reserved[3];
    /* 0x0C */ u32 color;
    /* 0x10 */ f32 a[3];
    /* 0x1C */ f32 k[3];
    /* 0x28 */ f32 lpos[3];
    /* 0x34 */ f32 ldir[3];
} GXLightObj; // size 0x40

#define GX_TF_RGBA8 6
#define GX_TF_C4 8
#define GX_TF_C8 9
#define GX_TF_C14X2 10
#define GX_TF_Z8 0x11
#define GX_TF_Z16 0x13
#define GX_TF_Z24X8 0x16

extern GXData* const __GXData;
extern u32 lbl_804974B0[4][5]; // TEVCOpTableST0, TEVCOpTableST1, TEVAOpTableST0, TEVAOpTableST1
extern s32 lbl_80497500[9]; // GXSetTevOrder c2r
extern u32 lbl_80497528[8]; // GXSetPixelFmt p2f
extern u8 lbl_80539CE8[8];  // GXTexMode0Ids
extern u8 lbl_80539CF0[8];  // GXTexMode1Ids
extern u8 lbl_80539CF8[8];  // GXTexImage0Ids
extern u8 lbl_80539D00[8];  // GXTexImage1Ids
extern u8 lbl_80539D08[8];  // GXTexImage2Ids
extern u8 lbl_80539D10[8];  // GXTexImage3Ids
extern u8 lbl_80539D18[8];  // GXTexTlutIds
extern u8 lbl_80539D20[8];  // GX2HWFiltConv
extern void fn_8005C1CC(void); // __GXSetDirtyState
extern void fn_8005C31C(void); // __GXSendFlushPrim
extern void* __piReg;
extern void* __cpReg;
extern void* __peReg;

extern void (*lbl_8053A6E8)(u16 token); // TokenCB
extern void (*lbl_8053A6EC)(void);      // DrawDoneCB
extern u8 lbl_8053A6F0;                 // DrawDone
extern OSThreadQueue lbl_8053A6F4;      // FinishQueue

#define GX_GET_PE_REG(offset) (*(volatile u16*)((volatile u16*)__peReg + (offset)))
#define GX_SET_PE_REG(offset, val) (*(volatile u16*)((volatile u16*)__peReg + (offset)) = (val))

#define GX_GET_PI_REG(offset) (*(volatile u32*)((volatile u32*)__piReg + (offset)))
#define GX_GET_CP_REG(offset) (*(volatile u16*)((volatile u16*)__cpReg + (offset)))
#define GX_SET_CP_REG(offset, val) (*(volatile u16*)((volatile u16*)__cpReg + (offset)) = (val))

static inline u32 __GXReadCPCounterU32(u32 regAddrL, u32 regAddrH) {
    u32 ctrH0;
    u32 ctrH1;
    u32 ctrL;

    ctrH0 = GX_GET_CP_REG(regAddrH);
    do {
        ctrH1 = ctrH0;
        ctrL = GX_GET_CP_REG(regAddrL);
        ctrH0 = GX_GET_CP_REG(regAddrH);
    } while (ctrH0 != ctrH1);

    return (ctrH0 << 16) | ctrL;
}

// Dolphin SDK GXMisc.c, helpers of __GXAbort
extern void* __memReg;
extern s64 OSGetTime(void);

#define GX_GET_MEM_REG(offset) (*(volatile u16*)((volatile u16*)__memReg + (offset)))

static inline u32 __GXReadMEMCounterU32(u32 regAddrL, u32 regAddrH) {
    u32 ctrH0;
    u32 ctrH1;
    u32 ctrL;

    ctrH0 = GX_GET_MEM_REG(regAddrH);
    do {
        ctrH1 = ctrH0;
        ctrL = GX_GET_MEM_REG(regAddrL);
        ctrH0 = GX_GET_MEM_REG(regAddrH);
    } while (ctrH0 != ctrH1);

    return (ctrH0 << 16) | ctrL;
}

static inline void __GXAbortWait(u32 clocks) {
    s64 time0;
    s64 time1;

    time0 = OSGetTime();
    do {
        time1 = OSGetTime();
    } while (time1 - time0 <= clocks);
}

static inline void __GXAbortWaitPECopyDone(void) {
    u32 peCnt0;
    u32 peCnt1;

    peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
    do {
        peCnt1 = peCnt0;
        __GXAbortWait(8);
        peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
    } while (peCnt0 != peCnt1);
}

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = (u32)__rlwimi((u32)(reg), (val), (shift), 32 - (shift) - (size), 31 - (shift)))
#define GET_REG_FIELD(reg, size, shift) ((u32)((reg) >> (shift)) & ((1 << (size)) - 1))

extern void fn_800601E8(s32 matIdxAttr); // __GXSetMatrixIndex

// Dolphin SDK GXAttr.c, shared by GXSetVtxDesc and GXSetVtxDescv
#define SET_VCD_ATTR(attr, type)                          \
    do {                                                  \
        switch (attr) {                                   \
        case GX_VA_PNMTXIDX:                              \
            SET_REG_FIELD(__GXData->vcdLo, 1, 0, (type)); \
            break;                                        \
        case GX_VA_TEX0MTXIDX:                            \
            SET_REG_FIELD(__GXData->vcdLo, 1, 1, (type)); \
            break;                                        \
        case GX_VA_TEX1MTXIDX:                            \
            SET_REG_FIELD(__GXData->vcdLo, 1, 2, (type)); \
            break;                                        \
        case GX_VA_TEX2MTXIDX:                            \
            SET_REG_FIELD(__GXData->vcdLo, 1, 3, (type)); \
            break;                                        \
        case GX_VA_TEX3MTXIDX:                            \
            SET_REG_FIELD(__GXData->vcdLo, 1, 4, (type)); \
            break;                                        \
        case GX_VA_TEX4MTXIDX:                            \
            SET_REG_FIELD(__GXData->vcdLo, 1, 5, (type)); \
            break;                                        \
        case GX_VA_TEX5MTXIDX:                            \
            SET_REG_FIELD(__GXData->vcdLo, 1, 6, (type)); \
            break;                                        \
        case GX_VA_TEX6MTXIDX:                            \
            SET_REG_FIELD(__GXData->vcdLo, 1, 7, (type)); \
            break;                                        \
        case GX_VA_TEX7MTXIDX:                            \
            SET_REG_FIELD(__GXData->vcdLo, 1, 8, (type)); \
            break;                                        \
        case GX_VA_POS:                                   \
            SET_REG_FIELD(__GXData->vcdLo, 2, 9, (type)); \
            break;                                        \
        case GX_VA_NRM:                                   \
            if ((type) != 0) {                            \
                __GXData->hasNrms = 1;                    \
                __GXData->hasBiNrms = 0;                  \
                __GXData->nrmType = (type);               \
            } else {                                      \
                __GXData->hasNrms = 0;                    \
            }                                             \
            break;                                        \
        case GX_VA_NBT:                                   \
            if ((type) != 0) {                            \
                __GXData->hasBiNrms = 1;                  \
                __GXData->hasNrms = 0;                    \
                __GXData->nrmType = (type);               \
            } else {                                      \
                __GXData->hasBiNrms = 0;                  \
            }                                             \
            break;                                        \
        case GX_VA_CLR0:                                  \
            SET_REG_FIELD(__GXData->vcdLo, 2, 13, (type)); \
            break;                                        \
        case GX_VA_CLR1:                                  \
            SET_REG_FIELD(__GXData->vcdLo, 2, 15, (type)); \
            break;                                        \
        case GX_VA_TEX0:                                  \
            SET_REG_FIELD(__GXData->vcdHi, 2, 0, (type)); \
            break;                                        \
        case GX_VA_TEX1:                                  \
            SET_REG_FIELD(__GXData->vcdHi, 2, 2, (type)); \
            break;                                        \
        case GX_VA_TEX2:                                  \
            SET_REG_FIELD(__GXData->vcdHi, 2, 4, (type)); \
            break;                                        \
        case GX_VA_TEX3:                                  \
            SET_REG_FIELD(__GXData->vcdHi, 2, 6, (type)); \
            break;                                        \
        case GX_VA_TEX4:                                  \
            SET_REG_FIELD(__GXData->vcdHi, 2, 8, (type)); \
            break;                                        \
        case GX_VA_TEX5:                                  \
            SET_REG_FIELD(__GXData->vcdHi, 2, 10, (type)); \
            break;                                        \
        case GX_VA_TEX6:                                  \
            SET_REG_FIELD(__GXData->vcdHi, 2, 12, (type)); \
            break;                                        \
        case GX_VA_TEX7:                                  \
            SET_REG_FIELD(__GXData->vcdHi, 2, 14, (type)); \
            break;                                        \
        }                                                 \
    } while (0)

// Dolphin SDK GXAttr.c, shared by GXSetVtxAttrFmt and GXSetVtxAttrFmtv
static inline void SETVAT(u32* va, u32* vb, u32* vc, s32 attr, s32 cnt, s32 type, u8 frac) {
    switch (attr) {
    case GX_VA_POS:
        SET_REG_FIELD(*va, 1, 0, cnt);
        SET_REG_FIELD(*va, 3, 1, type);
        SET_REG_FIELD(*va, 5, 4, frac);
        break;
    case GX_VA_NRM:
    case GX_VA_NBT:
        SET_REG_FIELD(*va, 3, 10, type);
        if (cnt == 2) {
            SET_REG_FIELD(*va, 1, 9, 1);
            SET_REG_FIELD(*va, 1, 31, 1);
        } else {
            SET_REG_FIELD(*va, 1, 9, cnt);
            SET_REG_FIELD(*va, 1, 31, 0);
        }
        break;
    case GX_VA_CLR0:
        SET_REG_FIELD(*va, 1, 13, cnt);
        SET_REG_FIELD(*va, 3, 14, type);
        break;
    case GX_VA_CLR1:
        SET_REG_FIELD(*va, 1, 17, cnt);
        SET_REG_FIELD(*va, 3, 18, type);
        break;
    case GX_VA_TEX0:
        SET_REG_FIELD(*va, 1, 21, cnt);
        SET_REG_FIELD(*va, 3, 22, type);
        SET_REG_FIELD(*va, 5, 25, frac);
        break;
    case GX_VA_TEX1:
        SET_REG_FIELD(*vb, 1, 0, cnt);
        SET_REG_FIELD(*vb, 3, 1, type);
        SET_REG_FIELD(*vb, 5, 4, frac);
        break;
    case GX_VA_TEX2:
        SET_REG_FIELD(*vb, 1, 9, cnt);
        SET_REG_FIELD(*vb, 3, 10, type);
        SET_REG_FIELD(*vb, 5, 13, frac);
        break;
    case GX_VA_TEX3:
        SET_REG_FIELD(*vb, 1, 18, cnt);
        SET_REG_FIELD(*vb, 3, 19, type);
        SET_REG_FIELD(*vb, 5, 22, frac);
        break;
    case GX_VA_TEX4:
        SET_REG_FIELD(*vb, 1, 27, cnt);
        SET_REG_FIELD(*vb, 3, 28, type);
        SET_REG_FIELD(*vc, 5, 0, frac);
        break;
    case GX_VA_TEX5:
        SET_REG_FIELD(*vc, 1, 5, cnt);
        SET_REG_FIELD(*vc, 3, 6, type);
        SET_REG_FIELD(*vc, 5, 9, frac);
        break;
    case GX_VA_TEX6:
        SET_REG_FIELD(*vc, 1, 14, cnt);
        SET_REG_FIELD(*vc, 3, 15, type);
        SET_REG_FIELD(*vc, 5, 18, frac);
        break;
    case GX_VA_TEX7:
        SET_REG_FIELD(*vc, 1, 23, cnt);
        SET_REG_FIELD(*vc, 3, 24, type);
        SET_REG_FIELD(*vc, 5, 27, frac);
        break;
    }
}

// Dolphin SDK GXAttr.c, implied fraction bits of a normal (GXGetVtxAttrFmt)
static inline u8 GetFracForNrm(s32 type) {
    u8 frac;

    switch (type) {
    case 1: // GX_S8
        frac = 6;
        break;
    case 3: // GX_S16
        frac = 14;
        break;
    default:
        frac = 0;
        break;
    }
    return frac;
}

// Dolphin SDK GXTransform.c, projection copy and write to the FIFO
static inline void Copy6Floats(const __vec2x32float__* src, __vec2x32float__* dst) {
    __vec2x32float__ a = src[0];
    __vec2x32float__ b = src[1];
    __vec2x32float__ c = src[2];

    dst[0] = a;
    dst[1] = b;
    dst[2] = c;
}

static inline void WriteProjPS(const __vec2x32float__* src, volatile __vec2x32float__* dst) {
    __vec2x32float__ a = src[0];
    __vec2x32float__ b = src[1];
    __vec2x32float__ c = src[2];

    *dst = a;
    *dst = b;
    *dst = c;
}

// Dolphin SDK GXTransform.c, matrix writes to the FIFO
static inline void WriteMTXPS4x3(const f32* mtx) {
    s32 i;

    for (i = 0; i < 12; i++) {
        GXWGFifo.f32 = mtx[i];
    }
}

static inline void WriteMTXPS3x3from3x4(const f32* mtx) {
    volatile f32* dst = &GXWGFifo.f32;
    __vec2x32float__ row0xy = *(const __vec2x32float__*)&mtx[0];
    f32 row0z = mtx[2];
    __vec2x32float__ row1xy = *(const __vec2x32float__*)&mtx[4];
    f32 row1z = mtx[6];
    __vec2x32float__ row2xy = *(const __vec2x32float__*)&mtx[8];
    f32 row2z = mtx[10];

    *(volatile __vec2x32float__*)dst = row0xy;
    *dst = row0z;
    *(volatile __vec2x32float__*)dst = row1xy;
    *dst = row1z;
    *(volatile __vec2x32float__*)dst = row2xy;
    *dst = row2z;
}

static inline void WriteMTXPS4x2(const f32* mtx) {
    s32 i;

    for (i = 0; i < 8; i++) {
        GXWGFifo.f32 = mtx[i];
    }
}

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor; // size 0x4

// Dolphin SDK GXPixel.c
typedef struct GXFogAdjTable {
    /* 0x0 */ u16 r[10];
} GXFogAdjTable; // size 0x14

typedef struct GXColorS10 {
    /* 0x0 */ s16 r;
    /* 0x2 */ s16 g;
    /* 0x4 */ s16 b;
    /* 0x6 */ s16 a;
} GXColorS10; // size 0x8

#define GXCOLOR_AS_U32(color) (*(u32*)&(color))

#define GX_COLOR0 0
#define GX_COLOR1 1
#define GX_ALPHA0 2
#define GX_ALPHA1 3
#define GX_COLOR0A0 4
#define GX_COLOR1A1 5

extern u32 fn_80067334(f64 value); // __cvt_fp2unsigned

// Dolphin SDK GXFrameBuf.c, __GXGetNumXfbLines
static inline u32 __GXGetNumXfbLines(u32 efbHt, u32 iScale) {
    u32 count;
    u32 realHt;
    u32 iScaleD;

    count = (efbHt - 1) * 0x100;
    realHt = (count / iScale) + 1;
    iScaleD = iScale;

    if (iScaleD > 0x80 && iScaleD < 0x100) {
        while (iScaleD % 2 == 0) {
            iScaleD /= 2;
        }
        if (efbHt % iScaleD == 0) {
            realHt++;
        }
    }

    if (realHt > 0x400) {
        realHt = 0x400;
    }
    return realHt;
}

extern GXFifoObj* lbl_8053A6C8; // CPUFifo
extern GXFifoObj* lbl_8053A6CC; // GPFifo
extern OSThread* lbl_8053A6D0;  // __GXCurrentThread
extern u8 lbl_8053A6D4;         // CPGPLinked
extern BOOL lbl_8053A6D8;       // GXOverflowSuspendInProgress
extern void (*lbl_8053A6DC)(void); // BreakPointCB
extern u32 lbl_8053A6E0;        // __GXOverflowCount

extern s32 fn_80045D44(OSThread* thread); // OSResumeThread
extern s32 fn_80045FCC(OSThread* thread); // OSSuspendThread

extern void fn_80059B8C(s16 interrupt, OSContext* context); // GXCPInterruptHandler
extern void fn_8003F648(void);                              // PPCSync
extern void fn_8005BA0C(void);                              // GXFlush
extern void fn_8005A224(void);                              // __GXFifoReadEnable
extern void fn_8005A248(void);                              // __GXFifoReadDisable
extern void fn_8005A26C(u8 link);                           // __GXFifoLink
extern void fn_8005A2A0(u32 hiWatermarkInt, u8 loWatermarkInt); // __GXWriteFifoIntEnable
extern void fn_8005A2D0(u32 hiWatermarkClr, u8 loWatermarkClr); // __GXWriteFifoIntReset

#define GX_MT_NULL 0
#define GX_MT_XF_FLUSH 1
#define GX_MT_DL_SAVE_CONTEXT 2
#define GX_MT_ABORT_WAIT_COPYOUT 3
extern s32 fn_8005DAD8(void* obj); // GXGetTexObjFmt
extern u8 fn_8005DAE0(GXTexObj* obj); // GXGetTexObjMipMap
extern void fn_8005D6E0(GXTexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT,
                        u8 mipmap); // GXInitTexObj
extern void fn_8005DAF8(GXTexObj* obj, GXTexRegion* region, s32 id); // GXLoadTexObjPreLoaded
extern void fn_8005E4A4(s32 tevStage, s32 indStage, s32 format, s32 biasSel, s32 mtxSel, s32 wrapS, s32 wrapT,
                        u8 addPrev, u8 utcLod, s32 alphaSel); // GXSetTevIndirect

extern void fn_8004061C(OSAlarm* alarm);                      // OSCancelAlarm
extern void fn_800522B4(s32 chan, s32 result);                // __CARDDefaultApiCallback
extern void fn_800522B8(s32 chan, s32 result);                // __CARDSyncCallback
extern CARDDir* fn_80054DB0(CARDControl* card);               // __CARDGetDirBlock
extern s32 fn_80057360(CARDControl* card, CARDDir* ent);      // __CARDIsWritable
extern s32 fn_80057A90(CARDFileInfo* fileInfo, s32 length, s32 offset, CARDControl** pcard); // __CARDSeek
extern void fn_80058074(s32 chan, s32 result);                // EraseCallback (CARDWrite.c)
extern s32 fn_80053214(s32 chan, CARDControl** pcard);        // __CARDGetControlBlock
extern s32 fn_800532CC(CARDControl* card, s32 result);        // __CARDPutControlBlock
extern s32 fn_80053480(s32 chan);                             // __CARDSync
extern BOOL EXILock(s32 chan, u32 dev, void (*unlockedCallback)(s32 chan, OSContext* context));
extern s32 fn_800526C8(s32 chan, u8* status);                 // __CARDReadStatus
extern s32 fn_800527B8(s32 chan);                             // __CARDClearStatus
extern s32 fn_80052908(s32 chan);                             // Retry (CARDBios.c)
extern s32 fn_80052DF8(s32 chan, CARDCallback callback);      // __CARDReadSegment
extern s32 fn_80052F2C(s32 chan, CARDCallback callback);      // __CARDWritePage
extern void fn_800547C8(s32 chan, s32 result);                // BlockReadCallback
extern u32 fn_80051CB4(void);                                 // DSPCheckMailToDSP
extern void fn_80051CEC(u32 mail);                            // DSPSendMailToDSP
extern u32 lbl_80539CC0;                                      // next (CARDUnlock.c random seed)
extern void fn_80054908(s32 chan, s32 result);                // BlockWriteCallback
extern s32 fn_800549E4(s32 chan, u32 addr, s32 length, void* dst, CARDCallback callback); // __CARDWrite
extern s32 fn_80057828(s32 chan, const char* fileName, u32 size, CARDFileInfo* fileInfo, CARDCallback callback); // CARDCreateAsync
extern s32 fn_80057D78(CARDFileInfo* fileInfo, void* buf, s32 length, s32 offset, CARDCallback callback); // CARDReadAsync
extern void fn_80057F04(s32 chan, s32 result);                // WriteCallback
extern s32 fn_80056744(s32 chan, void* workArea, CARDCallback detachCallback, CARDCallback attachCallback); // CARDMountAsync
extern s32 fn_800551C4(CARDControl* card);                    // VerifyID
extern s32 fn_800561FC(s32 chan);                             // DoMount
extern void fn_8005692C(s32 chan, s32 result);                // DoUnmount
extern s32 fn_80055448(CARDControl* card, s32* outCurrent);   // VerifyDir
extern s32 fn_80055688(CARDControl* card, s32* outCurrent);   // VerifyFAT
extern s32 fn_80055998(s32 chan, s32* xferBytes, CARDCallback callback); // CARDCheckExAsync
extern s32 fn_80056BB8(s32 chan, u16 encode, CARDCallback callback); // __CARDFormatRegionAsync
extern void* fn_80072384(s32 chan, void* callback);           // EXISetExiCallback
extern BOOL fn_80071F64(s32 chan, void* buf, s32 len, u32 type); // EXIImmEx
extern BOOL EXIDma(s32 chan, void* buf, s32 len, u32 type, void (*callback)(s32 chan, OSContext* context));
extern BOOL EXIDeselect(s32 chan);
extern BOOL EXIUnlock(s32 chan);
extern s32 fn_80052C44(s32 chan, CARDCallback txCallback, CARDCallback exiCallback); // __CARDStart
extern s32 fn_800569C8(s32 chan);                             // CARDUnmount

#define CARD_RESULT_IOERROR -5

static inline s32 CARDGetResultCode(s32 chan) {
    if (chan < 0 || chan >= 2) {
        return CARD_RESULT_FATAL_ERROR;
    }
    return lbl_804B5BA0[chan].result;
}
extern BOOL fn_80072574(s32 chan);                            // EXIProbe
extern BOOL fn_800727B4(s32 chan);                            // EXIDetach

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

// MetroTRK debugger, message handlers
#define DSMSG_ReplyACK 0x80
#define NUBEVENT_Null 0
#define NUBEVENT_Shutdown 1
#define NUBEVENT_Request 2
#define NUBEVENT_Breakpoint 3
#define NUBEVENT_Exception 4
#define NUBEVENT_Support 5

typedef struct TRKBuffer {
    /* 0x000 */ u32 unk_0x0;
    /* 0x004 */ BOOL isInUse;
    /* 0x008 */ u32 length;
    /* 0x00C */ u32 position;
    /* 0x010 */ u8 data[0x880];
} TRKBuffer; // size 0x890

#define DSMSG_CloseFile 0xD3
#define DSMSG_PositionFile 0xD4
#define DSREPLY_NotStopped 0x16

// File request sent to the debugger (names inferred)
typedef struct CommandFileRequest {
    /* 0x00 */ u32 length;
    /* 0x04 */ u8 commandID;
    /* 0x05 */ u8 unk_0x5[3];
    /* 0x08 */ u32 handle;
    /* 0x0C */ u32 position;
    /* 0x10 */ u8 origin;
    /* 0x11 */ u8 unk_0x11[0x2F];
} CommandFileRequest; // size 0x40

#define DSMSG_OpenFile 0xD2

// Open request sent to the debugger, followed by the file's path (names inferred)
typedef struct CommandOpenFileRequest {
    /* 0x00 */ u32 length;
    /* 0x04 */ u8 commandID;
    /* 0x05 */ u8 unk_0x5[3];
    /* 0x08 */ u8 mode;
    /* 0x09 */ u8 unk_0x9[3];
    /* 0x0C */ u16 pathLength;
    /* 0x0E */ u8 unk_0xE[0x32];
} CommandOpenFileRequest; // size 0x40

#define DSMSG_WriteFile 0xD0
#define DSMSG_ReadFile 0xD1
#define DS_ParameterError 0x2
#define TRK_FILE_CHUNK_SIZE 0x800

// Read / write request sent to the debugger; a write is followed by the data (names inferred)
typedef struct CommandAccessFileRequest {
    /* 0x00 */ u32 length;
    /* 0x04 */ u8 commandID;
    /* 0x05 */ u8 unk_0x5[3];
    /* 0x08 */ u32 handle;
    /* 0x0C */ u16 dataLength;
    /* 0x0E */ u8 unk_0xE[0x32];
} CommandAccessFileRequest; // size 0x40

u32 strlen(const char* str);

// Debugger's answer to a file request, in TRKBuffer.data
typedef struct FileRequestReply {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ u32 handle;
    /* 0x0C */ u32 unk_0xC;
    /* 0x10 */ u32 ioResult;
    /* 0x14 */ u16 dataLength;
    /* 0x16 */ u8 unk_0x16[0x2];
    /* 0x18 */ u32 position;
} FileRequestReply;

extern const char lbl_8045D874[]; // "%02x "
extern const char lbl_8045D87C[]; // "\n"

typedef struct CommandReply {
    /* 0x00 */ u32 length;
    /* 0x04 */ u8 commandID;
    /* 0x05 */ u8 unk_0x5[3];
    /* 0x08 */ u8 replyError;
    /* 0x09 */ u8 unk_0x9[0x37];
} CommandReply; // size 0x40

typedef struct TRKEvent {
    /* 0x00 */ s32 eventType;
    /* 0x04 */ s32 eventID;
    /* 0x08 */ s32 msgBufID;
} TRKEvent; // size 0xC

typedef struct TRKEventQueue {
    /* 0x00 */ u32 mutex;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 first;
    /* 0x0C */ TRKEvent events[2];
    /* 0x24 */ u32 eventID;
} TRKEventQueue; // size 0x28

extern TRKEventQueue lbl_804B6698; // gTRKEventQueue

extern void* fn_80003488(void* dst, const void* src, u32 n); // TRK_memcpy
extern BOOL gTRKBigEndian[];         // one BOOL in .bss; unsized so it isn't addressed as small data

#define TRK_NUM_BUFFERS 3

extern TRKBuffer lbl_804B66C8[TRK_NUM_BUFFERS]; // gTRKMsgBufs
extern const char lbl_8045D4A8[];               // "ERROR : No buffer available\n"

// Serial input state (names inferred from the SDK)
typedef struct TRKFramingState {
    /* 0x0 */ s32 msgBufID;
    /* 0x4 */ TRKBuffer* buffer;
    /* 0x8 */ s32 receiveState;
    /* 0xC */ BOOL isEscape;
} TRKFramingState; // size 0x10

extern TRKFramingState lbl_804B8078; // gTRKFramingState
extern s32 fn_80061A3C(void);        // TRKTestForPacket
extern s32 fn_80065E40(void);        // TRKPollUART
extern s32 fn_80065E04(void* bytes, u32 length); // TRKReadUARTN
extern s32 fn_80061684(TRKBuffer* buffer, u32 position); // TRKSetBufferPosition

// Start of every packet (name inferred)
typedef struct TRKPacketHeader {
    /* 0x00 */ u32 length; // of the whole packet, header included
    /* 0x04 */ u8 unk_0x04[0x3C];
} TRKPacketHeader; // size 0x40

extern void* fn_80003458(void* dst, int val, u32 n); // TRK_memset
typedef s32 UARTError;
extern UARTError fn_80061B7C(const char* msg);       // usr_puts_serial
extern BOOL fn_80062D34(void);                       // GetTRKConnected
extern void fn_80062D28(BOOL isConnected);           // SetTRKConnected
extern void fn_800661F0(u8 useSerialIO);             // SetUseSerialIO

#define DSERR_NoMessageBufferAvailable 0x300
#define DSERR_MessageBufferReadError 0x302

// TRKAppendBuffer1_ui8
static inline s32 TRKAppendBuffer1_ui8(TRKBuffer* buffer, u8 data) {
    if (buffer->position >= sizeof(buffer->data)) {
        return 0x301;
    }

    buffer->data[buffer->position++] = data;
    buffer->length++;
    return 0;
}

// TRKAppendBuffer
static inline s32 TRKAppendBuffer(TRKBuffer* buffer, const void* data, u32 length) {
    s32 error = 0;
    u32 bytesLeft;

    if (length == 0) {
        return 0;
    }

    bytesLeft = sizeof(buffer->data) - buffer->position;
    if (bytesLeft < length) {
        error = 0x301;
        length = bytesLeft;
    }

    if (length == 1) {
        buffer->data[buffer->position] = *(const u8*)data;
    } else {
        fn_80003488(&buffer->data[buffer->position], data, length);
    }

    buffer->position += length;
    buffer->length = buffer->position;
    return error;
}

static inline s32 TRKAppendBuffer1_ui32(TRKBuffer* buffer, const u32 data) {
    u8* bigEndianData;
    u8* byteData;
    u8 swapBuffer[sizeof(data)];

    if (gTRKBigEndian[0]) {
        bigEndianData = (u8*)&data;
    } else {
        byteData = (u8*)&data;
        bigEndianData = swapBuffer;
        bigEndianData[0] = byteData[3];
        bigEndianData[1] = byteData[2];
        bigEndianData[2] = byteData[1];
        bigEndianData[3] = byteData[0];
    }

    return TRKAppendBuffer(buffer, bigEndianData, sizeof(data));
}

// TRKReadBuffer
static inline s32 TRKReadBuffer(TRKBuffer* buffer, void* data, u32 length) {
    s32 error = 0;
    u32 bytesLeft;

    if (length == 0) {
        return 0;
    }

    bytesLeft = buffer->length - buffer->position;
    if (length > bytesLeft) {
        error = DSERR_MessageBufferReadError;
        length = bytesLeft;
    }

    fn_80003488(data, &buffer->data[buffer->position], length);
    buffer->position += length;
    return error;
}

static inline s32 TRKReadBuffer1_ui8(TRKBuffer* buffer, u8* data) {
    return TRKReadBuffer(buffer, data, sizeof(u8));
}

static inline s32 TRKReadBuffer1_ui32(TRKBuffer* buffer, u32* data) {
    s32 error;
    u8* bigEndianData;
    u8* byteData;
    u8 swapBuffer[sizeof(u32)];

    if (gTRKBigEndian[0]) {
        bigEndianData = (u8*)data;
    } else {
        bigEndianData = swapBuffer;
    }

    error = TRKReadBuffer(buffer, bigEndianData, sizeof(u32));

    if (!gTRKBigEndian[0] && error == 0) {
        byteData = (u8*)data;
        byteData[0] = bigEndianData[3];
        byteData[1] = bigEndianData[2];
        byteData[2] = bigEndianData[1];
        byteData[3] = bigEndianData[0];
    }
    return error;
}

extern s32 fn_800618C0(void);        // TRKTerminateSerialHandler
extern s32 fn_80063500(void* mutex); // TRKReleaseMutex
extern s32 fn_80063508(void* mutex); // TRKAcquireMutex
extern s32 fn_80063510(void* mutex); // TRKInitializeMutex

extern BOOL lbl_804B8090[]; // IsTRKConnected (one BOOL in .bss; unsized so it isn't addressed as small data)

extern void* memset(void* dst, int val, u32 n);

// Dolphin SDK Pad.c
typedef struct PADStatus {
    /* 0x0 */ u16 button;
    /* 0x2 */ s8 stickX;
    /* 0x3 */ s8 stickY;
    /* 0x4 */ s8 substickX;
    /* 0x5 */ s8 substickY;
    /* 0x6 */ u8 triggerLeft;
    /* 0x7 */ u8 triggerRight;
    /* 0x8 */ u8 analogA;
    /* 0x9 */ u8 analogB;
    /* 0xA */ s8 err;
} PADStatus; // size 0xC

#define PAD_CHAN0_BIT 0x80000000
#define PAD_ERR_NONE 0
#define PAD_ERR_NO_CONTROLLER -1
#define PAD_ERR_NOT_READY -2
#define PAD_ERR_TRANSFER -3
#define PAD_USE_ORIGIN 0x0080
#define PAD_ORIGIN 0x2000
#define SI_ERROR_NO_RESPONSE 0x08
extern BOOL fn_80073BE4(s32 chan); // SIIsChanBusy
extern u32 fn_80074778(s32 chan);  // SIGetStatus
#define PAD_MAX_CONTROLLERS 4

// Dolphin SDK Padclamp.c
typedef struct PADClampRegion {
    /* 0x0 */ u8 minTrigger;
    /* 0x1 */ u8 maxTrigger;
    /* 0x2 */ s8 minStick;
    /* 0x3 */ s8 maxStick;
    /* 0x4 */ s8 xyStick;
    /* 0x5 */ s8 minSubstick;
    /* 0x6 */ s8 maxSubstick;
    /* 0x7 */ s8 xySubstick;
    /* 0x8 */ s8 radStick;
    /* 0x9 */ s8 radSubstick;
} PADClampRegion; // size 0xA

extern const PADClampRegion lbl_8045D440; // ClampRegion

extern void fn_8004D770(s8* px, s8* py, s8 radius, s8 min); // ClampCircle

static inline void ClampTrigger(u8* trigger) {
    if (*trigger <= lbl_8045D440.minTrigger) {
        *trigger = 0;
    } else {
        if (lbl_8045D440.maxTrigger < *trigger) {
            *trigger = lbl_8045D440.maxTrigger;
        }
        *trigger -= lbl_8045D440.minTrigger;
    }
}

extern s32 lbl_80539C7C;         // ResettingChan
extern u32 lbl_80539C84;         // AnalogMode
extern u32 lbl_8053A5CC;         // EnabledBits
extern u32 lbl_8053A5D0;         // ResettingBits
extern u32 lbl_8053A5D8;         // WaitingBits
extern u32 lbl_8053A5DC;         // CheckingBits
extern u32 lbl_8053A5E0;         // PendingBits
extern u32 lbl_8053A5E4;         // BarrelBits
extern PADStatus lbl_804B5B60[]; // Origin
extern u32 __PADSpec;
extern u32 lbl_80539C88;         // Spec
extern void (*lbl_80539C8C)(s32 chan, PADStatus* status, u32 data[2]); // MakeStatus

#define PAD_TRIGGER_R 0x0020
#define PAD_TRIGGER_L 0x0040
#define PAD_BUTTON_A 0x0100
#define PAD_BUTTON_B 0x0200
#define PAD_BUTTON_X 0x0400
#define PAD_BUTTON_Y 0x0800
#define PAD_BUTTON_START 0x1000

#define PAD_MOTOR_STOP 0
#define PAD_MOTOR_STOP_HARD 2

#define PAD_SPEC_0 0
#define PAD_SPEC_1 1
#define PAD_SPEC_2 2
#define PAD_SPEC_3 3
#define PAD_SPEC_4 4
#define PAD_SPEC_5 5

extern u32 lbl_80539C80; // XPatchBits

static inline s8 ClampS8(s8 var, s8 org) {
    if (0 < org) {
        s8 min = (s8)(-128 + org);
        if (var < min) {
            var = min;
        }
    } else if (org < 0) {
        s8 max = (s8)(127 + org);
        if (max < var) {
            var = max;
        }
    }
    return var -= org;
}

static inline u8 ClampU8(u8 var, u8 org) {
    if (var < org) {
        var = org;
    }
    return var -= org;
}

#define SI_GC_CONTROLLER 0x09000000
#define SI_GC_WIRELESS 0x80000000
#define SI_WIRELESS_RECEIVED 0x40000000
#define SI_GC_NOMOTOR 0x20000000
#define SI_WIRELESS_IR 0x04000000
#define SI_WIRELESS_FIX_ID 0x00100000
#define SI_WIRELESS_CONT_MASK 0x00080000
#define SI_WIRELESS_LITE 0x00040000

extern u32 lbl_80539C90; // CmdReadOrigin
extern void fn_8004DDA0(s32 chan, u32 error, OSContext* context); // PADOriginUpdateCallback
extern BOOL SITransfer(s32 chan, void* output, u32 outputBytes, void* input, u32 inputBytes,
                       void (*callback)(s32 chan, u32 sr, OSContext* context), s64 delay);

extern void fn_8004EB3C(s32 chan, PADStatus* status, u32 data[2]); // SPEC0_MakeStatus
extern void fn_8004ECB0(s32 chan, PADStatus* status, u32 data[2]); // SPEC1_MakeStatus
extern void fn_8004EE24(s32 chan, PADStatus* status, u32 data[2]); // SPEC2_MakeStatus
extern u32 SIGetType(s32 chan);
extern void fn_80074808(void); // SITransferCommands

extern void fn_80044E50(s32 chan, u16 id);              // OSSetWirelessID
extern void fn_8004DB38(s32 chan);                      // UpdateOrigin
extern void fn_8004DF44(s32 chan, u32 type);            // PADTypeAndStatusCallback
extern void fn_800747F4(s32 chan, u32 command);         // SISetCommand
extern u32 fn_80074884(u32 poll);                       // SIEnablePolling
extern u32 fn_80074920(u32 poll);                       // SIDisablePolling
extern BOOL fn_80074A60(s32 chan, void* data);          // SIGetResponse
extern u32 fn_80075178(s32 chan, void (*callback)(s32 chan, u32 type)); // SIGetTypeAsync

static inline void PADEnable(s32 chan) {
    u32 chanBit;
    u32 data[2];

    chanBit = PAD_CHAN0_BIT >> chan;
    lbl_8053A5CC |= chanBit;
    fn_80074A60(chan, data);
    fn_800747F4(chan, lbl_80539C84 | 0x400000);
    fn_80074884(lbl_8053A5CC);
}

static inline void PADDisable(s32 chan) {
    BOOL enabled;
    u32 chanBit;

    enabled = OSDisableInterrupts();
    chanBit = PAD_CHAN0_BIT >> chan;
    fn_80074920(chanBit);
    lbl_8053A5CC &= ~chanBit;
    lbl_8053A5D8 &= ~chanBit;
    lbl_8053A5DC &= ~chanBit;
    lbl_8053A5E0 &= ~chanBit;
    lbl_8053A5E4 &= ~chanBit;
    fn_80044E50(chan, 0);
    OSRestoreInterrupts(enabled);
}

static inline void DoReset(void) {
    u32 chanBit;

    lbl_80539C7C = __cntlzw(lbl_8053A5D0);
    if (lbl_80539C7C == 32) {
        return;
    }

    chanBit = PAD_CHAN0_BIT >> lbl_80539C7C;
    lbl_8053A5D0 &= ~chanBit;
    memset(&lbl_804B5B60[lbl_80539C7C], 0, sizeof(PADStatus));
    fn_80075178(lbl_80539C7C, fn_8004DF44);
}

#define PAD_CHAN1_BIT 0x40000000
#define PAD_CHAN2_BIT 0x20000000
#define PAD_CHAN3_BIT 0x10000000

typedef void (*PADSamplingCallback)(void);

extern PADSamplingCallback lbl_8053A5E8; // SamplingCallback
extern BOOL lbl_8053A5EC;                // recalibrated

extern BOOL fn_80073BC4(void);                                                     // SIBusy
extern BOOL fn_800742F8(void (*handler)(s16 interrupt, OSContext* context));       // SIRegisterPollingHandler
extern BOOL fn_800743C4(void (*handler)(s16 interrupt, OSContext* context));       // SIUnregisterPollingHandler
extern BOOL fn_8004E4C0(u32 mask);                                                 // PADRecalibrate
extern void fn_8004F3C4(s16 interrupt, OSContext* context);                        // SamplingHandler
extern PADSamplingCallback fn_8004F424(PADSamplingCallback callback);              // PADSetSamplingCallback

static inline BOOL PADSync(void) {
    return lbl_8053A5D0 == 0 && lbl_80539C7C == 32 && !fn_80073BC4();
}

extern void fn_80060CA4(TRKEvent* event, s32 eventType); // TRKConstructEvent
extern s32 fn_80060CBC(TRKEvent* event);                 // TRKPostEvent
extern void fn_80065A58(void);                           // __TRK_copy_vectors
extern s32 fn_80061784(s32* bufferId, TRKBuffer** buffer); // TRKGetFreeBuffer
extern void fn_800616F4(s32 bufferId);                   // TRKReleaseBuffer
extern s32 fn_80063100(TRKBuffer* buffer, s32* replyBufferId, u32 timeout, s32 retries, BOOL readErr); // TRKRequestSend
extern void fn_80063EFC(TRKBuffer* buffer);              // TRKTargetAddExceptionInfo
extern void fn_80063F80(TRKBuffer* buffer);              // TRKTargetAddStopInfo
extern s32 fn_80065DC8(const void* bytes, u32 length);   // TRK_WriteUARTN
extern s32 fn_800613F0(TRKBuffer* buffer, const void* data, s32 length); // TRKAppendBuffer_ui8
extern TRKBuffer* TRKGetBuffer(s32 bufferId);
extern s32 TRKDispatchMessage(TRKBuffer* buffer);

// Commands handled by TRKDispatchMessage (names inferred from the SDK)
#define DSMSG_Connect 0x01
#define DSMSG_Disconnect 0x02
#define DSMSG_Reset 0x03
#define DSMSG_Versions 0x04
#define DSMSG_SupportMask 0x05
#define DSMSG_Override 0x07
#define DSMSG_ReadMemory 0x10
#define DSMSG_WriteMemory 0x11
#define DSMSG_ReadRegisters 0x12
#define DSMSG_WriteRegisters 0x13
#define DSMSG_SetOption 0x17
#define DSMSG_Continue 0x18
#define DSMSG_Step 0x19
#define DSMSG_Stop 0x1A

#define TRK_DISPATCH_ERROR 0x500

extern s32 fn_80061D7C(TRKBuffer* buffer); // TRKDoSetOption
extern s32 fn_80061E24(TRKBuffer* buffer); // TRKDoStop
extern s32 fn_80061ECC(TRKBuffer* buffer); // TRKDoStep
extern s32 fn_800620EC(TRKBuffer* buffer); // TRKDoContinue
extern s32 fn_8006219C(TRKBuffer* buffer); // TRKDoWriteRegisters
extern s32 fn_8006242C(TRKBuffer* buffer); // TRKDoReadRegisters
extern s32 fn_8006270C(TRKBuffer* buffer); // TRKDoWriteMemory
extern s32 fn_80062948(TRKBuffer* buffer); // TRKDoReadMemory
extern s32 fn_80062B8C(TRKBuffer* buffer); // TRKDoSupportMask
extern s32 fn_80062B94(TRKBuffer* buffer); // TRKDoVersions
extern s32 fn_80062B9C(TRKBuffer* buffer); // TRKDoOverride
extern s32 fn_80062BF4(TRKBuffer* buffer); // TRKDoReset
extern s32 fn_80062C4C(TRKBuffer* buffer); // TRKDoDisconnect
extern s32 fn_80062CC4(TRKBuffer* buffer); // TRKDoConnect
extern void TRKGetInput(void);
extern s32 TRKTargetInterrupt(TRKEvent* event);
extern s32 TRKTargetSupportRequest(void);
extern BOOL TRKGetNextEvent(TRKEvent* event);
extern void TRKDestructEvent(TRKEvent* event);
extern volatile u8* gTRKInputPendingPtr[]; // one pointer in .bss; unsized so it isn't addressed as small data

// Debugger's state (field names inferred)
typedef struct TRKState {
    /* 0x00 */ u32 gpr[32];
    /* 0x80 */ u32 lr;
    /* 0x84 */ u32 ctr;
    /* 0x88 */ u32 xer;
    /* 0x8C */ u32 msr;
    /* 0x90 */ u32 dar;
    /* 0x94 */ u32 dsisr;
    /* 0x98 */ BOOL stopped;
    /* 0x9C */ BOOL inputActivated;
    /* 0xA0 */ void* inputPendingPtr;
} TRKState; // size 0xA4

extern TRKState gTRKState;

// Debugger's communication device (field names inferred from the udp_cc_* / ddh_cc_* / gdev_cc_* functions)
typedef struct DBCommTable {
    /* 0x00 */ s32 (*initialize)(void* inputPendingPtr, void* callback);
    /* 0x04 */ s32 (*initInterrupts)(void);
    /* 0x08 */ s32 (*shutdown)(void);
    /* 0x0C */ s32 (*peek)(void);
    /* 0x10 */ s32 (*read)(void* data, u32 size);
    /* 0x14 */ s32 (*write)(const void* data, u32 size);
    /* 0x18 */ s32 (*open)(void);
    /* 0x1C */ s32 (*close)(void);
    /* 0x20 */ s32 (*preContinue)(void);
    /* 0x24 */ s32 (*postStop)(void);
} DBCommTable; // size 0x28

extern DBCommTable gDBCommTable;

#define HARDWARE_AMC_DDH 0
#define HARDWARE_GDEV 1
#define HARDWARE_BBA 2

extern s32 udp_cc_initialize(void* inputPendingPtr, void* callback);
extern s32 udp_cc_shutdown(void);
extern s32 udp_cc_open(void);
extern s32 udp_cc_close(void);
extern s32 udp_cc_read(void* data, u32 size);
extern s32 udp_cc_write(const void* data, u32 size);
extern s32 udp_cc_peek(void);
extern s32 udp_cc_pre_continue(void);
extern s32 udp_cc_post_stop(void);

extern BOOL Hu_IsStub(void);
extern s32 gdev_cc_initialize(void* inputPendingPtr, void* callback);
extern s32 gdev_cc_shutdown(void);
extern s32 gdev_cc_open(void);
extern s32 gdev_cc_close(void);
extern s32 gdev_cc_read(void* data, u32 size);
extern s32 gdev_cc_write(const void* data, u32 size);
extern s32 gdev_cc_peek(void);
extern s32 gdev_cc_pre_continue(void);
extern s32 gdev_cc_post_stop(void);
extern s32 gdev_cc_initinterrupts(void);

extern BOOL AMC_IsStub(void);
extern s32 ddh_cc_initialize(void* inputPendingPtr, void* callback);
extern s32 ddh_cc_shutdown(void);
extern s32 ddh_cc_open(void);
extern s32 ddh_cc_close(void);
extern s32 ddh_cc_read(void* data, u32 size);
extern s32 ddh_cc_write(const void* data, u32 size);
extern s32 ddh_cc_peek(void);
extern s32 ddh_cc_pre_continue(void);
extern s32 ddh_cc_post_stop(void);
extern s32 ddh_cc_initinterrupts(void);

extern u8 TRK_Use_BBA[]; // one u8 in .bss; unsized so it isn't addressed as small data
extern const char lbl_8045D9D4[]; // "%s\n"

#define DSMSG_NotifyException 0x91
#define DSMSG_NotifyStopped 0x90
#define DS_CWDSException 0x702
#define DS_UnsupportedError 0x703
#define DSSTEP_IntoCount 0x00
#define DSSTEP_IntoRange 0x01
#define DSSTEP_OverCount 0x10
#define DSSTEP_OverRange 0x11
#define DSREPLY_ParameterError 0x11

extern u32 fn_80063D88(void);                                            // TRKTargetGetPC
extern s32 fn_80063D98(u32 rangeStart, u32 rangeEnd, BOOL stepOver);     // TRKTargetStepOutOfRange
extern s32 fn_80063E50(s32 count, BOOL stepOver);                        // TRKTargetSingleStep

#define MSR_SE 0x400 // single-step trace enable

// Debugged program's registers (field names inferred)
typedef struct TRKCPUState {
    /* 0x000 */ u32 gpr[32];
    /* 0x080 */ u32 pc;
    /* 0x084 */ u8 unk_0x84[0x1A8 - 0x84];
    /* 0x1A8 */ u32 sr[16]; // first of the "extended 1" registers
    /* 0x1E8 */ u32 tbl;
    /* 0x1EC */ u32 tbu;
    /* 0x1F0 */ u8 unk_0x1F0[0x1F8 - 0x1F0];
    /* 0x1F8 */ u32 msr;
    /* 0x1FC */ u8 unk_0x1FC[0x238 - 0x1FC];
    /* 0x238 */ u32 dbat3u;
    /* 0x23C */ u8 unk_0x23C[0x278 - 0x23C];
    /* 0x278 */ u32 dec;
    /* 0x27C */ u8 unk_0x27C[0x2F8 - 0x27C];
    /* 0x2F8 */ u32 exceptionID;
} TRKCPUState;

// Registers to restore when the program resumes (names inferred)
typedef struct TRKRestoreFlags {
    /* 0x0 */ u8 tbr;
    /* 0x1 */ u8 dec;
    /* 0x2 */ u8 unk_0x2[7];
} TRKRestoreFlags; // size 0x9

extern TRKRestoreFlags gTRKRestoreFlags;

typedef struct TRKStepStatus {
    /* 0x00 */ BOOL active;
    /* 0x04 */ s32 type;
    /* 0x08 */ u32 count;
    /* 0x0C */ u32 rangeStart;
    /* 0x10 */ u32 rangeEnd;
} TRKStepStatus; // size 0x14

typedef struct TRKExceptionStatus {
    /* 0x0 */ u32 pc;
    /* 0x4 */ u32 unk_0x4;
    /* 0x8 */ u16 exceptionID;
    /* 0xA */ u8 unk_0xA[0x2];
    /* 0xC */ u8 inTRK;
    /* 0xD */ u8 exceptionDetected;
} TRKExceptionStatus; // size 0x10

// Exception notification sent to the debugger (names inferred)
typedef struct ExceptionNotify {
    /* 0x00 */ u32 length;
    /* 0x04 */ u8 commandID;
    /* 0x05 */ u8 unk_0x5[3];
    /* 0x08 */ u32 pc;
    /* 0x0C */ u32 instruction;
    /* 0x10 */ u32 exceptionID;
    /* 0x14 */ u8 unk_0x14[0x2C];
} ExceptionNotify; // size 0x40

extern TRKCPUState gTRKCPUState;
extern TRKStepStatus lbl_80497A0C; // gTRKStepStatus
extern TRKExceptionStatus gTRKExceptionStatus_804979FC;
extern s32 fn_80064DF0(u32* instruction, u32 address); // TRKTargetReadInstruction
extern s32 fn_80064E3C(void* data, u32 start, u32* length, s32 accessOptions, BOOL read); // TRKTargetAccessMemory
extern s32 fn_80061084(TRKBuffer* buffer, u32* data, s32 count);       // TRKReadBuffer_ui32
extern s32 fn_800612F4(TRKBuffer* buffer, const u32* data, s32 count); // TRKAppendBuffer_ui32
extern u32 fn_800636A0(void);                                          // __TRK_get_MSR
extern u32 fn_80065B84(u32 address);                                   // TRKTargetTranslate
extern s32 fn_80064F88(u32 address, u32 length, s32 accessType);       // TRKValidMemory32
extern void fn_800635B0(void* address, u32 length);                    // TRK_flush_cache
extern void fn_800636B0(void* dst, const void* src, u32 n, u32 dstMSR, u32 srcMSR); // TRK_ppc_memcpy

#define VALIDMEM_Readable 0
#define VALIDMEM_Writeable 1

// Address range the debugger may access (names inferred)
typedef struct TRKMemRange {
    /* 0x0 */ u32 start;
    /* 0x4 */ u32 end;
    /* 0x8 */ BOOL readable;
    /* 0xC */ BOOL writeable;
} TRKMemRange; // size 0x10

extern const TRKMemRange lbl_8045D928[1]; // gTRKMemMap

#define MSR_DR 0x10 // data address translation

extern u32 lbl_804B8618[]; // one u32 in .bss; unsized so it isn't addressed as small data
extern u32 lbl_80497A20[15]; // TRK_ISR_OFFSETS
extern u8 gTRKInterruptVectorTable[];

// Body of fn_80065B84 (TRKTargetTranslate), which the original also inlines into functions placed before it
static inline u32 TRKTranslateAddress(u32 address) {
    if (address >= lbl_804B8618[0] && address < lbl_804B8618[0] + 0x4000 && (gTRKCPUState.dbat3u & 3) != 0) {
        return address;
    }

    if (address >= 0x7E000000 && address <= 0x80000000) {
        return address;
    }

    return (address & 0x3FFFFFFF) | 0x80000000;
}

static inline void TRKCopyVector(u32 offset) {
    void* dst = (void*)TRKTranslateAddress(offset);

    fn_80003488(dst, gTRKInterruptVectorTable + offset, 0x100);
    fn_800635B0(dst, 0x100);
}

#define DS_InvalidMemory 0x700
#define DS_InvalidRegister 0x701
#define DS_InvalidProcessID 0x704
#define DS_InvalidThreadID 0x705
#define DS_OsError 0x706
#define DSREPLY_NoError 0x00
#define DSREPLY_Error 0x01
#define DSREPLY_OsError 0x20
#define DSREPLY_InvalidProcessID 0x21
#define DSREPLY_InvalidThreadID 0x22
#define DSREPLY_PacketSizeError 0x02
#define DSREPLY_CWDSError 0x03
#define DSREPLY_UnsupportedOptionError 0x12
#define DSREPLY_InvalidMemoryRange 0x13
#define DSREPLY_InvalidRegisterRange 0x14
#define DSREPLY_CWDSException 0x15

// Register groups of the read / write registers commands (names inferred)
#define DSREG_Default 0
#define DSREG_FP 1
#define DSREG_Extended1 2
#define DSREG_Extended2 3

// Option bits of the read / write memory commands (names inferred)
#define DSMEM_Invalid 0x02
#define DSMEM_UserView 0x08
#define DSMEM_ARAM 0x40

extern s32 fn_80063A7C(u32 data, u32 start, u32* length, BOOL read); // TRKTargetAccessARAM
extern s32 fn_80061040(TRKBuffer* buffer);                           // TRKMessageSend

// Name from its trace message
static inline s32 TRKSendACK(TRKBuffer* buffer) {
    s32 error;

    MWTRACE(1, "SendACK : Calling MessageSend\n");
    error = fn_80061040(buffer);
    MWTRACE(1, "MessageSend err : %ld\n", error);
    return error;
}

extern s32 fn_80064CFC(u32 firstRegister, u32 lastRegister, TRKBuffer* buffer, u32* length, BOOL read); // TRKTargetAccessDefault
extern s32 fn_800647F0(u32 firstRegister, u32 lastRegister, TRKBuffer* buffer, u32* length, BOOL read); // TRKTargetAccessFP
extern s32 fn_80064680(u32 firstRegister, u32 lastRegister, TRKBuffer* buffer, u32* length, BOOL read); // TRKTargetAccessExtended1
extern s32 fn_80064248(u32 firstRegister, u32 lastRegister, TRKBuffer* buffer, u32* length, BOOL read); // TRKTargetAccessExtended2
extern s32 fn_8006120C(TRKBuffer* buffer, u64* data);                                                   // TRKReadBuffer1_ui64
extern s32 fn_80061458(TRKBuffer* buffer, u64 data);                                                    // TRKAppendBuffer1_ui64

extern u32 lbl_804B8604[4]; // TRKvalue128_temp

#define SPR_GQR0 912
#define SPR_HID2 920

// Instructions of the functions built to access special registers
#define INSTR_NOP 0x60000000
#define INSTR_BLR 0x4E800020
#define INSTR_STW(rS, offset, rA) (0x90000000 | (rS) << 21 | (rA) << 16 | (offset))
#define INSTR_LWZ(rD, offset, rA) (0x80000000 | (rD) << 21 | (rA) << 16 | (offset))
#define INSTR_MFSPR(rD, spr) (0x7C0002A6 | (rD) << 21 | ((spr) & 0x1F) << 16 | ((spr) & 0x3E0) << 6)
#define INSTR_MTSPR(spr, rS) (0x7C0003A6 | (rS) << 21 | ((spr) & 0x1F) << 16 | ((spr) & 0x3E0) << 6)
#define INSTR_PSQ_L(frD, offset, rA) (0xE0000000 | (frD) << 21 | (rA) << 16 | (offset))
#define INSTR_PSQ_ST(frS, offset, rA) (0xF0000000 | (frS) << 21 | (rA) << 16 | (offset))

typedef void (*TRKAccessFunc)(void* value, void* temp);

static inline s32 TRKPPCAccessSpecialReg(void* value, u32* accessFunc, BOOL read) {
    fn_800635B0((void*)(u32)accessFunc, sizeof(u32) * 10);
    ((TRKAccessFunc)accessFunc)(value, lbl_804B8604);
    return DSREPLY_NoError;
}

static inline s32 TRKPPCAccessSPR(void* value, u32 spr, BOOL read) {
    u32 accessFunc[10] = {INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP,
                          INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP};

    if (read) {
        accessFunc[0] = INSTR_MFSPR(4, spr);
        accessFunc[1] = INSTR_STW(4, 0, 3);
    } else {
        accessFunc[0] = INSTR_LWZ(4, 0, 3);
        accessFunc[1] = INSTR_MTSPR(spr, 4);
    }
    accessFunc[9] = INSTR_BLR;

    return TRKPPCAccessSpecialReg(value, accessFunc, read);
}

static inline s32 TRKPPCAccessPairedSingleRegister(void* value, u32 psr, BOOL read) {
    u32 accessFunc[10] = {INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP,
                          INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP};

    if (read) {
        accessFunc[0] = INSTR_PSQ_ST(psr, 0, 3);
    } else {
        accessFunc[0] = INSTR_PSQ_L(psr, 0, 3);
    }
    accessFunc[9] = INSTR_BLR;

    return TRKPPCAccessSpecialReg(value, accessFunc, read);
}

extern s32 fn_80063B50(void);         // TRKTargetStop
extern s32 TRKInitializeNub(void);
extern s32 TRKInitializeEventQueue(void);
extern s32 TRKInitializeMessageBuffers(void);
extern s32 TRKInitializeDispatcher(void);
extern s32 TRKInitializeSerialHandler(void);
extern s32 TRKInitializeTarget(void);
extern s32 TRKInitializeIntDrivenUART(u32 baudRate, u32 unk1, u32 unk2, void* inputPendingPtr);
extern void TRKTargetSetInputPendingPtr(void* ptr);
extern void InitializeProgramEndTrap(void);
extern void usr_put_initialize(void);

static inline s32 TRKInitializeEndian(void) {
    s32 result = 0;
    u8 bendian[4];
    u32 load;

    gTRKBigEndian[0] = TRUE;

    bendian[0] = 0x12;
    bendian[1] = 0x34;
    bendian[2] = 0x56;
    bendian[3] = 0x78;

    load = *(u32*)bendian;

    if (load == 0x12345678) {
        gTRKBigEndian[0] = TRUE;
    } else if (load == 0x78563412) {
        gTRKBigEndian[0] = FALSE;
    } else {
        result = 1;
    }
    return result;
}
extern s32 TRK_mainError_804B8620[]; // one s32 in .bss; unsized so it isn't addressed as small data
#define PPC_EXCEPTION_PROGRAM 0x700
#define PPC_EXCEPTION_TRACE 0xD00
#define TRK_SUPPORT_TRAP 0x0FE00000 // trap instruction that asks the debugger for support (twui r0, 0)
extern void fn_800656EC(u32 data, u32 start, u32* length); // TRK__write_aram
extern void fn_800658D8(u32 data, u32 start, u32* length); // TRK__read_aram

extern BOOL TRKTargetStopped(void);
extern s32 TRKTargetContinue(void);
extern void TRKTargetSetStopped(BOOL stopped);
extern void UnreserveEXI2Port(void);
extern void ReserveEXI2Port(void);
extern void TRKSwapAndGo(void);
#define DSMSG_WriteFile 0xD0
#define DSMSG_ReadFile 0xD1
extern u8 fn_80065230(s32 command, u32 handle, u32* length, void* buffer); // TRKAccessFile
extern u8 fn_80065240(s32 command, u32 handle);          // TRKCloseFile
extern void TRKLoadContext(OSContext* context, u32 exception);
extern u8 lbl_804B8630[];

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

s32 PPCMfmsr(void) {
    return M2C_ERROR(/* unknown instruction: mfmsr $r3 */);
}

extern OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler);
extern void DMAErrorHandler(OSError error, OSContext* context, ...);
extern void OSSwitchFPUContext(__OSException exception, OSContext* context);
extern int vprintf(const char* format, va_list args);
void PPCMtmsr(u32 newMSR) {
    M2C_ERROR(/* unknown instruction: mtmsr $r3 */);
}

s32 PPCMfhid0(void) {
    return M2C_ERROR(/* unknown instruction: mfspr $r3, HID0 */);
}

void fn_8003F628(u32 hid0) {
    M2C_ERROR(/* unknown instruction: mtspr HID0, $r3 */);
}

u32 PPCMffpscr(void) {
    register f64 fpscr;
    union {
        f64 f;
        struct {
            u32 pad;
            u32 fpscr;
        } u;
    } m;

    fpscr = __mffs();
    m.f = fpscr;
    return m.u.fpscr;
}

void PPCMtfpscr(u32 newFPSCR) {
    union {
        f64 f;
        struct {
            u32 pad;
            u32 fpscr;
        } u;
    } m;

    m.u.pad = 0;
    m.u.fpscr = newFPSCR;
    __setflm(m.f);
}

#pragma auto_inline off /* PPCArch.c: OS.c, a separate file, calls this */
void PPCDisableSpeculation(void) {
    fn_8003F628(PPCMfhid0() | 0x200);
}
#pragma auto_inline reset

void DBInit(void) {
    __DBInterface = (DBInterface*)OSPhysicalToCached(0x40);
    *(u32*)OSPhysicalToCached(0x48) = (u32)OSPhysicalToCached(__DBExceptionDestination);
    DBVerbose = TRUE;
}

void fn_8003F74C(void) {
    u32* contextAddr = (u32*)OS_CURRENT_CONTEXT_PADDR;
    OSContext* context = OSPhysicalToCached(*contextAddr);

    OSReport("DBExceptionDestination\n");
    OSDumpContext(context);
    PPCHalt();
}

BOOL __DBIsExceptionMarked(__OSException exception) {
    u32 mask = 1 << exception;

    return __DBInterface->exceptionMask & mask;
}

void DBPrintf(char* str, ...) {
}

extern BOOL DBVerbose;
extern void __DBExceptionDestination(void);
extern OSBootInfo* BootInfo_8053A3D0;

// Dolphin SDK OS.c (OSInit)
#define OS_BI2_DEBUGFLAG_OFFSET 0xC
#define OS_BI2_PADSPEC_OFFSET 0x24

// OS.c's drive inquiry .bss, addressed from its first symbol
typedef struct OSDriveBss {
    /* 0x00 */ DVDDriveInfo DriveInfo;
    /* 0x20 */ DVDCommandBlock DriveBlock;
} OSDriveBss;

#define OS_DRIVE_BSS ((OSDriveBss*)&DriveInfo_804B4D00)

extern BOOL AreWeInitialized_8053A3F0;
extern u32* BI2DebugFlag_8053A3D4;
extern u32 BI2DebugFlagHolder_8053A3D8;
extern u32 __PADSpec;
extern BOOL __OSInIPL;
extern BOOL __OSIsGcam;
extern const char* __OSVersion;
extern u8 __ArenaLo[];
extern u8 __ArenaHi[];

extern void PPCMtmmcr0(u32 newMmcr0);
extern void PPCMtmmcr1(u32 newMmcr1);
extern void PPCMtpmc1(u32 newPmc1);
extern void PPCMtpmc2(u32 newPmc2);
extern void PPCMtpmc3(u32 newPmc3);
extern void PPCMtpmc4(u32 newPmc4);
extern void PPCSetFpNonIEEEMode(void);
extern u32 PPCMfhid2(void);
extern void PPCMthid2(u32 newHid2);

extern s32 OSGetArenaHi(void);
extern s32 OSGetArenaLo(void);
extern void OSSetArenaHi(s32 newHi);
extern void OSSetArenaLo(s32 newLo);
extern void OSExceptionInit(void);
extern void ClearArena(void);
extern void InquiryCallback(s32 result, DVDCommandBlock* block);
extern void __OSInitSystemCall(void);
extern void __OSModuleInit(void);
extern void __OSInterruptInit(void);
extern void __OSResetSWInterruptHandler(s16 interrupt, OSContext* context);
extern void __OSContextInit(void);
extern void __OSCacheInit(void);
extern void __OSInitSram(void);
extern void __OSThreadInit(void);
extern void __OSInitAudioSystem(void);
extern void __OSInitMemoryProtection(void);
extern void EXIInit(void);
extern void SIInit(void);
extern void DVDInit(void);
extern BOOL DVDInquiryAsync(DVDCommandBlock* block, DVDDriveInfo* info, DVDCBCallback callback);
extern void EnableMetroTRKInterrupts(void);

u32 fn_8003F938(void) {
    u32 consoleType;

    if (BootInfo_8053A3D0 == NULL || (consoleType = BootInfo_8053A3D0->consoleType) == 0) {
        consoleType = 0x10000002;
    }
    return consoleType;
}

#define OS_DBINTEGRATOR_PADDR 0x60
#define OS_EXCEPTIONTABLE_PADDR 0x3000
#define OS_EXCEPTION_MAX 15
#define PPC_NOP 0x60000000

extern u32* BI2DebugFlag_8053A3D4;

// Labels inside the asm handlers of OS.c
extern void __OSEVStart(void);
extern void __OSEVEnd(void);
extern void __OSEVSetNumber(void);
extern void __OSDBINTSTART(void);
extern void __OSDBINTEND(void);
extern void __OSDBJUMPEND(void);
extern void __DBVECTOR(void);

extern void DCFlushRangeNoSync(void* addr, u32 length);
extern void ICInvalidateRange(u8* addr, u32 nBytes);
extern void OSDefaultExceptionHandler(__OSException exception, OSContext* context);

static u32 __OSExceptionLocations[OS_EXCEPTION_MAX] = {
    0x0100, 0x0200, 0x0300, 0x0400, 0x0500, 0x0600, 0x0700, 0x0800,
    0x0900, 0x0C00, 0x0D00, 0x0F00, 0x1300, 0x1400, 0x1700,
};

extern u32 __OSSavedRegionStart;
extern u32 __OSSavedRegionEnd;
u32 OSGetResetCode(void);
s32 OSGetArenaHi(void);
s32 OSGetTick(void);
s32 OSGetArenaLo(void);
#pragma dont_inline on
void ClearArena(void) {
    if (OSGetResetCode() != 0x80000000) {
        __OSSavedRegionStart = 0;
        __OSSavedRegionEnd = 0;
        memset((void*)OSGetArenaLo(), 0, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
        return;
    }

    __OSSavedRegionStart = *(u32*)0x812FDFF0;
    __OSSavedRegionEnd = *(u32*)0x812FDFEC;
    if (__OSSavedRegionStart == 0) {
        memset((void*)OSGetArenaLo(), 0, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
        return;
    }

    if ((u32)OSGetArenaLo() < __OSSavedRegionStart) {
        if ((u32)OSGetArenaHi() <= __OSSavedRegionStart) {
            memset((void*)OSGetArenaLo(), 0, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
            return;
        }

        memset((void*)OSGetArenaLo(), 0, __OSSavedRegionStart - (u32)OSGetArenaLo());
        if ((u32)OSGetArenaHi() > __OSSavedRegionEnd) {
            memset((void*)__OSSavedRegionEnd, 0, (u32)OSGetArenaHi() - __OSSavedRegionEnd);
        }
    }
}
#pragma dont_inline reset

void InquiryCallback(s32 result, DVDCommandBlock* block) {
    switch (block->state) {
    case 0:
        __OSDeviceCode = DriveInfo_804B4D00.deviceCode | 0x8000;
        break;
    default:
        __OSDeviceCode = 1;
        break;
    }
}

void OSInit(void) {
    u32 consoleType;
    void* bi2StartAddr;

    if (AreWeInitialized_8053A3F0 == FALSE) {
        AreWeInitialized_8053A3F0 = TRUE;

        __OSStartTime = __OSGetSystemTime();
        OSDisableInterrupts();

        PPCMtmmcr0(0);
        PPCMtmmcr1(0);
        PPCMtpmc1(0);
        PPCMtpmc2(0);
        PPCMtpmc3(0);
        PPCMtpmc4(0);
        PPCDisableSpeculation();
        PPCSetFpNonIEEEMode();

        BI2DebugFlag_8053A3D4 = NULL;
        BootInfo_8053A3D0 = (OSBootInfo*)OSPhysicalToCached(0);
        __DVDLongFileNameFlag = 0;

        bi2StartAddr = *(void**)OSPhysicalToCached(0xF4);
        if (bi2StartAddr != NULL) {
            BI2DebugFlag_8053A3D4 = (u32*)((u8*)bi2StartAddr + OS_BI2_DEBUGFLAG_OFFSET);
            __PADSpec = *(u32*)((u8*)bi2StartAddr + OS_BI2_PADSPEC_OFFSET);
            *(u8*)OSPhysicalToCached(0x30E8) = *BI2DebugFlag_8053A3D4;
            *(u8*)OSPhysicalToCached(0x30E9) = __PADSpec;
        } else if (((OSBootInfo*)OSPhysicalToCached(0))->arenaHi != NULL) {
            BI2DebugFlagHolder_8053A3D8 = *(u8*)OSPhysicalToCached(0x30E8);
            BI2DebugFlag_8053A3D4 = &BI2DebugFlagHolder_8053A3D8;
            __PADSpec = *(u8*)OSPhysicalToCached(0x30E9);
        }

        __DVDLongFileNameFlag = 1;

        OSSetArenaLo((s32)(BootInfo_8053A3D0->arenaLo == NULL ? __ArenaLo : BootInfo_8053A3D0->arenaLo));
        if (BootInfo_8053A3D0->arenaLo == NULL && BI2DebugFlag_8053A3D4 != NULL && *BI2DebugFlag_8053A3D4 < 2) {
            OSSetArenaLo(ROUND_UP_32(_stack_addr));
        }
        OSSetArenaHi((s32)(BootInfo_8053A3D0->arenaHi == NULL ? __ArenaHi : BootInfo_8053A3D0->arenaHi));

        OSExceptionInit();
        __OSInitSystemCall();
        OSInitAlarm();
        __OSModuleInit();
        __OSInterruptInit();
        __OSSetInterruptHandler(22, __OSResetSWInterruptHandler);
        __OSContextInit();
        __OSCacheInit();
        EXIInit();
        SIInit();
        __OSInitSram();
        __OSThreadInit();
        __OSInitAudioSystem();

        PPCMthid2(PPCMfhid2() & ~0x40000000);
        if (!__OSInIPL) {
            __OSInitMemoryProtection();
        }

        OSReport("\nDolphin OS\n");
        OSReport("Kernel built : %s %s\n", "Jul 23 2003", "11:27:16");
        OSReport("Console Type : ");

        consoleType = fn_8003F938();
        switch (consoleType & 0xF0000000) {
        case 0x00000000:
            OSReport("Retail %d\n", consoleType);
            break;
        case 0x10000000:
        case 0x20000000:
            switch (consoleType & 0x0FFFFFFF) {
            case 0x10000000:
                OSReport("Mac Emulator\n");
                break;
            case 0x10000001:
                OSReport("PC Emulator\n");
                break;
            case 0x10000002:
                OSReport("EPPC Arthur\n");
                break;
            case 0x10000003:
                OSReport("EPPC Minnow\n");
                break;
            default:
                OSReport("Development HW%d (%08x)\n", (consoleType & 0x0FFFFFFF) - 3, consoleType);
                break;
            }
            break;
        default:
            OSReport("%08x\n", consoleType);
            break;
        }

        OSReport("Memory %d MB\n", BootInfo_8053A3D0->memorySize >> 20);
        OSReport("Arena : 0x%x - 0x%x\n", OSGetArenaLo(), OSGetArenaHi());
        OSRegisterVersion(__OSVersion);

        if (BI2DebugFlag_8053A3D4 != NULL && *BI2DebugFlag_8053A3D4 >= 2) {
            EnableMetroTRKInterrupts();
        }

        ClearArena();
        OSEnableInterrupts();

        if (!__OSInIPL) {
            DVDInit();
            if (__OSIsGcam) {
                __OSDeviceCode = 0x9000;
            } else {
                DCInvalidateRange(&DriveInfo_804B4D00, sizeof(DVDDriveInfo));
                DVDInquiryAsync(&OS_DRIVE_BSS->DriveBlock, &DriveInfo_804B4D00, InquiryCallback);
            }
        }
    }
}

extern __OSExceptionHandler __OSSetExceptionHandler(__OSException exception, __OSExceptionHandler handler);
#pragma dont_inline on
#pragma use_lmw_stmw on
void OSExceptionInit(void) {
    __OSException exception;
    void* destAddr;
    u32* opCodeAddr;
    u32 oldOpCode;
    u8* handlerStart;
    u32 handlerSize;

    opCodeAddr = (u32*)__OSEVSetNumber;
    oldOpCode = *opCodeAddr;
    handlerStart = (u8*)__OSEVStart;
    handlerSize = (u32)((u8*)__OSEVEnd - (u8*)__OSEVStart);

    destAddr = OSPhysicalToCached(OS_DBINTEGRATOR_PADDR);
    if (*(u32*)destAddr == 0) {
        DBPrintf("Installing OSDBIntegrator\n");
        memcpy(destAddr, (void*)__OSDBINTSTART, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
        DCFlushRangeNoSync(destAddr, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
        __sync();
        ICInvalidateRange(destAddr, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
    }

    for (exception = 0; exception < OS_EXCEPTION_MAX; exception++) {
        if (BI2DebugFlag_8053A3D4 != NULL && *BI2DebugFlag_8053A3D4 >= 2 && __DBIsExceptionMarked(exception)) {
            DBPrintf(">>> OSINIT: exception %d commandeered by TRK\n", exception);
            continue;
        }

        *opCodeAddr = oldOpCode | exception;

        if (__DBIsExceptionMarked(exception)) {
            DBPrintf(">>> OSINIT: exception %d vectored to debugger\n", exception);
            memcpy((void*)__DBVECTOR, (void*)__OSDBINTEND, (u32)__OSDBJUMPEND - (u32)__OSDBINTEND);
        } else {
            u32* ops = (u32*)__DBVECTOR;
            u32 cb;

            for (cb = 0; cb < (u32)__OSDBJUMPEND - (u32)__OSDBINTEND; cb += sizeof(u32)) {
                *ops++ = PPC_NOP;
            }
        }

        destAddr = OSPhysicalToCached(__OSExceptionLocations[exception]);
        memcpy(destAddr, handlerStart, handlerSize);
        DCFlushRangeNoSync(destAddr, handlerSize);
        __sync();
        ICInvalidateRange(destAddr, handlerSize);
    }

    OSExceptionTable_8053A3F4 = OSPhysicalToCached(OS_EXCEPTIONTABLE_PADDR);
    for (exception = 0; exception < OS_EXCEPTION_MAX; exception++) {
        __OSSetExceptionHandler(exception, OSDefaultExceptionHandler);
    }

    *opCodeAddr = oldOpCode;
    DBPrintf("Exceptions initialized...\n");
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

__OSExceptionHandler __OSSetExceptionHandler(__OSException exception, __OSExceptionHandler handler) {
    __OSExceptionHandler* entry = &OSExceptionTable_8053A3F4[exception];
    __OSExceptionHandler oldHandler = *entry;

    *entry = handler;
    return oldHandler;
}

__OSExceptionHandler __OSGetExceptionHandler(__OSException exception) {
    __OSExceptionHandler* table = OSExceptionTable_8053A3F4;

    return table[exception];
}

u32 fn_800402BC(void) {
    volatile u32* regs = (volatile u32*)0xCC006000;
    return regs[9] & 0xFF;
}

#pragma auto_inline off /* OS.c: other SDK files call this */
void OSRegisterVersion(const char* id) {
    OSReport("%s\n", id);
}
#pragma auto_inline reset

extern void OSRegisterResetFunction(OSResetFunctionInfo* info);
#pragma auto_inline off /* OSAlarm.c: dvdlow.c, a separate file, calls these */
void OSInitAlarm(void) {
    if (__OSGetExceptionHandler(OS_EXCEPTION_DECREMENTER) != DecrementerExceptionHandler) {
        AlarmQueue_8053A410.head = AlarmQueue_8053A410.tail = NULL;
        __OSSetExceptionHandler(OS_EXCEPTION_DECREMENTER, DecrementerExceptionHandler);
        OSRegisterResetFunction(&ResetFunctionInfo_804957F0);
    }
}

extern u16 lbl_80539C18;
extern void PPCMtdec(u32 newDec);

static inline void SetTimer(OSAlarm* alarm) {
    s64 delta = alarm->fire - __OSGetSystemTime();

    if (delta < 0) {
        PPCMtdec(0);
    } else if (delta < 0x80000000) {
        PPCMtdec((u32)delta);
    } else {
        PPCMtdec(0x7FFFFFFF);
    }
}

void OSCreateAlarm(OSAlarm* alarm) {
    alarm->handler = NULL;
    alarm->tag = 0;
}

#pragma use_lmw_stmw on
void InsertAlarm(OSAlarm* alarm, s64 fire, void (*handler)(OSAlarm* alarm, OSContext* context)) {
    OSAlarm* next;
    OSAlarm* prev;

    if (0 < alarm->period) {
        s64 time = __OSGetSystemTime();

        fire = alarm->start;
        if (alarm->start < time) {
            fire += alarm->period * ((time - alarm->start) / alarm->period + 1);
        }
    }

    alarm->handler = handler;
    alarm->fire = fire;

    for (next = AlarmQueue_8053A410.head; next != NULL; next = next->next) {
        if (next->fire <= fire) {
            continue;
        }

        alarm->prev = next->prev;
        next->prev = alarm;
        alarm->next = next;
        prev = alarm->prev;
        if (prev != NULL) {
            prev->next = alarm;
        } else {
            AlarmQueue_8053A410.head = alarm;
            SetTimer(alarm);
        }
        return;
    }

    alarm->next = NULL;
    prev = AlarmQueue_8053A410.tail;
    AlarmQueue_8053A410.tail = alarm;
    alarm->prev = prev;
    if (prev != NULL) {
        prev->next = alarm;
    } else {
        AlarmQueue_8053A410.head = AlarmQueue_8053A410.tail = alarm;
        SetTimer(alarm);
    }
}
#pragma use_lmw_stmw reset

extern void InsertAlarm(OSAlarm* alarm, s64 fire, void (*handler)(OSAlarm* alarm, OSContext* context));
extern BOOL fn_8004B0AC(OSAlarm* alarm);
extern void fn_8004061C(OSAlarm* alarm);
void OSSetAlarm(OSAlarm* alarm, s64 tick, void (*handler)(OSAlarm* alarm, OSContext* context)) {
    BOOL enabled = OSDisableInterrupts();

    alarm->period = 0;
    InsertAlarm(alarm, __OSGetSystemTime() + tick, handler);
    OSRestoreInterrupts(enabled);
}

void fn_8004061C(OSAlarm* alarm) {
    OSAlarm* next;
    BOOL enabled;

    enabled = OSDisableInterrupts();

    if (alarm->handler == NULL) {
        OSRestoreInterrupts(enabled);
        return;
    }

    next = alarm->next;
    if (next == NULL) {
        AlarmQueue_8053A410.tail = alarm->prev;
    } else {
        next->prev = alarm->prev;
    }

    if (alarm->prev != NULL) {
        alarm->prev->next = next;
    } else {
        AlarmQueue_8053A410.head = next;
        if (next != NULL) {
            SetTimer(next);
        }
    }

    alarm->handler = NULL;
    OSRestoreInterrupts(enabled);
}

extern void __OSReschedule(void);
void DecrementerExceptionCallback(__OSException exception, OSContext* context) {
    OSAlarm* alarm;
    OSAlarm* next;
    void (*handler)(OSAlarm* alarm, OSContext* context);
    s64 time;
    OSContext exceptionContext;

    time = __OSGetSystemTime();
    alarm = AlarmQueue_8053A410.head;
    if (alarm == NULL) {
        OSLoadContext(context);
    }

    if (time < alarm->fire) {
        SetTimer(alarm);
        OSLoadContext(context);
    }

    next = alarm->next;
    AlarmQueue_8053A410.head = next;
    if (next == NULL) {
        AlarmQueue_8053A410.tail = NULL;
    } else {
        next->prev = NULL;
    }

    handler = alarm->handler;
    alarm->handler = NULL;
    if (0 < alarm->period) {
        InsertAlarm(alarm, 0, handler);
    }

    if (AlarmQueue_8053A410.head != NULL) {
        SetTimer(AlarmQueue_8053A410.head);
    }

    OSDisableScheduler();
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    handler(alarm, context);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
    OSEnableScheduler();
    __OSReschedule();
    OSLoadContext(context);
}

#pragma auto_inline reset

BOOL fn_800409B8(BOOL final) {
    OSAlarm* alarm;
    OSAlarm* next;

    if (final != FALSE) {
        for (alarm = AlarmQueue_8053A410.head, next = alarm != NULL ? alarm->next : NULL; alarm != NULL;
             alarm = next, next = alarm != NULL ? alarm->next : NULL) {
            if (!fn_8004B0AC(alarm)) {
                fn_8004061C(alarm);
            }
        }
    }
    return TRUE;
}

Cell* fn_80040A58(Cell* list, Cell* cell) {
    Cell* prev;
    Cell* next;

    for (next = list, prev = NULL; next != NULL; prev = next, next = next->next) {
        if (cell <= next) {
            break;
        }
    }

    cell->next = next;
    cell->prev = prev;
    if (next != NULL) {
        next->prev = cell;
        if ((u8*)cell + cell->size == (u8*)next) {
            cell->size += next->size;
            cell->next = next = next->next;
            if (next != NULL) {
                next->prev = cell;
            }
        }
    }
    if (prev != NULL) {
        prev->next = cell;
        if ((u8*)prev + prev->size == (u8*)cell) {
            prev->size += cell->size;
            prev->next = next;
            if (next != NULL) {
                next->prev = prev;
            }
        }
        return list;
    }
    return cell;
}

void fn_80040B04(s32 heap, void* ptr) {
    Cell* cell = (Cell*)((u8*)ptr - HEADERSIZE);
    HeapDesc* hd = &lbl_8053A418[heap];

    hd->allocated = DLExtract(hd->allocated, cell);
    hd->free = fn_80040A58(hd->free, cell);
}

s32 fn_80040B80(s32 heap) {
    s32 prev = lbl_80539C00;

    lbl_80539C00 = heap;
    return prev;
}

void* fn_80040B90(void* arenaStart, void* arenaEnd, s32 maxHeaps) {
    u32 arraySize = maxHeaps * sizeof(HeapDesc);
    s32 i;

    lbl_8053A418 = arenaStart;
    lbl_8053A41C = maxHeaps;

    for (i = 0; i < lbl_8053A41C; i++) {
        HeapDesc* hd = &lbl_8053A418[i];

        hd->size = -1;
        hd->free = hd->allocated = NULL;
    }

    lbl_8053A424 = (void*)ROUND_DOWN_32(arenaEnd);
    lbl_80539C00 = -1;
    lbl_8053A420 = (void*)ROUND_UP_32((u8*)lbl_8053A418 + arraySize);
    return lbl_8053A420;
}

s32 fn_80040C00(void* start, void* end) {
    s32 heap;
    Cell* cell = (Cell*)ROUND_UP_32(start);

    end = (void*)ROUND_DOWN_32(end);
    for (heap = 0; heap < lbl_8053A41C; heap++) {
        HeapDesc* hd = &lbl_8053A418[heap];

        if (hd->size < 0) {
            hd->size = (u8*)end - (u8*)cell;
            cell->prev = NULL;
            cell->next = NULL;
            cell->size = hd->size;
            hd->free = cell;
            hd->allocated = NULL;
            return heap;
        }
    }
    return -1;
}

s32 OSGetArenaHi(void) {
    extern s32 __OSArenaHi_8053A428;
    return __OSArenaHi_8053A428;
}

s32 OSGetArenaLo(void) {
    extern s32 __OSArenaLo_80539C08;
    return __OSArenaLo_80539C08;
}

void OSSetArenaHi(s32 newHi) {
    extern s32 __OSArenaHi_8053A428;
    __OSArenaHi_8053A428 = newHi;
}

void OSSetArenaLo(s32 newLo) {
    extern s32 __OSArenaLo_80539C08;
    __OSArenaLo_80539C08 = newLo;
}

extern u8 DSPInitCode_80495800[128];
#pragma dont_inline on
#pragma use_lmw_stmw on
#pragma scheduling off
void __OSInitAudioSystem(void) {
    u16 reg;
    u32 start;

    memcpy((u8*)OSGetArenaHi() - 128, (void*)0x81000000, 128);
    memcpy((void*)0x81000000, DSPInitCode_80495800, 128);
    DCFlushRange((void*)0x81000000, 128);

    __DSPRegs[9] = 0x43;
    __DSPRegs[5] = 0x8AC;
    __DSPRegs[5] |= 1;
    while (__DSPRegs[5] & 1) {
    }

    __DSPRegs[0] = 0;
    while (((__DSPRegs[2] << 16) | __DSPRegs[3]) & 0x80000000) {
    }

    *(volatile u32*)&__DSPRegs[16] = 0x1000000;
    *(volatile u32*)&__DSPRegs[18] = 0;
    *(volatile u32*)&__DSPRegs[20] = 32;

    reg = __DSPRegs[5];
    while (!(reg & 0x20)) {
        reg = __DSPRegs[5];
    }
    __DSPRegs[5] = reg;

    start = OSGetTick();
    while ((s32)(OSGetTick() - start) < 2194) {
    }

    *(volatile u32*)&__DSPRegs[16] = 0x1000000;
    *(volatile u32*)&__DSPRegs[18] = 0;
    *(volatile u32*)&__DSPRegs[20] = 32;

    reg = __DSPRegs[5];
    while (!(reg & 0x20)) {
        reg = __DSPRegs[5];
    }
    __DSPRegs[5] = reg;

    __DSPRegs[5] &= ~0x800;
    while (__DSPRegs[5] & 0x400) {
    }
    __DSPRegs[5] &= ~4;

    reg = __DSPRegs[2];
    while (!(reg & 0x8000)) {
        reg = __DSPRegs[2];
    }
    (void)__DSPRegs[3];

    __DSPRegs[5] |= 4;
    __DSPRegs[5] = 0x8AC;
    __DSPRegs[5] |= 1;
    while (__DSPRegs[5] & 1) {
    }

    memcpy((void*)0x81000000, (u8*)OSGetArenaHi() - 128, 128);
}
#pragma scheduling reset
#pragma use_lmw_stmw reset
#pragma dont_inline reset

extern s32 OSGetTick(void);
#pragma auto_inline off /* OSAudioSystem.c: OSReset.c, a separate file, calls this */
void __OSStopAudioSystem(void) {
    u16 reg;
    u32 start;

    __DSPRegs[5] = 0x804;
    reg = __DSPRegs[27];
    __DSPRegs[27] = reg & ~0x8000;

    reg = __DSPRegs[5];
    while (reg & 0x400) {
        reg = __DSPRegs[5];
    }
    reg = __DSPRegs[5];
    while (reg & 0x200) {
        reg = __DSPRegs[5];
    }

    __DSPRegs[5] = 0x8AC;
    __DSPRegs[0] = 0;
    while (((__DSPRegs[2] << 16) | __DSPRegs[3]) & 0x80000000) {
    }

    start = OSGetTick();
    while ((s32)(OSGetTick() - start) < 44) {
    }

    reg = __DSPRegs[5];
    __DSPRegs[5] = reg | 1;
    reg = __DSPRegs[5];
    while (reg & 1) {
        reg = __DSPRegs[5];
    }
}
#pragma auto_inline reset

void DCEnable(void) {
    __sync();
    __mtspr(1008, __mfspr(1008) | 0x4000);
}

#pragma auto_inline off /* OSCache.c: other SDK files call this */
void DCInvalidateRange(void* addr, u32 length) {
    if (length > 0) {
        u32 lines = (length + ((u32)addr & 0x1F) + 0x1F) >> 5;

        do {
            __dcbi(addr, 0);
            addr = (u8*)addr + 0x20;
        } while (--lines != 0);
    }
}
#pragma auto_inline reset

void DCFlushRangeNoSync(void* addr, u32 length) {
    u8* ptr = addr;
    u32 offset;

    if (length <= 0) {
        return;
    }
    offset = (u32)ptr & 0x1F;
    length += offset;
    length += 0x1F;
    length >>= 5;
    do {
        __dcbf(ptr, 0);
        ptr += 0x20;
        length--;
    } while (length > 0);
}

void fn_80040FEC(u8* addr, u32 nBytes) {
    u32 i;

    if (nBytes == 0) {
        return;
    }
    i = (nBytes + ((u32)addr & 0x1F) + 0x1F) >> 5;
    do {
        __dcbst(addr, 0);
        addr += 0x20;
    } while (--i);
}

void fn_80041018(u8* addr, u32 nBytes) {
    u32 i;

    if (nBytes == 0) {
        return;
    }
    i = (nBytes + ((u32)addr & 0x1F) + 0x1F) >> 5;
    do {
        __dcbz(addr, 0);
        addr += 0x20;
    } while (--i);
}

void ICInvalidateRange(u8* addr, u32 nBytes) {
    u32 i;

    if (nBytes == 0) {
        return;
    }
    i = (nBytes + ((u32)addr & 0x1F) + 0x1F) >> 5;
    do {
        __icbi(addr, 0);
        addr += 0x20;
    } while (--i);
    __sync();
    __isync();
}

void ICFlashInvalidate(void) {
    __mtspr(1008, __mfspr(1008) | 0x800);
}

void ICEnable(void) {
    __isync();
    __mtspr(1008, __mfspr(1008) | 0x8000);
}

void fn_8004109C(void);
void fn_80041168(void) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    fn_8004109C();
    OSRestoreInterrupts(enabled);
}

u32 fn_800411EC(void* destAddr, void* srcAddr, u32 nBytes) {
    u32 numBlocks = (nBytes + 31) / 32;
    u32 numTransactions = (numBlocks + 128 - 1) / 128;

    while (numBlocks > 0) {
        if (numBlocks < 128) {
            fn_800411C8(destAddr, srcAddr, numBlocks);
            numBlocks = 0;
        } else {
            fn_800411C8(destAddr, srcAddr, 0);
            numBlocks -= 128;
            destAddr = (u8*)destAddr + 0x1000;
            srcAddr = (u8*)srcAddr + 0x1000;
        }
    }
    return numTransactions;
}

void L2GlobalInvalidate(void) {
    __sync();
    PPCMtl2cr(PPCMfl2cr() & ~0x80000000);
    __sync();
    PPCMtl2cr(PPCMfl2cr() | 0x00200000);
    while (PPCMfl2cr() & 0x00000001) {
    }
    PPCMtl2cr(PPCMfl2cr() & ~0x00200000);
    while (PPCMfl2cr() & 0x00000001) {
        DBPrintf(">>> L2 INVALIDATE : SHOULD NEVER HAPPEN\n");
    }
}

extern u32 PPCMfhid2(void);
extern void PPCMthid2(u32 newHid2);
#pragma peephole off
void DMAErrorHandler(OSError error, OSContext* context, ...) {
    u32 hid2;

    hid2 = PPCMfhid2();
    OSReport("Machine check received\n");
    OSReport("HID2 = 0x%x   SRR1 = 0x%x\n", hid2, context->srr1);
    if (!(hid2 & 0x00F00000) || !(context->srr1 & 0x00200000)) {
        OSReport("Machine check was not DMA/locked cache related\n");
        OSDumpContext(context);
        PPCHalt();
    }

    OSReport("DMAErrorHandler(): An error occurred while processing DMA.\n");
    OSReport("The following errors have been detected and cleared :\n");

    if (hid2 & 0x00800000) {
        OSReport("\t- Requested a locked cache tag that was already in the cache\n");
    }
    if (hid2 & 0x00400000) {
        OSReport("\t- DMA attempted to access normal cache\n");
    }
    if (hid2 & 0x00200000) {
        OSReport("\t- DMA missed in data cache\n");
    }
    if (hid2 & 0x00100000) {
        OSReport("\t- DMA queue overflowed\n");
    }

    PPCMthid2(hid2);
}
#pragma peephole reset

#pragma dont_inline on
void __OSCacheInit(void) {
    u32 oldMSR;

    if (!(PPCMfhid0() & 0x8000)) {
        ICEnable();
        DBPrintf("L1 i-caches initialized\n");
    }
    if (!(PPCMfhid0() & 0x4000)) {
        DCEnable();
        DBPrintf("L1 d-caches initialized\n");
    }
    if (!(PPCMfl2cr() & 0x80000000)) {
        oldMSR = PPCMfmsr();
        __sync();
        PPCMtmsr(0x30);
        __sync();
        __sync();
        PPCMtl2cr(PPCMfl2cr() & ~0x80000000);
        __sync();
        L2GlobalInvalidate();
        PPCMtmsr(oldMSR);
        PPCMtl2cr((PPCMfl2cr() | 0x80000000) & ~0x00200000);
        DBPrintf("L2 cache initialized\n");
    }
    OSSetErrorHandler(1, DMAErrorHandler);
    DBPrintf("Locked cache machine check handler installed\n");
}
#pragma dont_inline reset

#pragma auto_inline off /* OSContext.c: other SDK files call these */
// OSGetCurrentContext
OSContext* fn_80041848(void) {
    return *(OSContext**)0x800000D4;
}

void OSClearContext(OSContext* context) {
    context->mode = 0;
    context->state = 0;
    if (context == __OSFPUContext) {
        __OSFPUContext = NULL;
    }
}

#pragma use_lmw_stmw on
void OSDumpContext(OSContext* context) {
    u32 i;
    u32* p;

    OSReport("------------------------- Context 0x%08x -------------------------\n", context);

    for (i = 0; i < 16; ++i) {
        OSReport("r%-2d  = 0x%08x (%14d)  r%-2d  = 0x%08x (%14d)\n", i, context->gpr[i], context->gpr[i], i + 16,
                 context->gpr[i + 16], context->gpr[i + 16]);
    }

    OSReport("LR   = 0x%08x                   CR   = 0x%08x\n", context->lr, context->cr);
    OSReport("SRR0 = 0x%08x                   SRR1 = 0x%08x\n", context->srr0, context->srr1);

    OSReport("\nGQRs----------\n");
    for (i = 0; i < 4; ++i) {
        OSReport("gqr%d = 0x%08x \t gqr%d = 0x%08x\n", i, context->gqr[i], i + 4, context->gqr[i + 4]);
    }

    if (context->state & 1) {
        OSContext* currentContext;
        OSContext fpuContext;
        BOOL enabled;

        enabled = OSDisableInterrupts();
        currentContext = *(OSContext**)0x800000D4;
        ClearContext(&fpuContext);
        OSSetCurrentContext(&fpuContext);

        OSReport("\n\nFPRs----------\n");
        for (i = 0; i < 32; i += 2) {
            OSReport("fr%d \t= %d \t fr%d \t= %d\n", i, fn_80067334(context->fpr[i]), i + 1,
                     fn_80067334(context->fpr[i + 1]));
        }
        OSReport("\n\nPSFs----------\n");
        for (i = 0; i < 32; i += 2) {
            OSReport("ps%d \t= 0x%x \t ps%d \t= 0x%x\n", i, fn_80067334(context->psf[i]), i + 1,
                     fn_80067334(context->psf[i + 1]));
        }

        ClearContext(&fpuContext);
        OSSetCurrentContext(currentContext);
        OSRestoreInterrupts(enabled);
    }

    OSReport("\nAddress:      Back Chain    LR Save\n");
    for (i = 0, p = (u32*)context->gpr[1]; p && (u32)p != 0xffffffff && i++ < 16; p = (u32*)*p) {
        OSReport("0x%08x:   0x%08x    0x%08x\n", p, p[0], p[1]);
    }
}
#pragma use_lmw_stmw reset

#pragma auto_inline reset

#pragma dont_inline on
void __OSContextInit(void) {
    __OSSetExceptionHandler(7, OSSwitchFPUContext);
    __OSFPUContext = NULL;
    DBPrintf("FPU-unavailable handler installed\n");
}
#pragma dont_inline reset

void OSReport(const char* msg, ...) {
    va_list args;

    va_start(args, msg);
    vprintf(msg, args);
    va_end(args);
}

#pragma dont_inline on
void fn_80041FB4(const char* file, int line, const char* msg, ...) {
    va_list args;
    u32 i;
    u32* p;

    OSDisableInterrupts();
    va_start(args, msg);
    vprintf(msg, args);
    va_end(args);
    OSReport(" in \"%s\" on line %d.\n", file, line);

    OSReport("\nAddress:      Back Chain    LR Save\n");
    for (i = 0, p = (u32*)fn_800419AC(); p != NULL && (u32)p != 0xFFFFFFFF && i++ < 16; p = (u32*)*p) {
        OSReport("0x%08x:   0x%08x    0x%08x\n", p, p[0], p[1]);
    }

    PPCHalt();
}

#pragma dont_inline on
#pragma use_lmw_stmw on
OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler) {
    OSErrorHandler oldHandler;
    BOOL enabled;
    u32 msr;
    u32 fpscr;
    OSThread* thread;
    u32 i;

    enabled = OSDisableInterrupts();
    oldHandler = __OSErrorTable[error];
    __OSErrorTable[error] = handler;

    if (error == OS_ERROR_FPE) {
        msr = PPCMfmsr();
        PPCMtmsr(msr | MSR_FP);
        fpscr = PPCMffpscr();
        if (handler != NULL) {
            for (thread = __OSActiveThreadQueue.head; thread != NULL; thread = thread->linkActiveNext) {
                thread->context.srr1 |= MSR_FE0 | MSR_FE1;
                if ((thread->context.state & OS_CONTEXT_STATE_FPSAVED) == 0) {
                    thread->context.state |= OS_CONTEXT_STATE_FPSAVED;
                    for (i = 0; i < 32; i++) {
                        *(u64*)&thread->context.fpr[i] = 0xFFFFFFFFFFFFFFFFLL;
                        *(u64*)&thread->context.psf[i] = 0xFFFFFFFFFFFFFFFFLL;
                    }
                    thread->context.fpscr = FPSCR_NI;
                }
                thread->context.fpscr |= lbl_80539C10 & FPSCR_ENABLE_BITS;
                thread->context.fpscr &= ~FPSCR_EXCEPTION_BITS;
            }
            fpscr |= lbl_80539C10 & FPSCR_ENABLE_BITS;
            msr |= MSR_FE0 | MSR_FE1;
        } else {
            for (thread = __OSActiveThreadQueue.head; thread != NULL; thread = thread->linkActiveNext) {
                thread->context.srr1 &= ~(MSR_FE0 | MSR_FE1);
                thread->context.fpscr &= ~FPSCR_ENABLE_BITS;
                thread->context.fpscr &= ~FPSCR_EXCEPTION_BITS;
            }
            fpscr &= ~FPSCR_ENABLE_BITS;
            msr &= ~(MSR_FE0 | MSR_FE1);
        }
        fpscr &= ~FPSCR_EXCEPTION_BITS;
        PPCMtfpscr(fpscr);
        PPCMtmsr(msr);
    }

    OSRestoreInterrupts(enabled);
    return oldHandler;
}

#pragma dont_inline on
#pragma use_lmw_stmw on
void __OSUnhandledException(__OSException exception, OSContext* context, u32 dsisr, u32 dar) {
    s64 now;
    u32 fpscr;
    u32 msr;

    now = OSGetTime();

    if (!(context->srr1 & MSR_RI)) {
        OSReport("Non-recoverable Exception %d", exception);
    } else {
        if (exception == 6 && (context->srr1 & SRR1_PROGRAM_FPE) && __OSErrorTable[OS_ERROR_FPE] != NULL) {
            exception = OS_ERROR_FPE;

            msr = PPCMfmsr();
            PPCMtmsr(msr | MSR_FP);
            if (__OSFPUContext != NULL) {
                OSSaveFPUContext(__OSFPUContext);
            }
            fpscr = PPCMffpscr();
            fpscr &= ~FPSCR_EXCEPTION_BITS;
            PPCMtfpscr(fpscr);
            PPCMtmsr(msr);

            if (__OSFPUContext == context) {
                OSDisableScheduler();
                __OSErrorTable[OS_ERROR_FPE](OS_ERROR_FPE, context, dsisr, dar);
                context->srr1 &= ~MSR_FP;
                __OSFPUContext = NULL;
                context->fpscr &= ~FPSCR_EXCEPTION_BITS;
                OSEnableScheduler();
                __OSReschedule();
            } else {
                context->srr1 &= ~MSR_FP;
                __OSFPUContext = NULL;
            }
            OSLoadContext(context);
        }

        if (__OSErrorTable[exception] != NULL) {
            OSDisableScheduler();
            __OSErrorTable[exception](exception, context, dsisr, dar);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }

        if (exception == OS_EXCEPTION_DECREMENTER) {
            OSLoadContext(context);
        }

        OSReport("Unhandled Exception %d", exception);
    }

    OSReport("\n");
    OSDumpContext(context);
    OSReport("\nDSISR = 0x%08x                   DAR  = 0x%08x\n", dsisr, dar);
    OSReport("TB = 0x%016llx\n", now);

    switch (exception) {
    case 2: // DSI
        OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access invalid address 0x%x (read from DAR)\n",
                 context->srr0, dar);
        break;
    case 3: // ISI
        OSReport("\nAttempted to fetch instruction from invalid address 0x%x (read from SRR0)\n", context->srr0);
        break;
    case 5: // alignment
        OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access unaligned address 0x%x (read from DAR)\n",
                 context->srr0, dar);
        break;
    case 6: // program
        OSReport("\nProgram exception : Possible illegal instruction/operation at or around 0x%x (read from SRR0)\n",
                 context->srr0, dar);
        break;
    case OS_ERROR_PROTECTION:
        OSReport("\n");
        OSReport("AI DMA Address =   0x%04x%04x\n", __DSPRegs[24], __DSPRegs[25]);
        OSReport("ARAM DMA Address = 0x%04x%04x\n", __DSPRegs[16], __DSPRegs[17]);
        OSReport("DI DMA Address =   0x%08x\n", __DIRegs[5]);
        break;
    }

    OSReport("\nLast interrupt (%d): SRR0 = 0x%08x  TB = 0x%016llx\n", __OSLastInterrupt, __OSLastInterruptSrr0,
             __OSLastInterruptTime);
    PPCHalt();
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

#pragma use_lmw_stmw reset
#pragma dont_inline reset

#pragma dont_inline reset

u16 fn_800425E0(void) {
    if (lbl_80539C18 <= 1) {
        return lbl_80539C18;
    }

    switch (*(s32*)OSPhysicalToCached(0xCC)) {
    case 0: // VI_NTSC
        if (__VIRegs[55] & 2) {
            lbl_80539C18 = 1;
        } else {
            lbl_80539C18 = 0;
        }
        break;
    case 1: // VI_PAL
    case 2: // VI_MPAL
    default:
        lbl_80539C18 = 0;
        break;
    }

    return lbl_80539C18;
}

#pragma auto_inline off /* OSInterrupt.c: other SDK files call this */
__OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, __OSInterruptHandler handler) {
    __OSInterruptHandler oldHandler;

    oldHandler = InterruptHandlerTable_8053A430[interrupt];
    InterruptHandlerTable_8053A430[interrupt] = handler;
    return oldHandler;
}
#pragma auto_inline reset

__OSInterruptHandler fn_800426A0(s16 interrupt) {
    return InterruptHandlerTable_8053A430[interrupt];
}

#pragma dont_inline on
void __OSInterruptInit(void) {
    InterruptHandlerTable_8053A430 = OSPhysicalToCached(0x3040);
    memset(InterruptHandlerTable_8053A430, 0, 32 * sizeof(__OSInterruptHandler));

    *(u32*)OSPhysicalToCached(0x00C4) = 0;
    *(u32*)OSPhysicalToCached(0x00C8) = 0;
    __PIRegs[1] = 0xF0;

    __OSMaskInterrupts(0xFFFFFFE0);
    __OSSetExceptionHandler(4, ExternalInterruptHandler);
}

#pragma peephole off
u32 fn_80042728(u32 mask, u32 current) {
    u32 reg;

    switch (__cntlzw(mask)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        reg = 0;
        if (!(current & OS_INTERRUPTMASK_MEM_0)) {
            reg |= 0x1;
        }
        if (!(current & OS_INTERRUPTMASK_MEM_1)) {
            reg |= 0x2;
        }
        if (!(current & OS_INTERRUPTMASK_MEM_2)) {
            reg |= 0x4;
        }
        if (!(current & OS_INTERRUPTMASK_MEM_3)) {
            reg |= 0x8;
        }
        if (!(current & OS_INTERRUPTMASK_MEM_ADDRESS)) {
            reg |= 0x10;
        }
        __MEMRegs[14] = (u16)reg;
        mask &= ~OS_INTERRUPTMASK_MEM;
        break;
    case 5:
    case 6:
    case 7:
        reg = __DSPRegs[5];
        reg &= ~0x1F8;
        if (!(current & OS_INTERRUPTMASK_DSP_AI)) {
            reg |= 0x10;
        }
        if (!(current & OS_INTERRUPTMASK_DSP_ARAM)) {
            reg |= 0x40;
        }
        if (!(current & OS_INTERRUPTMASK_DSP_DSP)) {
            reg |= 0x100;
        }
        __DSPRegs[5] = (u16)reg;
        mask &= ~OS_INTERRUPTMASK_DSP;
        break;
    case 8:
        reg = __AIRegs[0];
        reg &= ~0x2C;
        if (!(current & OS_INTERRUPTMASK_AI_AI)) {
            reg |= 0x4;
        }
        __AIRegs[0] = reg;
        mask &= ~OS_INTERRUPTMASK_AI;
        break;
    case 9:
    case 10:
    case 11:
        reg = __EXIRegs[0];
        reg &= ~0x2C0F;
        if (!(current & OS_INTERRUPTMASK_EXI_0_EXI)) {
            reg |= 0x1;
        }
        if (!(current & OS_INTERRUPTMASK_EXI_0_TC)) {
            reg |= 0x4;
        }
        if (!(current & OS_INTERRUPTMASK_EXI_0_EXT)) {
            reg |= 0x400;
        }
        __EXIRegs[0] = reg;
        mask &= ~OS_INTERRUPTMASK_EXI_0;
        break;
    case 12:
    case 13:
    case 14:
        reg = __EXIRegs[5];
        reg &= ~0xC0F;
        if (!(current & OS_INTERRUPTMASK_EXI_1_EXI)) {
            reg |= 0x1;
        }
        if (!(current & OS_INTERRUPTMASK_EXI_1_TC)) {
            reg |= 0x4;
        }
        if (!(current & OS_INTERRUPTMASK_EXI_1_EXT)) {
            reg |= 0x400;
        }
        __EXIRegs[5] = reg;
        mask &= ~OS_INTERRUPTMASK_EXI_1;
        break;
    case 15:
    case 16:
        reg = __EXIRegs[10];
        reg &= ~0xF;
        if (!(current & OS_INTERRUPTMASK_EXI_2_EXI)) {
            reg |= 0x1;
        }
        if (!(current & OS_INTERRUPTMASK_EXI_2_TC)) {
            reg |= 0x4;
        }
        __EXIRegs[10] = reg;
        mask &= ~OS_INTERRUPTMASK_EXI_2;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        reg = 0xF0;
        if (!(current & OS_INTERRUPTMASK_PI_CP)) {
            reg |= 0x800;
        }
        if (!(current & OS_INTERRUPTMASK_PI_SI)) {
            reg |= 0x8;
        }
        if (!(current & OS_INTERRUPTMASK_PI_DI)) {
            reg |= 0x4;
        }
        if (!(current & OS_INTERRUPTMASK_PI_RSW)) {
            reg |= 0x2;
        }
        if (!(current & OS_INTERRUPTMASK_PI_ERROR)) {
            reg |= 0x1;
        }
        if (!(current & OS_INTERRUPTMASK_PI_VI)) {
            reg |= 0x100;
        }
        if (!(current & OS_INTERRUPTMASK_PI_DEBUG)) {
            reg |= 0x1000;
        }
        if (!(current & OS_INTERRUPTMASK_PI_PE_TOKEN)) {
            reg |= 0x200;
        }
        if (!(current & OS_INTERRUPTMASK_PI_PE_FINISH)) {
            reg |= 0x400;
        }
        if (!(current & OS_INTERRUPTMASK_PI_HSP)) {
            reg |= 0x2000;
        }
        __PIRegs[1] = reg;
        mask &= ~OS_INTERRUPTMASK_PI;
        break;
    default:
        break;
    }
    return mask;
}
#pragma peephole reset

#pragma dont_inline reset
#pragma auto_inline off /* OSInterrupt.c: other SDK files call these */
u32 __OSMaskInterrupts(u32 global) {
    BOOL enabled;
    u32 prev;
    u32 local;
    u32 mask;

    enabled = OSDisableInterrupts();
    prev = *(u32*)OSPhysicalToCached(0x00C4);
    local = *(u32*)OSPhysicalToCached(0x00C8);
    mask = ~(prev | local) & global;
    global |= prev;
    *(u32*)OSPhysicalToCached(0x00C4) = global;
    while (mask) {
        mask = fn_80042728(mask, global | local);
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

u32 __OSUnmaskInterrupts(u32 global) {
    BOOL enabled;
    u32 prev;
    u32 local;
    u32 mask;

    enabled = OSDisableInterrupts();
    prev = *(u32*)OSPhysicalToCached(0x00C4);
    local = *(u32*)OSPhysicalToCached(0x00C8);
    mask = global & (prev | local);
    global = prev & ~global;
    *(u32*)OSPhysicalToCached(0x00C4) = global;
    while (mask) {
        mask = fn_80042728(mask, global | local);
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

#pragma peephole off
void fn_80042B10(__OSException exception, OSContext* context) {
    u32 intsr;
    u32 reg;
    u32 cause;
    u32 unmasked;
    u32* prio;
    s16 interrupt;
    __OSInterruptHandler handler;

    intsr = __PIRegs[0];
    intsr &= ~0x00010000;

    if (intsr == 0 || (intsr & __PIRegs[1]) == 0) {
        OSLoadContext(context);
    }

    cause = 0;

    if (intsr & 0x00000080) {
        reg = __MEMRegs[15];
        if (reg & 0x1) {
            cause |= OS_INTERRUPTMASK_MEM_0;
        }
        if (reg & 0x2) {
            cause |= OS_INTERRUPTMASK_MEM_1;
        }
        if (reg & 0x4) {
            cause |= OS_INTERRUPTMASK_MEM_2;
        }
        if (reg & 0x8) {
            cause |= OS_INTERRUPTMASK_MEM_3;
        }
        if (reg & 0x10) {
            cause |= OS_INTERRUPTMASK_MEM_ADDRESS;
        }
    }

    if (intsr & 0x00000040) {
        reg = __DSPRegs[5];
        if (reg & 0x8) {
            cause |= OS_INTERRUPTMASK_DSP_AI;
        }
        if (reg & 0x20) {
            cause |= OS_INTERRUPTMASK_DSP_ARAM;
        }
        if (reg & 0x80) {
            cause |= OS_INTERRUPTMASK_DSP_DSP;
        }
    }

    if (intsr & 0x00000020) {
        reg = __AIRegs[0];
        if (reg & 0x8) {
            cause |= OS_INTERRUPTMASK_AI_AI;
        }
    }

    if (intsr & 0x00000010) {
        reg = __EXIRegs[0];
        if (reg & 0x2) {
            cause |= OS_INTERRUPTMASK_EXI_0_EXI;
        }
        if (reg & 0x8) {
            cause |= OS_INTERRUPTMASK_EXI_0_TC;
        }
        if (reg & 0x800) {
            cause |= OS_INTERRUPTMASK_EXI_0_EXT;
        }

        reg = __EXIRegs[5];
        if (reg & 0x2) {
            cause |= OS_INTERRUPTMASK_EXI_1_EXI;
        }
        if (reg & 0x8) {
            cause |= OS_INTERRUPTMASK_EXI_1_TC;
        }
        if (reg & 0x800) {
            cause |= OS_INTERRUPTMASK_EXI_1_EXT;
        }

        reg = __EXIRegs[10];
        if (reg & 0x2) {
            cause |= OS_INTERRUPTMASK_EXI_2_EXI;
        }
        if (reg & 0x8) {
            cause |= OS_INTERRUPTMASK_EXI_2_TC;
        }
    }

    if (intsr & 0x00002000) {
        cause |= OS_INTERRUPTMASK_PI_HSP;
    }
    if (intsr & 0x00001000) {
        cause |= OS_INTERRUPTMASK_PI_DEBUG;
    }
    if (intsr & 0x00000400) {
        cause |= OS_INTERRUPTMASK_PI_PE_FINISH;
    }
    if (intsr & 0x00000200) {
        cause |= OS_INTERRUPTMASK_PI_PE_TOKEN;
    }
    if (intsr & 0x00000100) {
        cause |= OS_INTERRUPTMASK_PI_VI;
    }
    if (intsr & 0x00000008) {
        cause |= OS_INTERRUPTMASK_PI_SI;
    }
    if (intsr & 0x00000004) {
        cause |= OS_INTERRUPTMASK_PI_DI;
    }
    if (intsr & 0x00000002) {
        cause |= OS_INTERRUPTMASK_PI_RSW;
    }
    if (intsr & 0x00000800) {
        cause |= OS_INTERRUPTMASK_PI_CP;
    }
    if (intsr & 0x00000001) {
        cause |= OS_INTERRUPTMASK_PI_ERROR;
    }

    unmasked = cause & ~(*(u32*)OSPhysicalToCached(0x00C4) | *(u32*)OSPhysicalToCached(0x00C8));
    if (unmasked) {
        for (prio = lbl_80495FA8;; ++prio) {
            if (unmasked & *prio) {
                interrupt = (s16)__cntlzw(unmasked & *prio);
                break;
            }
        }

        handler = InterruptHandlerTable_8053A430[interrupt];
        if (handler) {
            if (interrupt > 4) {
                __OSLastInterrupt = interrupt;
                __OSLastInterruptTime = OSGetTime();
                __OSLastInterruptSrr0 = context->srr0;
            }

            OSDisableScheduler();
            handler(interrupt, context);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }
    }

    OSLoadContext(context);
}
#pragma peephole reset

void __OSModuleInit(void) {
    __OSModuleInfoList.tail = NULL;
    __OSModuleInfoList.head = NULL;
    __OSStringTable = NULL;
}

void fn_80042EBC(OSMessageQueue* queue, OSMessage* msgArray, s32 msgCount) {
    OSInitThreadQueue(&queue->queueSend);
    OSInitThreadQueue(&queue->queueReceive);
    queue->msgArray = msgArray;
    queue->msgCount = msgCount;
    queue->firstIndex = 0;
    queue->usedCount = 0;
}

BOOL fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags) {
    BOOL enabled = OSDisableInterrupts();
    s32 lastIndex;

    while (queue->msgCount <= queue->usedCount) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }
        fn_8004613C(&queue->queueSend);
    }

    lastIndex = (queue->firstIndex + queue->usedCount) % queue->msgCount;
    queue->msgArray[lastIndex] = message;
    queue->usedCount++;

    fn_80046228(&queue->queueReceive);
    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags) {
    BOOL enabled = OSDisableInterrupts();

    while (queue->usedCount == 0) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }
        fn_8004613C(&queue->queueReceive);
    }

    if (message != NULL) {
        *message = queue->msgArray[queue->firstIndex];
    }
    queue->firstIndex = (queue->firstIndex + 1) % queue->msgCount;
    queue->usedCount--;

    fn_80046228(&queue->queueSend);
    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL fn_800430C0(OSMessageQueue* queue, OSMessage message, s32 flags) {
    BOOL enabled = OSDisableInterrupts();

    while (queue->msgCount <= queue->usedCount) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }
        fn_8004613C(&queue->queueSend);
    }

    queue->firstIndex = (queue->firstIndex + queue->msgCount - 1) % queue->msgCount;
    queue->msgArray[queue->firstIndex] = message;
    queue->usedCount++;

    fn_80046228(&queue->queueReceive);
    OSRestoreInterrupts(enabled);
    return TRUE;
}

// Dolphin SDK OSMemory.c
#define OSGetPhysicalMemSize() (*(u32*)OSPhysicalToCached(0x0028))
#define OSGetConsoleSimulatedMemSize() (*(u32*)OSPhysicalToCached(0x00F0))

extern OSResetFunctionInfo ResetFunctionInfo_80495FD8;
extern void OSRegisterResetFunction(OSResetFunctionInfo* info);
extern void Config24MB(void);
extern void Config48MB(void);
extern void RealMode(void (*config)(void));

BOOL fn_80043194(BOOL final) {
    volatile u16* regs = (volatile u16*)0xCC004000;

    if (final) {
        regs[8] = 0xFF;
        __OSMaskInterrupts(0xF0000000);
    }
    return TRUE;
}

void MEMIntrruptHandler(s16 interrupt, OSContext* context) {
    volatile u16* regs = (volatile u16*)0xCC004000;
    u32 addr;
    u32 cause;

    cause = regs[15];
    addr = ((u32)(regs[18] & 0x3FF) << 16) | regs[17];
    regs[16] = 0;

    if (__OSErrorTable[OS_ERROR_PROTECTION] != NULL) {
        __OSErrorTable[OS_ERROR_PROTECTION](OS_ERROR_PROTECTION, context, cause, addr);
        return;
    }

    __OSUnhandledException(OS_ERROR_PROTECTION, context, cause, addr);
}

void fn_8004323C(u32 chan, void* addr, u32 nBytes, u32 control) {
    volatile u16* regs = (volatile u16*)0xCC004000;
    BOOL enabled;
    u32 start;
    u32 end;
    u32 mask;
    u16 reg;

    if (chan >= 4) {
        return;
    }

    control &= 3;
    end = (u32)addr + nBytes;
    start = (u32)addr & ~0x3FF;
    end = (end + 0x3FF) & ~0x3FF;

    DCFlushRange((void*)start, end - start);

    enabled = OSDisableInterrupts();
    mask = 0x80000000 >> chan;
    __OSMaskInterrupts(mask);

    regs[chan * 2] = start >> 10;
    regs[chan * 2 + 1] = end >> 10;

    reg = regs[8];
    reg &= ~(3 << (chan * 2));
    reg |= control << (chan * 2);
    regs[8] = reg;

    if (control != 3) {
        __OSUnmaskInterrupts(mask);
    }

    OSRestoreInterrupts(enabled);
}

#pragma push
#pragma dont_inline on
void __OSInitMemoryProtection(void) {
    volatile u16* regs = (volatile u16*)0xCC004000;
    u32 simulatedSize;
    BOOL enabled;

    simulatedSize = OSGetConsoleSimulatedMemSize();
    enabled = OSDisableInterrupts();

    regs[16] = 0;
    regs[8] = 0xFF;

    __OSMaskInterrupts(0xF0000000);
    __OSSetInterruptHandler(0, MEMIntrruptHandler);
    __OSSetInterruptHandler(1, MEMIntrruptHandler);
    __OSSetInterruptHandler(2, MEMIntrruptHandler);
    __OSSetInterruptHandler(3, MEMIntrruptHandler);
    __OSSetInterruptHandler(4, MEMIntrruptHandler);
    OSRegisterResetFunction(&ResetFunctionInfo_80495FD8);

    if (OSGetConsoleSimulatedMemSize() < OSGetPhysicalMemSize() && OSGetConsoleSimulatedMemSize() == 0x1800000) {
        DCInvalidateRange((void*)0x81800000, 0x1800000);
        regs[20] = 2;
    }

    if (simulatedSize <= 0x1800000) {
        RealMode(Config24MB);
    } else if (simulatedSize <= 0x3000000) {
        RealMode(Config48MB);
    }

    __OSUnmaskInterrupts(0x08000000);
    OSRestoreInterrupts(enabled);
}
#pragma pop
void fn_80043530(OSMutex* mutex) {
    OSInitThreadQueue(&mutex->queue);
    mutex->thread = NULL;
    mutex->count = 0;
}

void fn_80043568(OSMutex* mutex) {
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = fn_80045214();

    while (TRUE) {
        OSThread* ownerThread = mutex->thread;

        if (ownerThread == NULL) {
            OSMutex* prev;

            mutex->thread = currentThread;
            mutex->count++;
            prev = currentThread->queueMutex.tail;
            if (prev == NULL) {
                currentThread->queueMutex.head = mutex;
            } else {
                prev->link.next = mutex;
            }
            mutex->link.prev = prev;
            mutex->link.next = NULL;
            currentThread->queueMutex.tail = mutex;
            break;
        } else if (ownerThread == currentThread) {
            mutex->count++;
            break;
        } else {
            currentThread->mutex = mutex;
            fn_80045538(mutex->thread, currentThread->priority);
            fn_8004613C(&mutex->queue);
            currentThread->mutex = NULL;
        }
    }
    OSRestoreInterrupts(enabled);
}

void fn_80043644(OSMutex* mutex) {
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = fn_80045214();

    if (mutex->thread == currentThread && --mutex->count == 0) {
        OSMutex* next = mutex->link.next;
        OSMutex* prev = mutex->link.prev;

        if (next == NULL) {
            currentThread->queueMutex.tail = prev;
        } else {
            next->link.prev = prev;
        }
        if (prev == NULL) {
            currentThread->queueMutex.head = next;
        } else {
            prev->link.next = next;
        }
        mutex->thread = NULL;
        if (currentThread->priority < currentThread->base) {
            currentThread->priority = fn_8004533C(currentThread);
        }
        fn_80046228(&mutex->queue);
    }
    OSRestoreInterrupts(enabled);
}

#pragma auto_inline off /* OSMutex.c: OSThread.c, a separate file, calls this */
void fn_8004370C(OSThread* thread) {
    OSMutex* mutex;

    while (thread->queueMutex.head != NULL) {
        OSMutex* next;

        mutex = thread->queueMutex.head;
        next = mutex->link.next;
        if (next == NULL) {
            thread->queueMutex.tail = NULL;
        } else {
            next->link.prev = NULL;
        }
        thread->queueMutex.head = next;
        mutex->count = 0;
        mutex->thread = NULL;
        fn_80046228(&mutex->queue);
    }
}
#pragma auto_inline reset

BOOL fn_8004377C(OSMutex* mutex) {
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = fn_80045214();
    BOOL locked;

    if (mutex->thread == NULL) {
        OSMutex* prev;

        mutex->thread = currentThread;
        mutex->count++;
        prev = currentThread->queueMutex.tail;
        if (prev == NULL) {
            currentThread->queueMutex.head = mutex;
        } else {
            prev->link.next = mutex;
        }
        mutex->link.prev = prev;
        mutex->link.next = NULL;
        currentThread->queueMutex.tail = mutex;
        locked = TRUE;
    } else if (mutex->thread == currentThread) {
        mutex->count++;
        locked = TRUE;
    } else {
        locked = FALSE;
    }
    OSRestoreInterrupts(enabled);
    return locked;
}

void fn_80043838(OSCond* cond) {
    OSInitThreadQueue(&cond->queue);
}

void fn_80043858(OSCond* cond, OSMutex* mutex) {
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = fn_80045214();
    s32 count;

    if (mutex->thread == currentThread) {
        OSMutex* next;
        OSMutex* prev;

        count = mutex->count;
        mutex->count = 0;
        next = mutex->link.next;
        prev = mutex->link.prev;
        if (next == NULL) {
            currentThread->queueMutex.tail = prev;
        } else {
            next->link.prev = prev;
        }
        if (prev == NULL) {
            currentThread->queueMutex.head = next;
        } else {
            prev->link.next = next;
        }
        mutex->thread = NULL;
        if (currentThread->priority < currentThread->base) {
            currentThread->priority = fn_8004533C(currentThread);
        }

        OSDisableScheduler();
        fn_80046228(&mutex->queue);
        OSEnableScheduler();
        fn_8004613C(&cond->queue);
        fn_80043568(mutex);
        mutex->count = count;
    }
    OSRestoreInterrupts(enabled);
}

typedef struct AppLoaderHeader {
    /* 0x00 */ char date[16];
    /* 0x10 */ void* entry;
    /* 0x14 */ u32 size;
    /* 0x18 */ u32 rebootSize;
    /* 0x1C */ u32 reserved;
} AppLoaderHeader; // size 0x20

#define OS_BOOTROM_ADDR 0x81300000
#define OS_APPLOADER_OFFSET 0x2440

extern AppLoaderHeader lbl_804B4DA0; // Header
extern s32 lbl_8053A448;             // SaveStart
extern s32 lbl_8053A44C;             // SaveEnd
extern BOOL __OSIsGcam;

extern void fn_8004394C(u32 entryPoint);                                // Run
extern void fn_80043DA8(s32 resetCode);                                 // __OSDoHotReset
extern BOOL fn_8004A81C(DVDCommandBlock* block, DVDCBCallback callback); // DVDCancelStreamAsync
extern s32 fn_8004A9EC(const DVDCommandBlock* block);                   // DVDGetCommandBlockStatus
extern s32 fn_8004AAE4(s32 autoInval);                                  // DVDSetAutoInvalidation
extern void fn_8004AAF4(void);                                          // DVDResume
extern BOOL fn_8004AE98(void);                                          // DVDCheckDisk
extern void fn_8004AF90(DVDCBCallback callback);                        // __DVDPrepareResetAsync
extern void DVDInit(void);
extern void ICFlashInvalidate(void);

static inline void CheckDiskTimeout(s64 start) {
    if (!fn_8004AE98() || OSGetTime() - start > OSSecondsToTicks(1)) {
        fn_80043DA8(*(s32*)0x817FFFFC);
    }
}

static inline void ReadApploader(void* addr, s32 length, s32 offset) {
    DVDCommandBlock block;
    s64 start;

    fn_8004A59C(&block, addr, length, offset, NULL, 0);
    start = OSGetTime();
    while (fn_8004A9EC(&block) != 0) {
        CheckDiskTimeout(start);
    }
}

static inline void StopStreaming(void) {
    DVDCommandBlock block;
    s64 start;

    if (!__OSIsGcam && AudioBufferOn()) {
        fn_8004F8B0(0);
        fn_8004F8DC(0);
        fn_8004A81C(&block, NULL);
        start = OSGetTime();
        while (fn_8004A9EC(&block) != 0) {
            CheckDiskTimeout(start);
        }
        fn_8004F5F0(0);
    }
}

void fn_8004395C(void) {
    lbl_8053A450 = TRUE;
}

#pragma use_lmw_stmw on
void __OSReboot(u32 resetCode, BOOL forceMenu) {
    OSContext exceptionContext;
    u32 length;
    s64 start;

    OSDisableInterrupts();

    *(u32*)0x817FFFFC = 0;
    *(u32*)0x817FFFF8 = 0;
    *(u8*)0x800030E2 = 1;
    *(s32*)0x812FDFF0 = lbl_8053A448;
    *(s32*)0x812FDFEC = lbl_8053A44C;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    DVDInit();
    fn_8004AAE4(TRUE);
    fn_8004AAF4();

    lbl_8053A450 = FALSE;
    fn_8004AF90((DVDCBCallback)fn_8004395C);

    __OSMaskInterrupts(~0x1F);
    __OSUnmaskInterrupts(0x400);
    OSEnableInterrupts();

    start = OSGetTime();
    while (lbl_8053A450 != TRUE) {
        CheckDiskTimeout(start);
    }

    StopStreaming();

    ReadApploader(&lbl_804B4DA0, sizeof(AppLoaderHeader), OS_APPLOADER_OFFSET);
    length = ROUND_UP_32(lbl_804B4DA0.rebootSize);
    ReadApploader((void*)OS_BOOTROM_ADDR, length, lbl_804B4DA0.size + sizeof(AppLoaderHeader) + OS_APPLOADER_OFFSET);

    ICInvalidateRange((u8*)OS_BOOTROM_ADDR, length);
    OSDisableInterrupts();
    ICFlashInvalidate();
    fn_8004394C(OS_BOOTROM_ADDR);
}
#pragma use_lmw_stmw reset

void fn_80043CA8(s32 arg0, s32 arg1) {
    extern s32 lbl_8053A448;
    extern s32 lbl_8053A44C;
    lbl_8053A448 = arg0;
    lbl_8053A44C = arg1;
}

void OSRegisterResetFunction(OSResetFunctionInfo* info) {
    OSResetFunctionInfo* prev;
    OSResetFunctionInfo* next;
    OSResetFunctionInfo** tail;

    for (next = ResetFunctionQueue_8053A458.head; next != NULL && next->priority <= info->priority; next = next->next) {
    }

    if (next == NULL) {
        tail = &ResetFunctionQueue_8053A458.tail;
        prev = *tail;
        if (prev == NULL) {
            ResetFunctionQueue_8053A458.head = info;
        } else {
            prev->next = info;
        }
        info->prev = prev;
        info->next = NULL;
        *tail = info;
    } else {
        info->next = next;
        prev = next->prev;
        next->prev = info;
        info->prev = prev;
        if (prev == NULL) {
            ResetFunctionQueue_8053A458.head = info;
        } else {
            prev->next = info;
        }
    }
}

extern void ICFlashInvalidate(void);
extern void Reset(u32 resetCode);
extern void DCFlushRange(void* addr, u32 length);
extern u32 __OSMaskInterrupts(u32 mask);

#define OS_RESET_RESTART 0
#define OS_RESET_HOTRESET 1
#define OS_RESET_SHUTDOWN 2

extern u32 bootThisDol_8053A460;
extern void __OSStopAudioSystem(void);
extern BOOL __PADDisableRecalibration(BOOL disable);
extern OSSram* __OSLockSram(void);
extern BOOL __OSUnlockSram(BOOL commit);
extern BOOL __OSSyncSram(void);
extern void LCDisable(void);
extern void OSCancelThread(OSThread* thread);
extern void __OSReboot(u32 resetCode, BOOL forceMenu);

static inline BOOL CallResetFunctions(BOOL final) {
    OSResetFunctionInfo* info;
    BOOL err = FALSE;

    for (info = ResetFunctionQueue_8053A458.head; info != NULL && !err; info = info->next) {
        err |= !info->func(final);
    }
    err |= !__OSSyncSram();
    if (err) {
        return FALSE;
    }
    return TRUE;
}

static inline void KillThreads(void) {
    OSThread* thread;
    OSThread* next;

    for (thread = __OSActiveThreadQueue.head; thread != NULL; thread = next) {
        next = thread->linkActiveNext;
        switch (thread->state) {
        case OS_THREAD_STATE_READY:
        case OS_THREAD_STATE_WAITING:
            OSCancelThread(thread);
            break;
        }
    }
}

void fn_80043DA8(s32 resetCode) {
    OSDisableInterrupts();
    ((volatile u16*)0xCC002000)[1] = 0;
    ICFlashInvalidate();
    Reset(resetCode * 8);
}

#pragma use_lmw_stmw on
void OSResetSystem(s32 reset, u32 resetCode, BOOL forceMenu) {
    BOOL disableRecalibration;
    OSSram* sram;

    OSDisableScheduler();
    __OSStopAudioSystem();

    if (reset == OS_RESET_SHUTDOWN || (reset == OS_RESET_RESTART && bootThisDol_8053A460 != 0)) {
        disableRecalibration = __PADDisableRecalibration(TRUE);
    }

    while (!CallResetFunctions(FALSE)) {
    }

    if (reset == OS_RESET_HOTRESET && forceMenu) {
        sram = __OSLockSram();
        sram->flags |= 0x40;
        __OSUnlockSram(TRUE);
        while (!__OSSyncSram()) {
        }
    }

    OSDisableInterrupts();
    CallResetFunctions(TRUE);
    LCDisable();

    if (reset == OS_RESET_HOTRESET) {
        fn_80043DA8(resetCode);
    } else if (reset == OS_RESET_RESTART) {
        *(u32*)OSPhysicalToCached(0x30EC) = bootThisDol_8053A460;
        if (bootThisDol_8053A460 != 0) {
            __PADDisableRecalibration(disableRecalibration);
        }
        KillThreads();
        OSEnableScheduler();
        __OSReboot(resetCode, forceMenu);
    }

    KillThreads();
    memset(OSPhysicalToCached(0x40), 0, 0x8C);
    memset(OSPhysicalToCached(0xD4), 0, 0x14);
    memset(OSPhysicalToCached(0xF4), 0, 4);
    memset(OSPhysicalToCached(0x3000), 0, 0xC0);
    memset(OSPhysicalToCached(0x30C8), 0, 0xC);
    memset(OSPhysicalToCached(0x30E2), 0, 1);

    __PADDisableRecalibration(disableRecalibration);
}
#pragma use_lmw_stmw reset
u32 OSGetResetCode(void) {
    u32 resetCode;

    if (*(u8*)0x800030E2 != 0) {
        resetCode = OS_RESETCODE_RESTART;
    } else {
        resetCode = (__PIRegs[9] & ~7) / 8;
    }
    return resetCode;
}

extern u32 bootThisDol_8053A460;
extern __OSInterruptHandler* InterruptHandlerTable_8053A430;
extern void ExternalInterruptHandler(__OSException exception, OSContext* context);
BOOL fn_800440D8(BOOL boot) {
    BOOL prev = bootThisDol_8053A460;

    bootThisDol_8053A460 = boot;
    return prev;
}

void __OSResetSWInterruptHandler(s16 interrupt, OSContext* context) {
    OSResetCallback callback;

    lbl_8053A480 = __OSGetSystemTime();
    while (__OSGetSystemTime() - lbl_8053A480 < OSMicrosecondsToTicks(100) && !(__PIRegs[0] & 0x10000)) {
    }
    if (!(__PIRegs[0] & 0x10000)) {
        lbl_8053A470 = lbl_8053A46C = TRUE;
        __OSMaskInterrupts(OS_INTERRUPTMASK_PI_RSW);
        if (lbl_8053A468 != NULL) {
            callback = lbl_8053A468;
            lbl_8053A468 = NULL;
            callback();
        }
    }
    __PIRegs[0] = 2;
}

BOOL fn_800441DC(void) {
    BOOL enabled;
    BOOL state;
    u32 reg;
    s64 now;
    s64 fire;

    enabled = OSDisableInterrupts();
    now = __OSGetSystemTime();
    reg = __PIRegs[0];

    if (!(reg & 0x10000)) {
        if (!lbl_8053A46C) {
            lbl_8053A46C = TRUE;
            state = lbl_8053A478 ? TRUE : FALSE;
            lbl_8053A480 = now;
        } else {
            state = (lbl_8053A478 || OSMicrosecondsToTicks(100) < now - lbl_8053A480) ? TRUE : FALSE;
        }
    } else if (lbl_8053A46C) {
        lbl_8053A46C = FALSE;
        state = lbl_8053A470;
        if (state) {
            lbl_8053A478 = now;
        } else {
            lbl_8053A478 = 0;
        }
    } else if (lbl_8053A478 && now - lbl_8053A478 < OSMillisecondsToTicks(40)) {
        state = TRUE;
    } else {
        state = FALSE;
        lbl_8053A478 = 0;
    }

    lbl_8053A470 = state;

    if (*(u8*)0x800030E3 & 0x1F) {
        fire = (*(u8*)0x800030E3 & 0x1F) * 60;
        fire = __OSStartTime + OSSecondsToTicks(fire);
        if (fire < now) {
            now -= fire;
            now = now / OS_TIMER_CLOCK / 2;
            state = (now & 1) == 0 ? TRUE : FALSE;
        }
    }

    OSRestoreInterrupts(enabled);
    return state;
}

void fn_80044494(s32 chan, OSContext* context) {
    Scb_804B4DC0.sync = fn_800444F4(Scb_804B4DC0.sram + Scb_804B4DC0.offset, Scb_804B4DC0.offset, 0x40 - Scb_804B4DC0.offset);
    if (Scb_804B4DC0.sync) {
        Scb_804B4DC0.offset = 0x40;
    }
}

static inline BOOL ReadSram(void* buffer) {
    BOOL err;
    u32 cmd;

    DCInvalidateRange(buffer, 0x40);

    if (!EXILock(0, 1, NULL)) {
        return FALSE;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }

    cmd = 0x20000100;
    err = FALSE;
    err |= !EXIImm(0, &cmd, 4, 1, NULL);
    err |= !EXISync(0);
    err |= !EXIDma(0, buffer, 0x40, 0, NULL);
    err |= !EXISync(0);
    err |= !EXIDeselect(0);
    EXIUnlock(0);

    return !err;
}

extern void fn_80044494(s32 chan, OSContext* context);
BOOL fn_800444F4(void* buffer, u32 offset, u32 size) {
    BOOL err;
    u32 cmd;

    if (!EXILock(0, 1, fn_80044494)) {
        return FALSE;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }

    offset <<= 6;
    cmd = 0xA0000000 | (offset + 0x100);
    err = FALSE;
    err |= !EXIImm(0, &cmd, 4, 1, NULL);
    err |= !EXISync(0);
    err |= !fn_80071F64(0, buffer, size, 1);
    err |= !EXIDeselect(0);
    EXIUnlock(0);

    return !err;
}

extern u16 OSGetGbsMode(void);
extern void OSSetGbsMode(u16 mode);
#pragma auto_inline off
void __OSInitSram(void) {
    Scb_804B4DC0.locked = Scb_804B4DC0.enabled = FALSE;
    Scb_804B4DC0.sync = ReadSram(Scb_804B4DC0.sram);
    Scb_804B4DC0.offset = 0x40;
    OSSetGbsMode(OSGetGbsMode());
}
#pragma auto_inline reset

OSSram* __OSLockSram(void) {
    return LockSram(0);
}

OSSramEx* __OSLockSramEx(void) {
    return LockSram(sizeof(OSSram));
}

#pragma auto_inline off
#pragma use_lmw_stmw on
BOOL fn_80044800(BOOL commit, u32 offset) {
    u16* p;

    if (commit) {
        if (offset == 0) {
            OSSram* sram = (OSSram*)Scb_804B4DC0.sram;

            if ((sram->flags & 3u) > 2u) {
                sram->flags &= ~3u;
            }

            sram->checkSum = sram->checkSumInv = 0;
            for (p = (u16*)&sram->counterBias; p < (u16*)(Scb_804B4DC0.sram + sizeof(OSSram)); p++) {
                sram->checkSum += *p;
                sram->checkSumInv += ~*p;
            }
        }

        if (offset < Scb_804B4DC0.offset) {
            Scb_804B4DC0.offset = offset;
        }

        if (Scb_804B4DC0.offset <= sizeof(OSSram)) {
            OSSramEx* sram = (OSSramEx*)(Scb_804B4DC0.sram + sizeof(OSSram));

            if ((sram->gbs & 0x7C00u) == 0x5000u || (sram->gbs & 0xC0u) == 0xC0u) {
                sram->gbs = 0;
            }
        }

        Scb_804B4DC0.sync = fn_800444F4(Scb_804B4DC0.sram + Scb_804B4DC0.offset, Scb_804B4DC0.offset, 0x40 - Scb_804B4DC0.offset);
        if (Scb_804B4DC0.sync) {
            Scb_804B4DC0.offset = 0x40;
        }
    }

    Scb_804B4DC0.locked = FALSE;
    OSRestoreInterrupts(Scb_804B4DC0.enabled);
    return Scb_804B4DC0.sync;
}
#pragma use_lmw_stmw reset
#pragma auto_inline reset

BOOL __OSUnlockSram(BOOL commit) {
    return fn_80044800(commit, 0);
}

BOOL __OSUnlockSramEx(BOOL commit) {
    return fn_80044800(commit, sizeof(OSSram));
}

BOOL __OSSyncSram(void) {
    return Scb_804B4DC0.sync;
}

u32 fn_80044B94(void) {
    OSSram* sram;
    u32 mode;

    sram = LockSram(0);
    mode = (sram->flags & 4) ? 1 : 0;
    fn_80044800(FALSE, 0);
    return mode;
}

void fn_80044C14(u32 mode) {
    OSSram* sram;

    mode <<= 2;
    mode &= 4;

    sram = LockSram(0);
    if (mode == (sram->flags & 4)) {
        fn_80044800(FALSE, 0);
        return;
    }

    sram->flags &= ~4;
    sram->flags |= mode;
    fn_80044800(TRUE, 0);
}

u32 fn_80044CB8(void) {
    OSSram* sram;
    u32 on;

    sram = LockSram(0);
    on = (sram->flags & 0x80) >> 7;
    fn_80044800(FALSE, 0);
    return on;
}

void fn_80044D28(u32 on) {
    OSSram* sram;

    on <<= 7;
    on &= 0x80;

    sram = LockSram(0);
    if (on == (sram->flags & 0x80)) {
        fn_80044800(FALSE, 0);
        return;
    }

    sram->flags &= ~0x80;
    sram->flags |= on;
    fn_80044800(TRUE, 0);
}

u16 fn_80044DCC(s32 chan) {
    OSSramEx* sram;
    u16 id;

    sram = LockSram(sizeof(OSSram));
    id = sram->wirelessPadID[chan];
    fn_80044800(FALSE, sizeof(OSSram));
    return id;
}

#pragma auto_inline off
void fn_80044E50(s32 chan, u16 id) {
    OSSramEx* sram = LockSram(sizeof(OSSram));

    if (sram->wirelessPadID[chan] != id) {
        sram->wirelessPadID[chan] = id;
        fn_80044800(TRUE, sizeof(OSSram));
        return;
    }

    fn_80044800(FALSE, sizeof(OSSram));
}

#pragma auto_inline off
u16 OSGetGbsMode(void) {
    OSSramEx* sram = LockSram(sizeof(OSSram));
    u16 mode = sram->gbs;

    fn_80044800(FALSE, sizeof(OSSram));
    return mode;
}

#pragma auto_inline off
void OSSetGbsMode(u16 mode) {
    OSSramEx* sram;

    if ((mode & 0x7C00) == 0x5000 || (mode & 0xC0) == 0xC0) {
        mode = 0;
    }

    sram = LockSram(sizeof(OSSram));
    if (mode == sram->gbs) {
        fn_80044800(FALSE, sizeof(OSSram));
        return;
    }

    sram->gbs = mode;
    fn_80044800(TRUE, sizeof(OSSram));
}

#pragma auto_inline reset

extern void __OSSystemCallVectorStart(void);
extern void __OSSystemCallVectorEnd(void);
#pragma push
#pragma dont_inline on
void __OSInitSystemCall(void) {
    void* addr = OSPhysicalToCached(0x0C00);

    memcpy(addr, __OSSystemCallVectorStart, (u32)__OSSystemCallVectorEnd - (u32)__OSSystemCallVectorStart);
    DCFlushRangeNoSync(addr, 0x100);
    __sync();
    ICInvalidateRange(addr, 0x100);
}
#pragma pop
void fn_800450A8(void) {

}

#pragma dont_inline on
void __OSThreadInit(void) {
    OSThread* thread = &RunQueue_804B4E18.DefaultThread;
    OSThread* prev;
    s32 priority;

    thread->state = OS_THREAD_STATE_RUNNING;
    thread->attr = OS_THREAD_ATTR_DETACH;
    thread->priority = thread->base = 16;
    thread->suspend = 0;
    thread->val = (void*)-1;
    thread->mutex = NULL;
    OSInitThreadQueue(&thread->queueJoin);
    thread->queueMutex.head = thread->queueMutex.tail = NULL;

    __OSFPUContext = &thread->context;

    OSClearContext(&thread->context);
    OSSetCurrentContext(&thread->context);
    thread->stackBase = _stack_addr;
    thread->stackEnd = (u32*)_stack_end;
    *thread->stackEnd = OS_THREAD_STACK_MAGIC;

    SwitchThreadCallback_80539C20(__OSCurrentThread, thread);
    __OSCurrentThread = thread;
    OSClearStack(0);

    RunQueueBits_8053A488 = 0;
    RunQueueHint_8053A48C = FALSE;
    for (priority = OS_PRIORITY_MIN; priority <= OS_PRIORITY_MAX; priority++) {
        OSInitThreadQueue(&RunQueue_804B4E18.RunQueue[priority]);
    }

    OSInitThreadQueue(&__OSActiveThreadQueue);
    prev = __OSActiveThreadQueue.tail;
    if (prev == NULL) {
        __OSActiveThreadQueue.head = thread;
    } else {
        prev->linkActiveNext = thread;
    }
    thread->linkActivePrev = prev;
    thread->linkActiveNext = NULL;
    __OSActiveThreadQueue.tail = thread;

    OSClearContext(&RunQueue_804B4E18.IdleContext);
    Reschedule_8053A490 = 0;
}
#pragma dont_inline reset

void OSInitThreadQueue(OSThreadQueue* queue) {
    queue->head = queue->tail = NULL;
}

OSThread* fn_80045214(void) {
    return *(OSThread**)0x800000E4;
}

BOOL fn_80045220(OSThread* thread) {
    return (thread->state == OS_THREAD_STATE_MORIBUND || thread->state == 0) ? TRUE : FALSE;
}

s32 OSDisableScheduler(void) {
    BOOL enabled;
    s32 count;

    enabled = OSDisableInterrupts();
    count = Reschedule_8053A490++;
    OSRestoreInterrupts(enabled);
    return count;
}

s32 OSEnableScheduler(void) {
    BOOL enabled;
    s32 count;

    enabled = OSDisableInterrupts();
    count = Reschedule_8053A490--;
    OSRestoreInterrupts(enabled);
    return count;
}

void fn_800452D4(OSThread* thread) {
    OSThread* next;
    OSThreadQueue* queue;
    OSThread* prev;

    next = thread->link.next;
    queue = thread->queue;
    prev = thread->link.prev;
    if (next == NULL) {
        queue->tail = prev;
    } else {
        next->link.prev = prev;
    }
    if (prev == NULL) {
        queue->head = next;
    } else {
        prev->link.next = next;
    }
    if (queue->head == NULL) {
        RunQueueBits_8053A488 &= ~(1 << (31 - thread->priority));
    }
    thread->queue = NULL;
}

s32 fn_8004533C(OSThread* thread) {
    s32 priority;
    OSThread* blocked;
    OSMutex* mutex;

    priority = thread->base;
    for (mutex = thread->queueMutex.head; mutex != NULL; mutex = mutex->link.next) {
        blocked = mutex->queue.head;
        if (blocked != NULL && blocked->priority < priority) {
            priority = blocked->priority;
        }
    }
    return priority;
}

#pragma auto_inline off
OSThread* fn_80045378(OSThread* thread, s32 priority) {
    switch (thread->state) {
    case OS_THREAD_STATE_READY:
        fn_800452D4(thread);
        thread->priority = priority;
        SetRun(thread);
        break;
    case OS_THREAD_STATE_WAITING: {
        OSThread* next;
        OSThread* prev;

        // remove the thread from its queue
        next = thread->link.next;
        prev = thread->link.prev;
        if (next == NULL) {
            thread->queue->tail = prev;
        } else {
            next->link.prev = prev;
        }
        if (prev == NULL) {
            thread->queue->head = next;
        } else {
            prev->link.next = next;
        }

        thread->priority = priority;

        // put it back in priority order
        for (next = thread->queue->head; next != NULL && next->priority <= thread->priority;
             next = next->link.next) {
        }
        if (next == NULL) {
            prev = thread->queue->tail;
            if (prev == NULL) {
                thread->queue->head = thread;
            } else {
                prev->link.next = thread;
            }
            thread->link.prev = prev;
            thread->link.next = NULL;
            thread->queue->tail = thread;
        } else {
            thread->link.next = next;
            prev = next->link.prev;
            next->link.prev = thread;
            thread->link.prev = prev;
            if (prev == NULL) {
                thread->queue->head = thread;
            } else {
                prev->link.next = thread;
            }
        }

        if (thread->mutex != NULL) {
            return thread->mutex->thread;
        }
        break;
    }
    case OS_THREAD_STATE_RUNNING:
        RunQueueHint_8053A48C = TRUE;
        thread->priority = priority;
        break;
    }
    return NULL;
}
#pragma auto_inline reset

void fn_80045538(OSThread* thread, s32 priority) {
    do {
        if (thread->suspend > 0 || thread->priority <= priority) {
            break;
        }
        thread = fn_80045378(thread, priority);
    } while (thread != NULL);
}

static inline void UpdatePriority(OSThread* thread) {
    s32 priority;

    do {
        if (thread->suspend > 0) {
            break;
        }
        priority = fn_8004533C(thread);
        if (thread->priority == priority) {
            break;
        }
        thread = fn_80045378(thread, priority);
    } while (thread != NULL);
}

static inline void __OSSwitchThread(OSThread* nextThread) {
    SwitchThreadCallback_80539C20(__OSCurrentThread, nextThread);
    __OSCurrentThread = nextThread;
    OSSetCurrentContext(&nextThread->context);
    OSLoadContext(&nextThread->context);
}

#pragma auto_inline off
OSThread* SelectThread(BOOL yield) {
    OSContext* currentContext;
    OSThread* currentThread;
    OSThread* nextThread;
    OSThread* next;
    OSThreadQueue* queue;
    s32 priority;

    if (Reschedule_8053A490 > 0) {
        return NULL;
    }

    currentContext = fn_80041848();
    currentThread = __OSCurrentThread;
    if (currentContext != &currentThread->context) {
        return NULL;
    }

    if (currentThread != NULL) {
        if (currentThread->state == OS_THREAD_STATE_RUNNING) {
            if (!yield) {
                priority = __cntlzw(RunQueueBits_8053A488);
                if (currentThread->priority <= priority) {
                    return NULL;
                }
            }
            currentThread->state = OS_THREAD_STATE_READY;
            SetRun(currentThread);
        }

        if (!(currentThread->context.state & OS_CONTEXT_STATE_EXC) && fn_80041854(&currentThread->context) != 0) {
            return NULL;
        }
    }

    // nothing to run: idle until an interrupt readies a thread
    if (RunQueueBits_8053A488 == 0) {
        SwitchThreadCallback_80539C20(__OSCurrentThread, NULL);
        __OSCurrentThread = NULL;
        OSSetCurrentContext(&RunQueue_804B4E18.IdleContext);
        do {
            OSEnableInterrupts();
            while (RunQueueBits_8053A488 == 0) {
            }
            OSDisableInterrupts();
        } while (RunQueueBits_8053A488 == 0);
        OSClearContext(&RunQueue_804B4E18.IdleContext);
    }

    RunQueueHint_8053A48C = FALSE;

    priority = __cntlzw(RunQueueBits_8053A488);
    queue = &RunQueue_804B4E18.RunQueue[priority];
    nextThread = queue->head;
    next = nextThread->link.next;
    if (next == NULL) {
        queue->tail = NULL;
    } else {
        next->link.prev = NULL;
    }
    queue->head = next;
    if (queue->head == NULL) {
        RunQueueBits_8053A488 &= ~(1 << (31 - priority));
    }
    nextThread->queue = NULL;
    nextThread->state = OS_THREAD_STATE_RUNNING;
    __OSSwitchThread(nextThread);
    return nextThread;
}
#pragma auto_inline reset

void __OSReschedule(void) {
    if (RunQueueHint_8053A48C) {
        SelectThread(FALSE);
    }
}

void fn_800457E0(void) {
    BOOL enabled = OSDisableInterrupts();

    SelectThread(TRUE);
    OSRestoreInterrupts(enabled);
}

#pragma dont_inline on
#pragma use_lmw_stmw on
BOOL fn_8004581C(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, s32 priority, u16 attr) {
    BOOL enabled;
    u32 sp;
    OSThread* prev;
    s32 i;

    if (priority < OS_PRIORITY_MIN || priority > OS_PRIORITY_MAX) {
        return FALSE;
    }

    thread->state = OS_THREAD_STATE_READY;
    thread->attr = attr & OS_THREAD_ATTR_DETACH;
    thread->priority = thread->base = priority;
    thread->suspend = 1;
    thread->val = (void*)-1;
    thread->mutex = NULL;
    thread->queueJoin.head = thread->queueJoin.tail = NULL;
    thread->queueMutex.head = thread->queueMutex.tail = NULL;

    sp = (u32)stack & ~7;
    sp -= 8;
    ((u32*)sp)[0] = 0;
    ((u32*)sp)[1] = 0;
    fn_800419D8(&thread->context, (u32)func, sp);
    thread->context.lr = (u32)fn_80045A04;
    thread->context.gpr[3] = (u32)param;

    thread->stackBase = stack;
    thread->stackEnd = (u32*)((u32)stack - stackSize);
    *thread->stackEnd = OS_THREAD_STACK_MAGIC;
    thread->error = 0;
    thread->specific[0] = NULL;
    thread->specific[1] = NULL;

    enabled = OSDisableInterrupts();
    if (__OSErrorTable[OS_ERROR_FPE] != NULL) {
        thread->context.srr1 |= MSR_FE0 | MSR_FE1;
        thread->context.state |= OS_CONTEXT_STATE_FPSAVED;
        thread->context.fpscr = (lbl_80539C10 & FPSCR_ENABLE_BITS) | FPSCR_NI;
        for (i = 0; i < 32; i++) {
            *(u64*)&thread->context.fpr[i] = 0xFFFFFFFFFFFFFFFFLL;
            *(u64*)&thread->context.psf[i] = 0xFFFFFFFFFFFFFFFFLL;
        }
    }

    prev = __OSActiveThreadQueue.tail;
    if (prev == NULL) {
        __OSActiveThreadQueue.head = thread;
    } else {
        prev->linkActiveNext = thread;
    }
    thread->linkActivePrev = prev;
    thread->linkActiveNext = NULL;
    __OSActiveThreadQueue.tail = thread;

    OSRestoreInterrupts(enabled);
    return TRUE;
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

void fn_80045A04(void* val) {
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = __OSCurrentThread;

    OSClearContext(&currentThread->context);
    if (currentThread->attr & OS_THREAD_ATTR_DETACH) {
        OSThread* next = currentThread->linkActiveNext;
        OSThread* prev = currentThread->linkActivePrev;

        if (next == NULL) {
            __OSActiveThreadQueue.tail = prev;
        } else {
            next->linkActivePrev = prev;
        }
        if (prev == NULL) {
            __OSActiveThreadQueue.head = next;
        } else {
            prev->linkActiveNext = next;
        }
        currentThread->state = 0;
    } else {
        currentThread->state = OS_THREAD_STATE_MORIBUND;
        currentThread->val = val;
    }
    fn_8004370C(currentThread);
    fn_80046228(&currentThread->queueJoin);
    RunQueueHint_8053A48C = TRUE;
    if (RunQueueHint_8053A48C) {
        SelectThread(FALSE);
    }
    OSRestoreInterrupts(enabled);
}

#pragma auto_inline off
void OSCancelThread(OSThread* thread) {
    BOOL enabled;
    OSThread* next;
    OSThread* prev;

    enabled = OSDisableInterrupts();
    switch (thread->state) {
    case OS_THREAD_STATE_READY:
        if (thread->suspend <= 0) {
            fn_800452D4(thread);
        }
        break;
    case OS_THREAD_STATE_RUNNING:
        RunQueueHint_8053A48C = TRUE;
        break;
    case OS_THREAD_STATE_WAITING:
        next = thread->link.next;
        prev = thread->link.prev;
        if (next == NULL) {
            thread->queue->tail = prev;
        } else {
            next->link.prev = prev;
        }
        if (prev == NULL) {
            thread->queue->head = next;
        } else {
            prev->link.next = next;
        }
        thread->queue = NULL;
        if (thread->suspend <= 0 && thread->mutex != NULL) {
            UpdatePriority(thread->mutex->thread);
        }
        break;
    default:
        OSRestoreInterrupts(enabled);
        return;
    }

    OSClearContext(&thread->context);
    if (thread->attr & OS_THREAD_ATTR_DETACH) {
        next = thread->linkActiveNext;
        prev = thread->linkActivePrev;
        if (next == NULL) {
            __OSActiveThreadQueue.tail = prev;
        } else {
            next->linkActivePrev = prev;
        }
        if (prev == NULL) {
            __OSActiveThreadQueue.head = next;
        } else {
            prev->linkActiveNext = next;
        }
        thread->state = 0;
    } else {
        thread->state = OS_THREAD_STATE_MORIBUND;
    }
    fn_8004370C(thread);
    fn_80046228(&thread->queueJoin);
    if (RunQueueHint_8053A48C) {
        SelectThread(FALSE);
    }
    OSRestoreInterrupts(enabled);
}
#pragma auto_inline reset

void fn_80045CA4(OSThread* thread) {
    BOOL enabled = OSDisableInterrupts();

    thread->attr |= OS_THREAD_ATTR_DETACH;
    if (thread->state == OS_THREAD_STATE_MORIBUND) {
        OSThread* next = thread->linkActiveNext;
        OSThread* prev = thread->linkActivePrev;

        if (next == NULL) {
            __OSActiveThreadQueue.tail = prev;
        } else {
            next->linkActivePrev = prev;
        }
        if (prev == NULL) {
            __OSActiveThreadQueue.head = next;
        } else {
            prev->linkActiveNext = next;
        }
        thread->state = 0;
    }
    fn_80046228(&thread->queueJoin);
    OSRestoreInterrupts(enabled);
}

#pragma auto_inline off
s32 fn_80045D44(OSThread* thread) {
    BOOL enabled;
    s32 suspendCount;
    OSThread* next;
    OSThread* prev;

    enabled = OSDisableInterrupts();
    suspendCount = thread->suspend--;
    if (thread->suspend < 0) {
        thread->suspend = 0;
    } else if (thread->suspend == 0) {
        switch (thread->state) {
        case OS_THREAD_STATE_READY:
            thread->priority = fn_8004533C(thread);
            SetRun(thread);
            break;
        case OS_THREAD_STATE_WAITING:
            // remove the thread from its queue
            next = thread->link.next;
            prev = thread->link.prev;
            if (next == NULL) {
                thread->queue->tail = prev;
            } else {
                next->link.prev = prev;
            }
            if (prev == NULL) {
                thread->queue->head = next;
            } else {
                prev->link.next = next;
            }

            thread->priority = fn_8004533C(thread);

            // put it back in priority order
            for (next = thread->queue->head; next != NULL && next->priority <= thread->priority;
                 next = next->link.next) {
            }
            if (next == NULL) {
                prev = thread->queue->tail;
                if (prev == NULL) {
                    thread->queue->head = thread;
                } else {
                    prev->link.next = thread;
                }
                thread->link.prev = prev;
                thread->link.next = NULL;
                thread->queue->tail = thread;
            } else {
                thread->link.next = next;
                prev = next->link.prev;
                next->link.prev = thread;
                thread->link.prev = prev;
                if (prev == NULL) {
                    thread->queue->head = thread;
                } else {
                    prev->link.next = thread;
                }
            }

            if (thread->mutex != NULL) {
                UpdatePriority(thread->mutex->thread);
            }
            break;
        }

        if (RunQueueHint_8053A48C) {
            SelectThread(FALSE);
        }
    }
    OSRestoreInterrupts(enabled);
    return suspendCount;
}
#pragma auto_inline reset

#pragma auto_inline off
s32 fn_80045FCC(OSThread* thread) {
    BOOL enabled;
    s32 suspendCount;
    OSThread* next;
    OSThread* prev;

    enabled = OSDisableInterrupts();
    suspendCount = thread->suspend++;
    if (suspendCount == 0) {
        switch (thread->state) {
        case OS_THREAD_STATE_RUNNING:
            RunQueueHint_8053A48C = TRUE;
            thread->state = OS_THREAD_STATE_READY;
            break;
        case OS_THREAD_STATE_READY:
            fn_800452D4(thread);
            break;
        case OS_THREAD_STATE_WAITING:
            next = thread->link.next;
            prev = thread->link.prev;
            if (next == NULL) {
                thread->queue->tail = prev;
            } else {
                next->link.prev = prev;
            }
            if (prev == NULL) {
                thread->queue->head = next;
            } else {
                prev->link.next = next;
            }

            thread->priority = 32;
            prev = thread->queue->tail;
            if (prev == NULL) {
                thread->queue->head = thread;
            } else {
                prev->link.next = thread;
            }
            thread->link.prev = prev;
            thread->link.next = NULL;
            thread->queue->tail = thread;

            if (thread->mutex != NULL) {
                UpdatePriority(thread->mutex->thread);
            }
            break;
        }

        if (RunQueueHint_8053A48C) {
            SelectThread(FALSE);
        }
    }
    OSRestoreInterrupts(enabled);
    return suspendCount;
}
#pragma auto_inline reset

void fn_8004613C(OSThreadQueue* queue) {
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = __OSCurrentThread;
    OSThread* next;
    OSThread* prev;

    currentThread->state = OS_THREAD_STATE_WAITING;
    currentThread->queue = queue;

    for (next = queue->head; next != NULL && next->priority <= currentThread->priority; next = next->link.next) {
    }

    if (next == NULL) {
        prev = queue->tail;
        if (prev == NULL) {
            queue->head = currentThread;
        } else {
            prev->link.next = currentThread;
        }
        currentThread->link.prev = prev;
        currentThread->link.next = NULL;
        queue->tail = currentThread;
    } else {
        currentThread->link.next = next;
        prev = next->link.prev;
        next->link.prev = currentThread;
        currentThread->link.prev = prev;
        if (prev == NULL) {
            queue->head = currentThread;
        } else {
            prev->link.next = currentThread;
        }
    }

    RunQueueHint_8053A48C = TRUE;
    if (RunQueueHint_8053A48C) {
        SelectThread(FALSE);
    }
    OSRestoreInterrupts(enabled);
}

void fn_80046228(OSThreadQueue* queue) {
    BOOL enabled = OSDisableInterrupts();
    OSThread* thread;
    OSThread* next;

    while ((thread = queue->head) != NULL) {
        next = thread->link.next;
        if (next == NULL) {
            queue->tail = NULL;
        } else {
            next->link.prev = NULL;
        }
        queue->head = next;
        thread->state = OS_THREAD_STATE_READY;
        if (thread->suspend <= 0) {
            SetRun(thread);
        }
    }

    if (RunQueueHint_8053A48C) {
        SelectThread(FALSE);
    }
    OSRestoreInterrupts(enabled);
}

s32 fn_8004632C(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x2D4);
}

void OSClearStack(u8 val) {
    u32 sp;
    u32* p;
    u32 pattern;

    pattern = ((u32)val << 24) | ((u32)val << 16) | ((u32)val << 8) | (u32)val;
    sp = fn_800419AC();
    for (p = __OSCurrentThread->stackEnd + 1; (u32)p < sp; ++p) {
        *p = pattern;
    }
}

typedef struct OSCalendarTime {
    /* 0x00 */ s32 sec;
    /* 0x04 */ s32 min;
    /* 0x08 */ s32 hour;
    /* 0x0C */ s32 mday;
    /* 0x10 */ s32 mon;
    /* 0x14 */ s32 year;
    /* 0x18 */ s32 wday;
    /* 0x1C */ s32 yday;
    /* 0x20 */ s32 msec;
    /* 0x24 */ s32 usec;
} OSCalendarTime;

extern s32 lbl_80495FE8[12]; // YearDays
extern s32 lbl_80496018[12]; // LeapYearDays

static inline BOOL IsLeapYear(s32 year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

static inline s32 GetLeapDays(s32 year) {
    if (year < 1) {
        return 0;
    }
    return (year + 3) / 4 - (year - 1) / 100 + (year - 1) / 400;
}

s32 OSGetTick(void) {
    return M2C_ERROR(/* unknown instruction: mftb $r3, 0x10c */);
}

extern s64 OSGetTime(void);
s64 __OSGetSystemTime(void) {
    BOOL enabled;
    s64* timeAdjustAddr = (s64*)0x800030D8;
    s64 result;

    enabled = OSDisableInterrupts();
    result = *timeAdjustAddr + OSGetTime();
    OSRestoreInterrupts(enabled);
    return result;
}

#pragma peephole off
void fn_80046464(s32 days, OSCalendarTime* td) {
    s32 year;
    s32 n;
    s32 month;
    s32* md;

    td->wday = (days + 6) % 7;

    for (year = days / 365; days < (n = year * 365 + GetLeapDays(year)); year--) {
    }
    days -= n;
    td->year = year;
    td->yday = days;

    md = IsLeapYear(year) ? lbl_80496018 : lbl_80495FE8;
    for (month = 12; days < md[--month];) {
    }
    td->mon = month;
    td->mday = days - md[month] + 1;
}

#pragma use_lmw_stmw on
void fn_80046600(s64 ticks, OSCalendarTime* td) {
    s32 days;
    s32 secs;
    s64 d;

    d = ticks % OSSecondsToTicks((s64)1);
    if (d < 0) {
        d += OSSecondsToTicks((s64)1);
    }
    td->usec = (d * 8) / (OS_TIMER_CLOCK / 125000) % 1000;
    td->msec = d / (OS_TIMER_CLOCK / 1000) % 1000;

    ticks -= d;
    days = ticks / OSSecondsToTicks((s64)1) / 86400 + 730485;
    secs = ticks / OSSecondsToTicks((s64)1) % 86400;
    if (secs < 0) {
        days -= 1;
        secs += 86400;
    }

    fn_80046464(days, td);
    td->hour = secs / 60 / 60;
    td->min = secs / 60 % 60;
    td->sec = secs % 60;
}
#pragma use_lmw_stmw reset

#pragma peephole reset
extern void (*_ctors[])(void);
void __init_cpp(void) {
    void (**constructor)(void);

    for (constructor = _ctors; *constructor; constructor++) {
        (*constructor)();
    }
}

void fn_800468C4(const f32 (*src)[4], f32 (*dst)[4]) {
    const __vec2x32float__* s = (const __vec2x32float__*)src;
    __vec2x32float__* d = (__vec2x32float__*)dst;

    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
}

typedef f32 Mtx[3][4];
f32 fn_80070578(f32 x);                                  /* sinf */
f32 fn_8007059C(f32 x);                                  /* cosf */
void fn_80046B2C(Mtx m, char axis, f32 sinA, f32 cosA);  /* PSMTXRotTrig */
void fn_80046ABC(Mtx m, char axis, f32 rad) {
    f32 sinA;
    f32 cosA;

    sinA = fn_80070578(rad);
    cosA = fn_8007059C(rad);
    fn_80046B2C(m, axis, sinA, cosA);
}

#pragma push
#pragma fp_contract off
void fn_80046DFC(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    f32 tmp;

    tmp = 1.0f / (r - l);
    m[0][0] = (2.0f * tmp * scaleS);
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = ((-(r + l) * tmp) * scaleS) + transS;
    m[1][0] = 0.0f;

    tmp = 1.0f / (t - b);
    m[1][1] = (2.0f * tmp) * scaleT;
    m[1][2] = 0.0f;
    m[1][3] = ((-(t + b) * tmp) * scaleT) + transT;

    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 0.0f;
    m[2][3] = 1.0f;
}

typedef f32 Mtx44[4][4];
extern const f32 lbl_8053B308; /* 1.0f */
extern const f32 lbl_8053B30C; /* 2.0f */
extern const f32 lbl_8053B310; /* 0.0f */
extern const f32 lbl_8053B314; /* -1.0f */
void fn_80046FB4(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    f32 tmp;

    tmp = lbl_8053B308 / (r - l);
    m[0][0] = lbl_8053B30C * tmp;
    m[0][1] = lbl_8053B310;
    m[0][2] = lbl_8053B310;
    m[0][3] = tmp * -(r + l);

    tmp = lbl_8053B308 / (t - b);
    m[1][0] = lbl_8053B310;
    m[1][1] = lbl_8053B30C * tmp;
    m[1][2] = lbl_8053B310;
    m[1][3] = tmp * -(t + b);

    tmp = lbl_8053B308 / (f - n);
    m[2][0] = lbl_8053B310;
    m[2][1] = lbl_8053B310;
    m[2][2] = lbl_8053B314 * tmp;
    m[2][3] = -f * tmp;

    m[3][0] = lbl_8053B310;
    m[3][1] = lbl_8053B310;
    m[3][2] = lbl_8053B310;
    m[3][3] = lbl_8053B308;
}


void fn_80047130(const Vec* src, const Vec* normal, Vec* dst) {
    f32 cosA;
    Vec uI;
    Vec uN;

    uI.x = -src->x;
    uI.y = -src->y;
    uI.z = -src->z;

    fn_8004704C(&uI, &uI);
    fn_8004704C(normal, &uN);

    cosA = fn_800470D4(&uI, &uN);

    dst->x = 2.0f * uN.x * cosA - uI.x;
    dst->y = 2.0f * uN.y * cosA - uI.y;
    dst->z = 2.0f * uN.z * cosA - uI.z;

    fn_8004704C(dst, dst);
}

void __DVDInitWA(void) {
    NextCommandNumber_8053A4E4 = 0;
    CommandList_804B5810[0].cmd = -1;
    __DVDLowSetWAType(0, 0);
    OSInitAlarm();
}

#pragma use_lmw_stmw on
void __DVDInterruptHandler(s16 interrupt, OSContext* context) {
    u32 mask;
    DVDLowBss* bss = DVDLOW_BSS;
    u32 cause = 0;
    u32 reg;
    u32 intr;
    DVDLowCallback cb;
    OSContext exceptionContext;

    if (lbl_8053A4E0) {
        lbl_8053A4D0 = __OSGetSystemTime();
        lbl_80539C30 = FALSE;
        bss->Prev = bss->Curr;
        if (StopAtNextInt_8053A4A0 == TRUE) {
            cause |= 8;
        }
    }

    lbl_8053A4E0 = FALSE;
    StopAtNextInt_8053A4A0 = FALSE;

    reg = __DIRegs[0];
    mask = reg & 0x2A;
    intr = (reg & 0x54) & (mask << 1);

    if (intr & 0x40) {
        cause |= 8;
    }
    if (intr & 0x10) {
        cause |= 1;
    }
    if (intr & 4) {
        cause |= 2;
    }

    if (cause != 0) {
        ResetOccurred_8053A4B8 = FALSE;
        fn_8004061C(&bss->AlarmForTimeout);
    }

    __DIRegs[0] = intr | mask;

    if (ResetOccurred_8053A4B8 && __OSGetSystemTime() - LastResetEnd_8053A4B0 < OSMillisecondsToTicks(200)) {
        reg = __DIRegs[1];
        mask = reg & 2;
        intr = (reg & 4) & (mask << 1);
        if (intr & 4) {
            if (lbl_8053A4AC) {
                lbl_8053A4AC(4);
            }
            lbl_8053A4AC = NULL;
        }
        __DIRegs[1] = __DIRegs[1];
    } else if (WaitingCoverClose_8053A4BC) {
        reg = __DIRegs[1];
        mask = reg & 2;
        intr = (reg & 4) & (mask << 1);
        if (intr & 4) {
            cause |= 4;
        }
        __DIRegs[1] = intr | mask;
        WaitingCoverClose_8053A4BC = FALSE;
    } else {
        __DIRegs[1] = 0;
    }

    if ((cause & 8) && !lbl_8053A4C0) {
        cause &= ~8;
    }

    if (cause & 1) {
        if (ProcessNextCommand()) {
            return;
        }
    } else {
        bss->CommandList[0].cmd = -1;
        NextCommandNumber_8053A4E4 = 0;
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    if (cause != 0) {
        cb = Callback_8053A4A8;
        Callback_8053A4A8 = NULL;
        if (cb) {
            cb(cause);
        }
        lbl_8053A4C0 = FALSE;
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}
#pragma use_lmw_stmw reset

void fn_80047578(void) {
    s32 n = NextCommandNumber_8053A4E4;

    if (CommandList_804B5810[n].cmd == 1) {
        ++NextCommandNumber_8053A4E4;
        fn_8004766C(CommandList_804B5810[n].addr, CommandList_804B5810[n].length, CommandList_804B5810[n].offset, CommandList_804B5810[n].callback);
    } else if (CommandList_804B5810[n].cmd == 2) {
        ++NextCommandNumber_8053A4E4;
        fn_80047A94(CommandList_804B5810[n].offset, CommandList_804B5810[n].callback);
    }
}

void AlarmHandlerForTimeout(OSAlarm* alarm, OSContext* context) {
    OSContext exceptionContext;
    DVDLowCallback callback;

    __OSMaskInterrupts(0x400);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    callback = Callback_8053A4A8;
    Callback_8053A4A8 = NULL;
    if (callback != NULL) {
        callback(0x10);
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

void fn_8004766C(void* addr, u32 length, u32 offset, DVDLowCallback callback) {
    volatile u32* regs = (volatile u32*)0xCC006000;

    StopAtNextInt_8053A4A0 = FALSE;
    Callback_8053A4A8 = callback;
    lbl_8053A4E0 = TRUE;
    lbl_8053A4D8 = __OSGetSystemTime();

    regs[2] = 0xA8000000;
    regs[3] = offset >> 2;
    regs[4] = length;
    regs[5] = (u32)addr;
    regs[6] = length;
    lbl_8053A4A4 = length;
    regs[7] = 3;

    if (length > 0xA00000) {
        SetTimeoutAlarm(OSSecondsToTicks(20));
    } else {
        SetTimeoutAlarm(OSSecondsToTicks(10));
    }
}

void fn_8004777C(void* addr, u32 length, u32 offset, DVDLowCallback callback) {
    u32 newOffset;

    if ((offset & ~0x7FFF) == 0) {
        newOffset = 0;
    } else {
        newOffset = (offset & ~0x7FFF) + WorkAroundSeekLocation_8053A4C8;
    }

    CommandList_804B5810[0].cmd = 2;
    CommandList_804B5810[0].offset = newOffset;
    CommandList_804B5810[0].callback = callback;
    CommandList_804B5810[1].cmd = 1;
    CommandList_804B5810[1].addr = addr;
    CommandList_804B5810[1].length = length;
    CommandList_804B5810[1].offset = offset;
    CommandList_804B5810[1].callback = callback;
    CommandList_804B5810[2].cmd = -1;
    NextCommandNumber_8053A4E4 = 0;
    fn_80047A94(newOffset, callback);
}

#pragma use_lmw_stmw on
BOOL fn_800477FC(void* addr, u32 length, u32 offset, DVDLowCallback callback) {
    s64 diff;
    u32 prev;

    __DIRegs[6] = length;
    lbl_804B58D4.addr = addr;
    lbl_804B58D4.length = length;
    lbl_804B58D4.offset = offset;

    if (WorkAroundType_8053A4C4 == 0) {
        DoJustRead(addr, length, offset, callback);
    } else if (WorkAroundType_8053A4C4 == 1) {
        if (lbl_80539C30) {
            fn_8004777C(addr, length, offset, callback);
        } else if (!HitCache(&lbl_804B58D4, &lbl_804B58C8)) {
            DoJustRead(addr, length, offset, callback);
        } else {
            prev = (lbl_804B58C8.offset + lbl_804B58C8.length - 1) >> 15;
            if (prev == lbl_804B58D4.offset >> 15 || prev + 1 == lbl_804B58D4.offset >> 15) {
                diff = __OSGetSystemTime() - lbl_8053A4D0;
                if (OSMillisecondsToTicks(5) < diff) {
                    DoJustRead(addr, length, offset, callback);
                } else {
                    WaitBeforeRead(addr, length, offset, callback, OSMillisecondsToTicks(5) - diff + OSMicrosecondsToTicks(500));
                }
            } else {
                fn_8004777C(addr, length, offset, callback);
            }
        }
    }
    return TRUE;
}
#pragma use_lmw_stmw reset
BOOL fn_80047A94(u32 offset, DVDLowCallback callback) {
    volatile u32* regs = (volatile u32*)0xCC006000;

    Callback_8053A4A8 = callback;
    StopAtNextInt_8053A4A0 = FALSE;
    regs[2] = 0xAB000000;
    regs[3] = offset >> 2;
    regs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

BOOL DVDLowWaitCoverClose(DVDLowCallback callback) {
    Callback_8053A4A8 = callback;
    WaitingCoverClose_8053A4BC = TRUE;
    StopAtNextInt_8053A4A0 = FALSE;
    __DIRegs[1] = 2;
    return TRUE;
}

BOOL fn_80047B54(DVDDiskID* diskID, DVDLowCallback callback) {
    volatile u32* regs = (volatile u32*)0xCC006000;

    Callback_8053A4A8 = callback;
    StopAtNextInt_8053A4A0 = FALSE;
    regs[2] = 0xA8000040;
    regs[3] = 0;
    regs[4] = sizeof(DVDDiskID);
    regs[5] = (u32)diskID;
    regs[6] = sizeof(DVDDiskID);
    regs[7] = 3;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

BOOL DVDLowStopMotor(DVDLowCallback callback) {
    volatile u32* regs = (volatile u32*)0xCC006000;

    Callback_8053A4A8 = callback;
    StopAtNextInt_8053A4A0 = FALSE;
    regs[2] = 0xE3000000;
    regs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

BOOL fn_80047C84(DVDLowCallback callback) {
    volatile u32* regs = (volatile u32*)0xCC006000;

    Callback_8053A4A8 = callback;
    StopAtNextInt_8053A4A0 = FALSE;
    regs[2] = 0xE0000000;
    regs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

BOOL fn_80047D10(DVDDriveInfo* info, DVDLowCallback callback) {
    volatile u32* regs = (volatile u32*)0xCC006000;

    Callback_8053A4A8 = callback;
    StopAtNextInt_8053A4A0 = FALSE;
    regs[2] = 0x12000000;
    regs[4] = sizeof(DVDDriveInfo);
    regs[5] = (u32)info;
    regs[6] = sizeof(DVDDriveInfo);
    regs[7] = 3;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

BOOL fn_80047DAC(u32 subcmd, u32 length, u32 offset, DVDLowCallback callback) {
    volatile u32* regs = (volatile u32*)0xCC006000;

    Callback_8053A4A8 = callback;
    StopAtNextInt_8053A4A0 = FALSE;
    regs[2] = 0xE1000000 | subcmd;
    regs[3] = offset >> 2;
    regs[4] = length;
    regs[7] = 1;
    SetTimeoutAlarm(OSSecondsToTicks(10));
    return TRUE;
}

BOOL fn_80047E44(u32 subcmd, DVDLowCallback callback) {
    volatile u32* regs = (volatile u32*)0xCC006000;

    Callback_8053A4A8 = callback;
    StopAtNextInt_8053A4A0 = FALSE;
    regs[2] = 0xE2000000 | subcmd;
    regs[7] = 1;
    OSCreateAlarm(&AlarmForTimeout_804B5878);
    OSSetAlarm(&AlarmForTimeout_804B5878, OSSecondsToTicks(10), AlarmHandlerForTimeout);
    return TRUE;
}

BOOL fn_80047ED0(BOOL enable, u32 size, DVDLowCallback callback) {
    volatile u32* regs = (volatile u32*)0xCC006000;

    Callback_8053A4A8 = callback;
    StopAtNextInt_8053A4A0 = FALSE;
    regs[2] = 0xE4000000 | (enable ? 0x10000 : 0) | size;
    regs[7] = 1;
    OSCreateAlarm(&AlarmForTimeout_804B5878);
    OSSetAlarm(&AlarmForTimeout_804B5878, OSSecondsToTicks(10), AlarmHandlerForTimeout);
    return TRUE;
}

void DVDLowReset(void) {
    volatile u32* piRegs = (volatile u32*)0xCC003000;
    u32 resetCode;
    s64 start;

    ((volatile u32*)0xCC006000)[1] = 2;
    resetCode = piRegs[9];
    piRegs[9] = (resetCode & ~4) | 1;
    start = __OSGetSystemTime();
    while (__OSGetSystemTime() - start < OSMicrosecondsToTicks(12)) {
    }
    piRegs[9] = resetCode | 5;
    ResetOccurred_8053A4B8 = TRUE;
    LastResetEnd_8053A4B0 = __OSGetSystemTime();
}

BOOL fn_80048028(void) {
    StopAtNextInt_8053A4A0 = TRUE;
    lbl_8053A4C0 = TRUE;
    return TRUE;
}

DVDLowCallback fn_8004803C(void) {
    volatile u32* regs = (volatile u32*)0xCC006000;
    DVDLowCallback old;

    regs[1] = 0;
    old = Callback_8053A4A8;
    WaitingCoverClose_8053A4BC = FALSE;
    Callback_8053A4A8 = NULL;
    return old;
}

void __DVDLowSetWAType(u32 type, u32 location) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    WorkAroundType_8053A4C4 = type;
    WorkAroundSeekLocation_8053A4C8 = location;
    OSRestoreInterrupts(enabled);
}

#pragma pop

BOOL fn_8004809C(OSAlarm* alarm) {
    if (alarm == &lbl_804B58A0) {
        return TRUE;
    }

    if (alarm == &AlarmForTimeout_804B5878) {
        return TRUE;
    }

    return FALSE;
}

void __DVDFSInit(void) {
    BootInfo_8053A4E8 = (OSBootInfo*)OSPhysicalToCached(0);
    FstStart_8053A4EC = (FSTEntry*)BootInfo_8053A4E8->FSTLocation;

    if (FstStart_8053A4EC) {
        MaxEntryNum_8053A4F4 = FstStart_8053A4EC[0].nextEntryOrLength;
        FstStringStart_8053A4F0 = (char*)&FstStart_8053A4EC[MaxEntryNum_8053A4F4];
    }
}

s32 fn_8004810C(const char* pathPtr) {
    const char* ptr;
    char* stringPtr;
    BOOL isDir;
    u32 length;
    u32 dirLookAt;
    u32 i;
    const char* origPathPtr = pathPtr;
    const char* extentionStart;
    BOOL illegal;
    BOOL extention;

    dirLookAt = lbl_8053A4F8;

    while (1) {
        if (*pathPtr == '\0') {
            return (s32)dirLookAt;
        } else if (*pathPtr == '/') {
            dirLookAt = 0;
            pathPtr++;
            continue;
        } else if (*pathPtr == '.') {
            if (*(pathPtr + 1) == '.') {
                if (*(pathPtr + 2) == '/') {
                    dirLookAt = FstStart_8053A4EC[dirLookAt].parentOrPosition;
                    pathPtr += 3;
                    continue;
                } else if (*(pathPtr + 2) == '\0') {
                    return (s32)FstStart_8053A4EC[dirLookAt].parentOrPosition;
                }
            } else if (*(pathPtr + 1) == '/') {
                pathPtr += 2;
                continue;
            } else if (*(pathPtr + 1) == '\0') {
                return (s32)dirLookAt;
            }
        }

        if (__DVDLongFileNameFlag == 0) {
            extention = FALSE;
            illegal = FALSE;

            for (ptr = pathPtr; (*ptr != '\0') && (*ptr != '/'); ptr++) {
                if (*ptr == '.') {
                    if ((ptr - pathPtr > 8) || (extention == TRUE)) {
                        illegal = TRUE;
                        break;
                    }
                    extention = TRUE;
                    extentionStart = ptr + 1;
                } else if (*ptr == ' ') {
                    illegal = TRUE;
                }
            }

            if ((extention == TRUE) && (ptr - extentionStart > 3)) {
                illegal = TRUE;
            }

            if (illegal) {
                fn_80041FB4("dvdfs.c", 387,
                            "DVDConvertEntrynumToPath(possibly DVDOpen or DVDChangeDir or DVDOpenDir): specified directory or file (%s) "
                            "doesn't match standard 8.3 format. This is a temporary restriction and will be removed soon\n",
                            origPathPtr);
            }
        } else {
            for (ptr = pathPtr; (*ptr != '\0') && (*ptr != '/'); ptr++) {
            }
        }

        isDir = (*ptr == '\0') ? FALSE : TRUE;
        length = (u32)(ptr - pathPtr);

        ptr = pathPtr;

        for (i = dirLookAt + 1; i < FstStart_8053A4EC[dirLookAt].nextEntryOrLength;
             i = entryIsDir(i) ? FstStart_8053A4EC[i].nextEntryOrLength : (i + 1)) {
            if ((entryIsDir(i) == FALSE) && (isDir == TRUE)) {
                continue;
            }

            stringPtr = FstStringStart_8053A4F0 + (FstStart_8053A4EC[i].isDirAndStringOff & 0x00FFFFFF);

            if (isSame(ptr, stringPtr) == TRUE) {
                goto next_hier;
            }
        }

        return -1;

    next_hier:
        if (!isDir) {
            return (s32)i;
        }

        dirLookAt = i;
        pathPtr += length + 1;
    }
}

BOOL fn_80048400(s32 entrynum, DVDFileInfo* fileInfo) {
    if (entrynum < 0 || entrynum >= MaxEntryNum_8053A4F4 || entryIsDir(entrynum)) {
        return FALSE;
    }

    fileInfo->startAddr = FstStart_8053A4EC[entrynum].parentOrPosition;
    fileInfo->length = FstStart_8053A4EC[entrynum].nextEntryOrLength;
    fileInfo->callback = NULL;
    fileInfo->cb.state = 0;
    return TRUE;
}

BOOL fn_80048474(const char* fileName, DVDFileInfo* fileInfo) {
    s32 entry;
    char currentDir[128];

    entry = fn_8004810C(fileName);
    if (entry < 0) {
        fn_800486C0(currentDir, sizeof(currentDir));
        OSReport("Warning: DVDOpen(): file '%s' was not found under %s.\n", fileName, currentDir);
        return FALSE;
    }

    if (entryIsDir(entry)) {
        return FALSE;
    }

    fileInfo->startAddr = FstStart_8053A4EC[entry].parentOrPosition;
    fileInfo->length = FstStart_8053A4EC[entry].nextEntryOrLength;
    fileInfo->callback = NULL;
    fileInfo->cb.state = 0;
    return TRUE;
}

#pragma auto_inline on /* entryToPath inlines this */
static u32 myStrncpy(char* dest, char* src, u32 maxlen) {
    u32 i = maxlen;

    while (i > 0 && *src != 0) {
        *dest++ = *src++;
        i--;
    }

    return maxlen - i;
}
#pragma auto_inline reset

BOOL fn_8004853C(DVDFileInfo* fileInfo) {
    fn_8004ADC0(&fileInfo->cb);
    return TRUE;
}

#pragma push
#pragma auto_inline on
#pragma inline_bottom_up on
#pragma inline_depth(1)
u32 fn_80048560(u32 entry, char* path, u32 maxlen) {
    char* name;
    u32 loc;

    if (entry == 0) {
        return 0;
    }

    name = FstStringStart_8053A4F0 + (FstStart_8053A4EC[entry].isDirAndStringOff & 0x00FFFFFF);
    loc = fn_80048560(FstStart_8053A4EC[entry].parentOrPosition, path, maxlen);

    if (loc == maxlen) {
        return loc;
    }

    *(path + loc++) = '/';
    loc += myStrncpy(path + loc, name, maxlen - loc);

    return loc;
}
#pragma pop
BOOL fn_800486C0(char* path, u32 maxlen) {
    return DVDConvertEntrynumToPath(lbl_8053A4F8, path, maxlen);
}

BOOL fn_80048784(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, DVDCallback callback, s32 prio) {
    if (!((0 <= offset) && (offset <= fileInfo->length))) {
        fn_80041FB4("dvdfs.c", 750, "DVDReadAsync(): specified area is out of the file  ");
    }
    if (!((0 <= offset + length) && (offset + length < fileInfo->length + 32))) {
        fn_80041FB4("dvdfs.c", 756, "DVDReadAsync(): specified area is out of the file  ");
    }

    fileInfo->callback = callback;
    fn_8004A59C(&fileInfo->cb, addr, length, (s32)(fileInfo->startAddr + offset), fn_80048844, prio);
    return TRUE;
}

void fn_80048844(s32 result, DVDCommandBlock* block) {
    DVDFileInfo* fileInfo = (DVDFileInfo*)block;

    if (fileInfo->callback) {
        fileInfo->callback(result, fileInfo);
    }
}

extern void fn_8004898C(s32 result, DVDCommandBlock* block);
s32 fn_80048874(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, s32 prio) {
    BOOL result;
    DVDCommandBlock* block;
    s32 state;
    BOOL enabled;
    s32 retVal;

    if (!((0 <= offset) && (offset <= fileInfo->length))) {
        fn_80041FB4("dvdfs.c", 820, "DVDRead(): specified area is out of the file  ");
    }
    if (!((0 <= offset + length) && (offset + length < fileInfo->length + 32))) {
        fn_80041FB4("dvdfs.c", 826, "DVDRead(): specified area is out of the file  ");
    }

    block = &fileInfo->cb;
    result = fn_8004A59C(block, addr, length, (s32)(fileInfo->startAddr + offset), fn_8004898C, prio);
    if (result == FALSE) {
        return -1;
    }

    enabled = OSDisableInterrupts();

    for (;;) {
        state = ((volatile DVDCommandBlock*)block)->state;
        if (state == 0) {
            retVal = (s32)block->transferredSize;
            break;
        }
        if (state == -1) {
            retVal = -1;
            break;
        }
        if (state == 10) {
            retVal = -3;
            break;
        }
        fn_8004613C(&__DVDThreadQueue);
    }

    OSRestoreInterrupts(enabled);
    return retVal;
}

void fn_8004898C(s32 result, DVDCommandBlock* block) {
    fn_80046228(&__DVDThreadQueue);
}

void fn_800489B0(void) {

}

void DVDInit(void) {
    if (!DVDInitialized_8053A548) {
        OSRegisterVersion(__DVDVersion);
        DVDInitialized_8053A548 = TRUE;
        __DVDFSInit();
        __DVDClearWaitingQueue();
        __DVDInitWA();
        bootInfo_8053A510 = (OSBootInfo*)0x80000000;
        IDShouldBe_8053A50C = &bootInfo_8053A510->DVDDiskID;
        __OSSetInterruptHandler(0x15, __DVDInterruptHandler);
        __OSUnmaskInterrupts(0x400);
        OSInitThreadQueue(&__DVDThreadQueue);
        ((volatile u32*)0xCC006000)[0] = 0x2A;
        ((volatile u32*)0xCC006000)[1] = 0;

        if (bootInfo_8053A510->magic == 0xE5207C22) {
            OSReport("load fst\n");
            __fstLoad();
        } else if (bootInfo_8053A510->magic != 0x0D15EA5E) {
            FirstTimeInBootrom_8053A544 = TRUE;
        }
    }
}

void fn_80048A80(void) {
    lbl_8053A54C = fn_80048A80;

    if (bootInfo_8053A510->FSTMaxLength < BB2_804B58E0.FSTLength) {
        fn_80041FB4("dvd.c", 650, "DVDChangeDisk(): FST in the new disc is too big.   ");
    }

    fn_800477FC(bootInfo_8053A510->FSTLocation, ROUND_UP_32(BB2_804B58E0.FSTLength), BB2_804B58E0.FSTPosition,
                fn_80048B14);
}

void fn_80048B14(u32 intType) {
    DVDCommandBlock* finished;

    if (intType == 16) {
        executing_8053A508->state = -1;
        fn_80048C4C();
        return;
    }

    if (intType & 1) {
        lbl_8053A53C = 0;
        __DVDFSInit();
        finished = executing_8053A508;
        executing_8053A508 = &DummyCommandBlock_804B5920;
        finished->state = 0;
        if (finished->callback) {
            (finished->callback)(0, finished);
        }
        stateReady();
    } else {
        fn_80048C80();
    }
}

void cbForStateError(u32 intType) {
    DVDCommandBlock* finished;

    if (intType == 16) {
        executing_8053A508->state = -1;
        fn_80048C4C();
        return;
    }

    fn_8004B56C();

    FatalErrorFlag_8053A520 = TRUE;
    finished = executing_8053A508;
    executing_8053A508 = &DummyCommandBlock_804B5920;
    if (finished->callback) {
        (finished->callback)(-1, finished);
    }

    if (lbl_8053A528) {
        lbl_8053A528 = FALSE;
        if (lbl_8053A52C) {
            (lbl_8053A52C)(0, finished);
        }
    }

    stateReady();
}

void fn_80048C4C(void) {
    __DVDStoreErrorCode(0x1234568);
    DVDReset();
    cbForStateError(0);
}

void fn_80048C80(void) {
    fn_80047C84(fn_80048D5C);
}

static inline BOOL CheckCancel(u32 resume) {
    DVDCommandBlock* finished;

    if (lbl_8053A528) {
        ResumeFromHere_8053A530 = resume;
        lbl_8053A528 = FALSE;
        finished = executing_8053A508;
        executing_8053A508 = &DummyCommandBlock_804B5920;
        finished->state = 10;
        if (finished->callback) {
            (*finished->callback)(-3, finished);
        }
        if (lbl_8053A52C) {
            (lbl_8053A52C)(0, finished);
        }
        stateReady();
        return TRUE;
    }
    return FALSE;
}

extern void fn_80048FF0(u32 intType); // cbForUnrecoveredError
extern void fn_8004979C(void);        // stateCoverClosed
extern void fn_80049908(void);        // stateMotorStopped

u32 fn_80048CA8(u32 error) {
    if (error == 0x20400) {
        lbl_8053A538 = error;
        return 1;
    }

    error &= 0xFFFFFF;

    if ((error == 0x62800) || (error == 0x23A00) || (error == 0xB5A01)) {
        return 0;
    }

    ++lbl_8053A53C;
    if (lbl_8053A53C == 2) {
        if (error == lbl_8053A538) {
            lbl_8053A538 = error;
            return 1;
        } else {
            lbl_8053A538 = error;
            return 2;
        }
    } else {
        lbl_8053A538 = error;
        if ((error == 0x31100) || (executing_8053A508->command == 5)) {
            return 2;
        } else {
            return 3;
        }
    }
}

void fn_80048D5C(u32 intType) {
    u32 status;
    u32 statusError;
    u32 errorCategory;
    u32 resume;

    if (intType == 16) {
        executing_8053A508->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (intType & 2) {
        executing_8053A508->state = -1;
        __DVDStoreErrorCode(0x1234567);
        DVDLowStopMotor(cbForStateError);
        return;
    }

    status = ((volatile u32*)0xCC006000)[8];
    statusError = status & 0xFF000000;
    errorCategory = fn_80048CA8(status);

    if (errorCategory == 1) {
        executing_8053A508->state = -1;
        __DVDStoreErrorCode(status);
        DVDLowStopMotor(cbForStateError);
        return;
    }

    if (errorCategory == 2 || errorCategory == 3) {
        resume = 0;
    } else if (statusError == 0x01000000) {
        resume = 4;
    } else if (statusError == 0x02000000) {
        resume = 6;
    } else if (statusError == 0x03000000) {
        resume = 3;
    } else {
        resume = 5;
    }

    if (CheckCancel(resume)) {
        return;
    }

    if (errorCategory == 2) {
        __DVDStoreErrorCode(status);
        fn_800490F0();
        return;
    }

    if (errorCategory == 3) {
        if ((status & 0xFFFFFF) == 0x31100) {
            fn_80047A94(executing_8053A508->offset, fn_80048FF0);
        } else {
            lbl_8053A54C(executing_8053A508);
        }
        return;
    }

    if (statusError == 0x01000000) {
        executing_8053A508->state = 5;
        fn_80049908();
        return;
    }
    if (statusError == 0x02000000) {
        executing_8053A508->state = 3;
        fn_8004979C();
        return;
    }
    if (statusError == 0x03000000) {
        executing_8053A508->state = 4;
        fn_80049908();
        return;
    }

    executing_8053A508->state = -1;
    __DVDStoreErrorCode(0x1234567);
    DVDLowStopMotor(cbForStateError);
}

void fn_80048FF0(u32 intType) {
    if (intType == 16) {
        executing_8053A508->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (intType & 1) {
        fn_800490F0();
    } else {
        fn_80047C84(fn_80049058);
    }
}

void fn_80049058(u32 intType) {
    if (intType == 16) {
        executing_8053A508->state = -1;
        fn_80048C4C();
        return;
    }

    if (intType & 2) {
        executing_8053A508->state = -1;
        __DVDStoreErrorCode(0x1234567);
        DVDLowStopMotor(cbForStateError);
    } else {
        executing_8053A508->state = -1;
        __DVDStoreErrorCode(((volatile u32*)0xCC006000)[8]);
        DVDLowStopMotor(cbForStateError);
    }
}

extern volatile u32 ResumeFromHere_8053A530;
extern void stateBusy_80049C44(DVDCommandBlock* block);
extern volatile BOOL PauseFlag_8053A514;
extern BOOL autoInvalidation_80539C44;
extern BOOL __DVDPushWaitingQueue(s32 prio, DVDCommandBlock* block);
extern void OSCreateAlarm(OSAlarm* alarm);
extern void OSSetAlarm(OSAlarm* alarm, s64 tick, void (*handler)(OSAlarm* alarm, OSContext* context));
extern void AlarmHandler(OSAlarm* alarm, OSContext* context);

#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSMillisecondsToTicks(msec) ((msec) * (OS_TIMER_CLOCK / 1000))

static inline BOOL issueCommand(s32 prio, DVDCommandBlock* block) {
    BOOL level;
    BOOL result;

    if (autoInvalidation_80539C44 &&
        (block->command == 1 || block->command == 4 || block->command == 5 || block->command == 14)) {
        DCInvalidateRange(block->addr, block->length);
    }

    level = OSDisableInterrupts();
    block->state = 2;
    result = __DVDPushWaitingQueue(prio, block);

    if (executing_8053A508 == NULL && PauseFlag_8053A514 == FALSE) {
        stateReady();
    }

    OSRestoreInterrupts(level);
    return result;
}

void fn_80049118(u32 intType) {
    if (intType == 16) {
        executing_8053A508->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (intType & 2) {
        executing_8053A508->state = -1;
        __DVDStoreErrorCode(0x1234567);
        DVDLowStopMotor(cbForStateError);
        return;
    }

    lbl_8053A53C = 0;

    if (CurrCommand_8053A524 == 4 || CurrCommand_8053A524 == 5 || CurrCommand_8053A524 == 13 ||
        CurrCommand_8053A524 == 15) {
        ResetRequired_8053A540 = TRUE;
    }

    if (!CheckCancel(2)) {
        executing_8053A508->state = 11;
        fn_80049908();
    }
}

void fn_80049270(void) {
    // CurrDiskID directly follows BB2
    DVDDiskID* currDiskID = (DVDDiskID*)(&BB2_804B58E0 + 1);

    switch ((s32)CurrCommand_8053A524) {
        case 3:
            if (fn_8004B474(currDiskID, executing_8053A508->id)) {
                memcpy(IDShouldBe_8053A50C, currDiskID, sizeof(DVDDiskID));
                executing_8053A508->state = 1;
                DCInvalidateRange(&BB2_804B58E0, sizeof(DVDBB2));
                lbl_8053A54C = fn_80049384;
                fn_80049384(executing_8053A508);
            } else {
                DVDLowStopMotor(fn_80049464);
            }
            break;
        default:
            if (fn_8006AEE4(currDiskID, IDShouldBe_8053A50C, sizeof(DVDDiskID)) != 0) {
                DVDLowStopMotor(fn_80049464);
            } else {
                lbl_8053A54C = fn_80049350;
                fn_80049350(executing_8053A508);
            }
            break;
    }
}

void fn_80049350(DVDCommandBlock* block) {
    fn_80047ED0(IDShouldBe_8053A50C->streaming, 10, fn_8004965C);
}

void fn_800493B8(u32 intType) {
    if (intType == 16) {
        executing_8053A508->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (intType & 1) {
        lbl_8053A53C = 0;
        fn_8004942C(executing_8053A508);
    } else {
        fn_80047C84(fn_80048D5C);
    }
}

void fn_8004942C(DVDCommandBlock* block) {
    fn_800477FC(&BB2_804B58E0, sizeof(DVDBB2), 0x420, fn_80049578);
}

void fn_80049464(u32 intType) {
    if (intType == 16) {
        executing_8053A508->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (intType & 2) {
        executing_8053A508->state = -1;
        __DVDStoreErrorCode(0x1234567);
        DVDLowStopMotor(cbForStateError);
        return;
    }

    lbl_8053A53C = 0;
    if (!CheckCancel(1)) {
        executing_8053A508->state = 6;
        fn_80049908();
    }
}

void fn_80049578(u32 intType) {
    if (intType == 16) {
        executing_8053A508->state = -1;
        fn_80048C4C();
        return;
    }

    if (intType & 1) {
        lbl_8053A53C = 0;
        fn_80048A80();
    } else {
        fn_80048C80();
    }
}

void fn_8004965C(u32 intType) {
    if (intType == 16) {
        executing_8053A508->state = -1;
        fn_80048C4C();
        return;
    }

    if (intType & 1) {
        lbl_8053A53C = 0;
        if (!CheckCancel(0)) {
            executing_8053A508->state = 1;
            stateBusy_80049C44(executing_8053A508);
        }
    } else {
        fn_80048C80();
    }
}

void AlarmHandler(OSAlarm* alarm, OSContext* context) {
    DVDReset();
    DCInvalidateRange(&lbl_804B5900, sizeof(DVDDiskID));
    lbl_8053A54C = fn_80049868;
    fn_80049868(executing_8053A508);
}

#pragma auto_inline on
void fn_8004979C(void) {
    DVDCommandBlock* finished;

    switch ((s32)CurrCommand_8053A524) {
        case 4:
        case 5:
        case 13:
        case 15:
            __DVDClearWaitingQueue();
            finished = executing_8053A508;
            executing_8053A508 = &DummyCommandBlock_804B5920;
            if (finished->callback) {
                (finished->callback)(-4, finished);
            }
            stateReady();
            break;
        default:
            DVDReset();
            OSCreateAlarm(&lbl_804B5950);
            OSSetAlarm(&lbl_804B5950, OSMillisecondsToTicks(1150), AlarmHandler);
            break;
    }
}
#pragma auto_inline reset

void fn_80049868(DVDCommandBlock* block) {
    fn_80047B54(&lbl_804B5900, fn_80049898);
}

void fn_80049898(u32 intType) {
    if (intType == 16) {
        executing_8053A508->state = -1;
        fn_80048C4C();
        return;
    }

    if (intType & 1) {
        lbl_8053A53C = 0;
        fn_80049270();
    } else {
        fn_80048C80();
    }
}

void cbForStateMotorStopped(u32 intType) {
    DVDCommandBlock* finished;

    ((volatile u32*)0xCC006000)[1] = 0;
    executing_8053A508->state = 3;

    switch ((s32)CurrCommand_8053A524) {
        case 4:
        case 5:
        case 13:
        case 15:
            __DVDClearWaitingQueue();
            finished = executing_8053A508;
            executing_8053A508 = &DummyCommandBlock_804B5920;
            if (finished->callback) {
                (finished->callback)(-4, finished);
            }
            stateReady();
            break;
        default:
            DVDReset();
            OSCreateAlarm(&lbl_804B5950);
            OSSetAlarm(&lbl_804B5950, OSMillisecondsToTicks(1150), AlarmHandler);
            break;
    }
}

void stateReady(void) {
    DVDCommandBlock* finished;

    if (!__DVDCheckWaitingQueue()) {
        executing_8053A508 = NULL;
        return;
    }

    if (PauseFlag_8053A514) {
        PausingFlag_8053A518 = TRUE;
        executing_8053A508 = NULL;
        return;
    }

    executing_8053A508 = __DVDPopWaitingQueue();

    if (FatalErrorFlag_8053A520) {
        executing_8053A508->state = -1;
        finished = executing_8053A508;
        executing_8053A508 = &DummyCommandBlock_804B5920;
        if (finished->callback) {
            (finished->callback)(-1, finished);
        }
        stateReady();
        return;
    }

    CurrCommand_8053A524 = executing_8053A508->command;

    if (ResumeFromHere_8053A530) {
        switch ((s32)ResumeFromHere_8053A530) {
            case 2:
                executing_8053A508->state = 11;
                DVDLowWaitCoverClose(cbForStateMotorStopped);
                break;
            case 3:
                executing_8053A508->state = 4;
                DVDLowWaitCoverClose(cbForStateMotorStopped);
                break;
            case 4:
                executing_8053A508->state = 5;
                DVDLowWaitCoverClose(cbForStateMotorStopped);
                break;
            case 1:
            case 6:
            case 7:
                executing_8053A508->state = 3;
                fn_8004979C();
                break;
            case 5:
                executing_8053A508->state = -1;
                __DVDStoreErrorCode(CancelLastError_8053A534);
                DVDLowStopMotor(cbForStateError);
                break;
        }
        ResumeFromHere_8053A530 = 0;
    } else {
        executing_8053A508->state = 1;
        stateBusy_80049C44(executing_8053A508);
    }
}

void stateBusy_80049C44(DVDCommandBlock* block) {
    DVDCommandBlock* finished;

    lbl_8053A54C = stateBusy_80049C44;

    switch (block->command) {
        case 5:
            __DIRegs[1] = __DIRegs[1];
            block->currTransferSize = sizeof(DVDDiskID);
            fn_80047B54(block->addr, fn_80049F64);
            break;
        case 1:
        case 4:
            if (!block->length) {
                finished = executing_8053A508;
                executing_8053A508 = &DummyCommandBlock_804B5920;
                finished->state = 0;
                if (finished->callback) {
                    (finished->callback)(0, finished);
                }
                stateReady();
            } else {
                __DIRegs[1] = __DIRegs[1];
                block->currTransferSize = (block->length - block->transferredSize > 0x80000)
                                              ? 0x80000
                                              : (block->length - block->transferredSize);
                fn_800477FC((void*)((u8*)block->addr + block->transferredSize), block->currTransferSize,
                            block->offset + block->transferredSize, fn_80049F64);
            }
            break;
        case 2:
            __DIRegs[1] = __DIRegs[1];
            fn_80047A94(block->offset, fn_80049F64);
            break;
        case 3:
            DVDLowStopMotor(fn_80049F64);
            break;
        case 15:
            DVDLowStopMotor(fn_80049F64);
            break;
        case 6:
            __DIRegs[1] = __DIRegs[1];
            if (lbl_8053A51C) {
                executing_8053A508->currTransferSize = 0;
                fn_80047E44(0, fn_80049F64);
            } else {
                executing_8053A508->currTransferSize = 1;
                fn_80047DAC(0, block->length, block->offset, fn_80049F64);
            }
            break;
        case 7:
            __DIRegs[1] = __DIRegs[1];
            fn_80047DAC(0x10000, 0, 0, fn_80049F64);
            break;
        case 8:
            __DIRegs[1] = __DIRegs[1];
            lbl_8053A51C = TRUE;
            fn_80047DAC(0, 0, 0, fn_80049F64);
            break;
        case 9:
            __DIRegs[1] = __DIRegs[1];
            fn_80047E44(0, fn_80049F64);
            break;
        case 10:
            __DIRegs[1] = __DIRegs[1];
            fn_80047E44(0x10000, fn_80049F64);
            break;
        case 11:
            __DIRegs[1] = __DIRegs[1];
            fn_80047E44(0x20000, fn_80049F64);
            break;
        case 12:
            __DIRegs[1] = __DIRegs[1];
            fn_80047E44(0x30000, fn_80049F64);
            break;
        case 13:
            __DIRegs[1] = __DIRegs[1];
            fn_80047ED0(block->offset, block->length, fn_80049F64);
            break;
        case 14:
            __DIRegs[1] = __DIRegs[1];
            block->currTransferSize = sizeof(DVDDriveInfo);
            fn_80047D10(block->addr, fn_80049F64);
            break;
        default:
            (*lbl_80539C48)(block, fn_80049F64);
            break;
    }
}

BOOL fn_8004A59C(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback, s32 prio) {
    BOOL idle;

    block->command = 1;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(prio, block);
    return idle;
}

BOOL fn_8004A678(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback) {
    BOOL idle;

    block->command = 4;
    block->addr = addr;
    block->length = length;
    block->offset = offset;
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

BOOL DVDReadDiskID(DVDCommandBlock* block, DVDDiskID* diskID, DVDCBCallback callback) {
    BOOL idle;

    block->command = 5;
    block->addr = diskID;
    block->length = sizeof(DVDDiskID);
    block->offset = 0;
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

BOOL fn_8004A81C(DVDCommandBlock* block, DVDCBCallback callback) {
    BOOL idle;

    block->command = 7;
    block->callback = callback;

    idle = issueCommand(1, block);
    return idle;
}

BOOL DVDInquiryAsync(DVDCommandBlock* block, DVDDriveInfo* info, DVDCBCallback callback) {
    BOOL idle;

    block->command = 14;
    block->addr = info;
    block->length = sizeof(DVDDriveInfo);
    block->transferredSize = 0;
    block->callback = callback;

    idle = issueCommand(2, block);
    return idle;
}

void DVDReset(void) {
    DVDLowReset();
    ((volatile u32*)0xCC006000)[0] = 0x2A;
    ((volatile u32*)0xCC006000)[1] = ((volatile u32*)0xCC006000)[1];
    ResetRequired_8053A540 = FALSE;
    ResumeFromHere_8053A530 = 0;
}

s32 fn_8004A9EC(const DVDCommandBlock* block) {
    BOOL enabled;
    s32 retVal;

    enabled = OSDisableInterrupts();
    if (block->state == 3) {
        retVal = 1;
    } else {
        retVal = block->state;
    }
    OSRestoreInterrupts(enabled);
    return retVal;
}

s32 DVDGetDriveStatus(void) {
    BOOL enabled;
    s32 retVal;

    enabled = OSDisableInterrupts();
    if (FatalErrorFlag_8053A520) {
        retVal = -1;
    } else if (PausingFlag_8053A518) {
        retVal = 8;
    } else if (executing_8053A508 == NULL) {
        retVal = 0;
    } else if (executing_8053A508 == &DummyCommandBlock_804B5920) {
        retVal = 0;
    } else {
        retVal = fn_8004A9EC(executing_8053A508);
    }
    OSRestoreInterrupts(enabled);
    return retVal;
}

s32 fn_8004AAE4(s32 heap) {
    s32 prev = autoInvalidation_80539C44;

    autoInvalidation_80539C44 = heap;
    return prev;
}

#pragma auto_inline on /* DVDCancelAllAsync inlines this */
void fn_8004AAF4(void) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    PauseFlag_8053A514 = FALSE;
    if (PausingFlag_8053A518) {
        PausingFlag_8053A518 = FALSE;
        stateReady();
    }
    OSRestoreInterrupts(enabled);
}

BOOL fn_8004AB44(DVDCommandBlock* block, DVDCBCallback callback) {
    BOOL enabled;
    DVDLowCallback old;

    enabled = OSDisableInterrupts();

    switch (block->state) {
    case -1:
    case 0:
    case 10:
        if (callback) {
            (*callback)(0, block);
        }
        break;

    case 1:
        if (lbl_8053A528) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }

        lbl_8053A528 = TRUE;
        lbl_8053A52C = callback;
        if (block->command == 4 || block->command == 1) {
            fn_80048028();
        }
        break;

    case 2:
        fn_8004B27C(block);
        block->state = 10;
        if (block->callback) {
            (*block->callback)(-3, block);
        }
        if (callback) {
            (*callback)(0, block);
        }
        break;

    case 3:
        switch ((s32)block->command) {
        case 5:
        case 4:
        case 13:
        case 15:
            if (callback) {
                (*callback)(0, block);
            }
            break;

        default:
            if (lbl_8053A528) {
                OSRestoreInterrupts(enabled);
                return FALSE;
            }
            lbl_8053A528 = TRUE;
            lbl_8053A52C = callback;
            break;
        }
        break;

    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
        old = fn_8004803C();
        if (old != cbForStateMotorStopped) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }

        if (block->state == 4) {
            ResumeFromHere_8053A530 = 3;
        }
        if (block->state == 5) {
            ResumeFromHere_8053A530 = 4;
        }
        if (block->state == 6) {
            ResumeFromHere_8053A530 = 1;
        }
        if (block->state == 11) {
            ResumeFromHere_8053A530 = 2;
        }
        if (block->state == 7) {
            ResumeFromHere_8053A530 = 7;
        }

        executing_8053A508 = &DummyCommandBlock_804B5920;
        block->state = 10;
        if (block->callback) {
            (*block->callback)(-3, block);
        }
        if (callback) {
            (*callback)(0, block);
        }
        stateReady();
        break;

    case 8:
    case 9:
        break;
    }

    OSRestoreInterrupts(enabled);
    return TRUE;
}

#pragma auto_inline reset

s32 fn_8004ADC0(DVDCommandBlock* block) {
    BOOL result;
    s32 state;
    u32 command;
    BOOL enabled;

    result = fn_8004AB44(block, fn_8004AE6C);
    if (result == FALSE) {
        return -1;
    }

    enabled = OSDisableInterrupts();

    for (;;) {
        state = ((volatile DVDCommandBlock*)block)->state;
        if ((state == 0) || (state == -1) || (state == 10)) {
            break;
        }

        if (state == 3) {
            command = ((volatile DVDCommandBlock*)block)->command;
            if ((command == 4) || (command == 5) || (command == 13) || (command == 15)) {
                break;
            }
        }

        fn_8004613C(&__DVDThreadQueue);
    }

    OSRestoreInterrupts(enabled);
    return 0;
}

typedef struct DVDQueue DVDQueue;

struct DVDQueue {
    /* 0x00 */ DVDQueue* next;
    /* 0x04 */ DVDQueue* prev;
};

extern DVDQueue WaitingQueue_804B5978[4];

static inline DVDCommandBlock* PopWaitingQueuePrio(s32 prio) {
    DVDCommandBlock* tmp;
    BOOL enabled;
    DVDQueue* q;

    enabled = OSDisableInterrupts();
    q = &WaitingQueue_804B5978[prio];

    tmp = (DVDCommandBlock*)q->next;
    q->next = (DVDQueue*)tmp->next;
    tmp->next->prev = (DVDCommandBlock*)q;

    OSRestoreInterrupts(enabled);

    tmp->next = NULL;
    tmp->prev = NULL;
    return tmp;
}

extern DVDCommandBlock* __DVDPopWaitingQueue(void);

static inline void DVDPause(void) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    PauseFlag_8053A514 = TRUE;
    if (executing_8053A508 == NULL) {
        PausingFlag_8053A518 = TRUE;
    }
    OSRestoreInterrupts(enabled);
}

static inline BOOL DVDCancelAllAsync(DVDCBCallback callback) {
    BOOL enabled;
    DVDCommandBlock* p;
    BOOL retVal;

    enabled = OSDisableInterrupts();
    DVDPause();

    while ((p = __DVDPopWaitingQueue()) != NULL) {
        fn_8004AB44(p, NULL);
    }

    if (executing_8053A508) {
        retVal = fn_8004AB44(executing_8053A508, callback);
    } else {
        retVal = TRUE;
        if (callback) {
            callback(0, NULL);
        }
    }

    fn_8004AAF4(); // DVDResume
    OSRestoreInterrupts(enabled);
    return retVal;
}

DVDDiskID* fn_8004AE90(void) {
    return (DVDDiskID*)0x80000000;
}

BOOL fn_8004AE98(void) {
    BOOL enabled;
    s32 retVal;
    s32 state;
    u32 coverReg;

    enabled = OSDisableInterrupts();

    if (FatalErrorFlag_8053A520) {
        state = -1;
    } else if (PausingFlag_8053A518) {
        state = 8;
    } else {
        if (executing_8053A508 == NULL) {
            state = 0;
        } else if (executing_8053A508 == &DummyCommandBlock_804B5920) {
            state = 0;
        } else {
            state = executing_8053A508->state;
        }
    }

    switch (state) {
        case 1:
        case 2:
        case 9:
        case 10:
            retVal = TRUE;
            break;
        case -1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 11:
            retVal = FALSE;
            break;
        case 0:
        case 8:
            coverReg = ((volatile u32*)0xCC006000)[1];
            if (((coverReg >> 2) & 1) || (coverReg & 1)) {
                retVal = FALSE;
            } else if (ResumeFromHere_8053A530) {
                retVal = FALSE;
            } else {
                retVal = TRUE;
            }
            break;
    }

    OSRestoreInterrupts(enabled);
    return retVal;
}

void fn_8004AF90(DVDCBCallback callback) {
    BOOL enabled;

    enabled = OSDisableInterrupts();

    __DVDClearWaitingQueue();

    if (lbl_8053A528) {
        lbl_8053A52C = callback;
    } else {
        if (executing_8053A508) {
            executing_8053A508->callback = NULL;
        }
        DVDCancelAllAsync(callback);
    }

    OSRestoreInterrupts(enabled);
}

BOOL fn_8004B0AC(OSAlarm* alarm) {
    if (alarm == &lbl_804B5950) {
        return TRUE;
    }
    return fn_8004809C(alarm);
}

void __DVDClearWaitingQueue(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        DVDQueue* q = &WaitingQueue_804B5978[i];

        q->next = q;
        q->prev = q;
    }
}

BOOL __DVDPushWaitingQueue(s32 prio, DVDCommandBlock* block) {
    BOOL enabled = OSDisableInterrupts();
    DVDQueue* q = &WaitingQueue_804B5978[prio];

    q->prev->next = (DVDQueue*)block;
    block->prev = (DVDCommandBlock*)q->prev;
    block->next = (DVDCommandBlock*)q;
    q->prev = (DVDQueue*)block;

    OSRestoreInterrupts(enabled);
    return TRUE;
}

DVDCommandBlock* __DVDPopWaitingQueue(void) {
    u32 i;
    BOOL enabled;
    DVDQueue* q;

    enabled = OSDisableInterrupts();

    for (i = 0; i < 4; i++) {
        q = &WaitingQueue_804B5978[i];
        if (q->next != q) {
            OSRestoreInterrupts(enabled);
            return PopWaitingQueuePrio(i);
        }
    }

    OSRestoreInterrupts(enabled);
    return NULL;
}

BOOL __DVDCheckWaitingQueue(void) {
    u32 i;
    BOOL enabled;
    DVDQueue* q;

    enabled = OSDisableInterrupts();

    for (i = 0; i < 4; i++) {
        q = &WaitingQueue_804B5978[i];
        if (q->next != q) {
            OSRestoreInterrupts(enabled);
            return TRUE;
        }
    }

    OSRestoreInterrupts(enabled);
    return FALSE;
}

BOOL fn_8004B27C(DVDCommandBlock* block) {
    BOOL enabled;
    DVDCommandBlock* prev;
    DVDCommandBlock* next;

    enabled = OSDisableInterrupts();
    prev = block->prev;
    next = block->next;
    if (prev == NULL || next == NULL) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }
    prev->next = next;
    next->prev = prev;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

extern u32 lbl_80496330[18]; /* ErrorTable */
u8 ErrorCode2Num(u32 errorCode) {
    u32 i;

    for (i = 0; i < 18; i++) {
        if (lbl_80496330[i] == errorCode) {
            return i;
        }
    }

    if (errorCode >= 0x100000 && errorCode <= 0x100008) {
        return 17;
    }
    return 29;
}

void __DVDStoreErrorCode(u32 error) {
    OSSramEx* sram;
    u32 num;

    if (error == 0x1234567) {
        num = 255;
    } else if (error == 0x1234568) {
        num = 254;
    } else {
        u32 category = error >> 24;
        u8 code = ErrorCode2Num(error & 0xFFFFFF);

        if (category >= 6) {
            category = 6;
        }
        num = code + category * 30;
    }

    sram = __OSLockSramEx();
    sram->dvdErrorCode = num;
    __OSUnlockSramEx(TRUE);
}

BOOL fn_8004B474(const DVDDiskID* id1, const DVDDiskID* id2) {
    if (id1->gameName[0] && id2->gameName[0] && fn_8006D7E8(id1->gameName, id2->gameName, 4)) {
        return FALSE;
    }
    if (!id1->company[0] || !id2->company[0] || fn_8006D7E8(id1->company, id2->company, 2)) {
        return FALSE;
    }
    if (id1->diskNumber != 0xFF && id2->diskNumber != 0xFF && id1->diskNumber != id2->diskNumber) {
        return FALSE;
    }
    if (id1->gameVersion != 0xFF && id2->gameVersion != 0xFF && id1->gameVersion != id2->gameVersion) {
        return FALSE;
    }
    return TRUE;
}

void fn_8004B56C(void) {
    if (lbl_8053A550 != NULL) {
        lbl_8053A550();
    }
}

void cb(s32 result, DVDCommandBlock* block) {
    if (result > 0) {
        switch (lbl_8053A558) {
            case 0:
                lbl_8053A558 = 1;
                fn_8004A678(block, bb2_8053A55C, ROUND_UP_32(sizeof(DVDBB2)), 0x420, cb);
                break;
            case 1:
                lbl_8053A558 = 2;
                fn_8004A678(block, bb2_8053A55C->FSTAddress, ROUND_UP_32(bb2_8053A55C->FSTLength),
                            bb2_8053A55C->FSTPosition, cb);
                break;
        }
    } else if (result == -1) {
    } else if (result == -4) {
        lbl_8053A558 = 0;
        DVDReset();
        DVDReadDiskID(block, idTmp_8053A560, cb);
    }
}

s32 DVDGetDriveStatus(void);
extern u8 bb2Buf_804B5998[ROUND_UP_32(sizeof(DVDBB2)) + 31];
void __fstLoad(void) {
    OSBootInfo* bootInfo;
    DVDDiskID* id;
    u8 idTmpBuf[sizeof(DVDDiskID) + 31];
    s32 state;
    void* arenaHi;
    static DVDCommandBlock block;

    arenaHi = (void*)OSGetArenaHi();
    bootInfo = (OSBootInfo*)0x80000000;
    idTmp_8053A560 = (DVDDiskID*)ROUND_UP_32(idTmpBuf);
    bb2_8053A55C = (DVDBB2*)ROUND_UP_32(bb2Buf_804B5998);

    DVDReset();
    DVDReadDiskID(&block, idTmp_8053A560, cb);
    while (TRUE) {
        state = DVDGetDriveStatus();
        if (state == 0) {
            break;
        }
    }

    bootInfo->FSTLocation = bb2_8053A55C->FSTAddress;
    bootInfo->FSTMaxLength = bb2_8053A55C->FSTMaxLength;
    id = &bootInfo->DVDDiskID;
    memcpy(id, idTmp_8053A560, sizeof(DVDDiskID));

    OSReport("\n");
    OSReport("  Game Name ... %c%c%c%c\n", id->gameName[0], id->gameName[1], id->gameName[2], id->gameName[3]);
    OSReport("  Company ..... %c%c\n", id->company[0], id->company[1]);
    OSReport("  Disk # ...... %d\n", id->diskNumber);
    OSReport("  Game ver .... %d\n", id->gameVersion);
    OSReport("  Streaming ... %s\n", (bootInfo->DVDDiskID.streaming == 0) ? "OFF" : "ON");
    OSReport("\n");
    OSSetArenaHi((s32)bb2_8053A55C->FSTAddress);
}

#pragma use_lmw_stmw on
void fn_8004B7DC(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;
    u32 reg;
    u32 inter = 0;
    s16 x;
    s16 y;

    reg = __VIRegs[24];
    if (reg & 0x8000) {
        __VIRegs[24] = reg & ~0x8000;
        inter |= 1;
    }

    reg = __VIRegs[26];
    if (reg & 0x8000) {
        __VIRegs[26] = reg & ~0x8000;
        inter |= 2;
    }

    reg = __VIRegs[28];
    if (reg & 0x8000) {
        __VIRegs[28] = reg & ~0x8000;
        inter |= 4;
    }

    reg = __VIRegs[30];
    if (reg & 0x8000) {
        __VIRegs[30] = reg & ~0x8000;
        inter |= 8;
    }

    if ((inter & 4) || (inter & 8)) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        if (lbl_8053A584) {
            fn_8004D5E0(&x, &y);
            (*lbl_8053A584)(x, y);
        }
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
        return;
    }

    lbl_8053A56C++;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (lbl_8053A57C) {
        (*lbl_8053A57C)(lbl_8053A56C);
    }

    if (lbl_8053A570) {
        if (VISetRegs()) {
            lbl_8053A570 = 0;
            fn_80075508();
        }
    }

    if (lbl_8053A580) {
        OSClearContext(&exceptionContext);
        (*lbl_8053A580)(lbl_8053A56C);
    }

    fn_80046228(&lbl_8053A574);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}
#pragma use_lmw_stmw reset

extern void DVDLowReset(void);
extern volatile BOOL ResetRequired_8053A540;
VIRetraceCallback fn_8004BA50(VIRetraceCallback callback) {
    BOOL enabled;
    VIRetraceCallback prev = lbl_8053A57C;

    enabled = OSDisableInterrupts();
    lbl_8053A57C = callback;
    OSRestoreInterrupts(enabled);
    return prev;
}

VITiming* fn_8004BAD8(VITVMode mode) {
    VIData* data = &lbl_804963E8;

    switch (mode) {
        case VI_TVMODE_NTSC_INT:
            return &data->timing[0];
        case VI_TVMODE_NTSC_DS:
            return &data->timing[1];
        case VI_TVMODE_PAL_INT:
            return &data->timing[2];
        case VI_TVMODE_PAL_DS:
            return &data->timing[3];
        case VI_TVMODE_EURGB60_INT:
            return &data->timing[0];
        case VI_TVMODE_EURGB60_DS:
            return &data->timing[1];
        case VI_TVMODE_MPAL_INT:
            return &data->timing[4];
        case VI_TVMODE_MPAL_DS:
            return &data->timing[5];
        case VI_TVMODE_NTSC_PROG:
            return &data->timing[6];
        case VI_TVMODE_NTSC_3D:
            return &data->timing[7];
        case VI_TVMODE_DEBUG_PAL_INT:
            return &data->timing[2];
        case VI_TVMODE_DEBUG_PAL_DS:
            return &data->timing[3];
        case VI_TVMODE_GCA_INT:
            return &data->timing[8];
        case VI_TVMODE_GCA_PROG:
            return &data->timing[9];
    }
    return NULL;
}

#pragma dont_inline on
void fn_8004BB78(VITVMode mode) {
    VITiming* tm;
    u32 tv;
    u32 nonInter;
    volatile u32 a;

    tv = (u32)mode >> 2;
    nonInter = mode & 2;

    *(u32*)OSPhysicalToCached(0xCC) = tv;

    tm = fn_8004BAD8(mode);

    // reset the video interface and wait
    __VIRegs[1] = 2;
    for (a = 0; a < 1000; a += 8) {
    }
    __VIRegs[1] = 0;

    __VIRegs[3] = tm->hlw;
    __VIRegs[2] = tm->hce | (tm->hcs << 8);
    __VIRegs[5] = tm->hsy | (tm->hbe640 << 7);
    __VIRegs[4] = tm->hbs640 << 1;
    __VIRegs[0] = tm->equ;
    __VIRegs[7] = tm->prbOdd + tm->acv * 2 - 2;
    __VIRegs[6] = tm->psbOdd + 2;
    __VIRegs[9] = tm->prbEven + tm->acv * 2 - 2;
    __VIRegs[8] = tm->psbEven + 2;
    __VIRegs[11] = tm->bs1 | (tm->be1 << 5);
    __VIRegs[10] = tm->bs3 | (tm->be3 << 5);
    __VIRegs[13] = tm->bs2 | (tm->be2 << 5);
    __VIRegs[12] = tm->bs4 | (tm->be4 << 5);
    __VIRegs[36] = 0x2828;
    __VIRegs[27] = 1;
    __VIRegs[26] = 0x1001;
    __VIRegs[25] = tm->hlw + 1;
    __VIRegs[24] = (tm->nhlines / 2 + 1) | 0x1000;

    if (mode != VI_TVMODE_NTSC_PROG && mode != VI_TVMODE_NTSC_3D && mode != VI_TVMODE_GCA_PROG) {
        __VIRegs[1] = (nonInter << 2) | 1 | (tv << 8);
        __VIRegs[VI_CLOCK_SEL] = 0;
    } else {
        __VIRegs[1] = (tv << 8) | 5;
        __VIRegs[VI_CLOCK_SEL] = 1;
    }
}
#pragma dont_inline reset

void fn_8004C228(void) {
    BOOL enabled;
    u32 count;

    enabled = OSDisableInterrupts();
    count = lbl_8053A56C;
    do {
        fn_8004613C(&lbl_8053A574);
    } while (count == lbl_8053A56C);
    OSRestoreInterrupts(enabled);
}

void fn_8004C27C(VIPositionInfo* hv, u32* tfbb, u32* bfbb, u32* rtfbb, u32* rbfbb) {
    VIBss* vi = &lbl_804B5A08;
    u32 shifted;

    calcFbbs(hv->bufAddr, hv->PanPosX, hv->AdjustedPanPosY, hv->wordPerLine, (VIXFBMode)hv->FBMode, hv->AdjustedDispPosY, tfbb, bfbb);

    if (hv->threeD) {
        calcFbbs(hv->rbufAddr, hv->PanPosX, hv->AdjustedPanPosY, hv->wordPerLine, (VIXFBMode)hv->FBMode, hv->AdjustedDispPosY, rtfbb, rbfbb);
    }

    if (*tfbb < 0x01000000 && *bfbb < 0x01000000 && *rtfbb < 0x01000000 && *rbfbb < 0x01000000) {
        shifted = 0;
    } else {
        shifted = 1;
    }

    if (shifted) {
        *tfbb >>= 5;
        *bfbb >>= 5;
        *rtfbb >>= 5;
        *rbfbb >>= 5;
    }

    vi->regs[15] = *tfbb & 0xFFFF;
    lbl_8053A598 |= VI_BITMASK(15);
    vi->regs[14] = (*tfbb >> 16) | hv->xof << 8 | shifted << 12;
    lbl_8053A598 |= VI_BITMASK(14);
    vi->regs[19] = *bfbb & 0xFFFF;
    lbl_8053A598 |= VI_BITMASK(19);
    vi->regs[18] = *bfbb >> 16;
    lbl_8053A598 |= VI_BITMASK(18);

    if (hv->threeD) {
        vi->regs[17] = *rtfbb & 0xFFFF;
        lbl_8053A598 |= VI_BITMASK(17);
        vi->regs[16] = *rtfbb >> 16;
        lbl_8053A598 |= VI_BITMASK(16);
        vi->regs[21] = *rbfbb & 0xFFFF;
        lbl_8053A598 |= VI_BITMASK(21);
        vi->regs[20] = *rbfbb >> 16;
        lbl_8053A598 |= VI_BITMASK(20);
    }
}

void fn_8004C550(u16 dispPosY, u16 dispSizeY, u8 equ, u16 acv, u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven, BOOL black) {
    VIBss* vi = &lbl_804B5A08;
    u16 actualPrbOdd;
    u16 actualPrbEven;
    u16 actualPsbOdd;
    u16 actualPsbEven;
    u16 actualAcv;
    u16 c;
    u16 d;

    if (vi->regs[VI_CLOCK_SEL] & 1) {
        c = 1;
        d = 2;
    } else {
        c = 2;
        d = 1;
    }

    if (dispPosY % 2 == 0) {
        actualPrbOdd = prbOdd + d * dispPosY;
        actualPsbOdd = psbOdd + d * ((c * acv - dispSizeY) - dispPosY);
        actualPrbEven = prbEven + d * dispPosY;
        actualPsbEven = psbEven + d * ((c * acv - dispSizeY) - dispPosY);
    } else {
        actualPrbOdd = prbEven + d * dispPosY;
        actualPsbOdd = psbEven + d * ((c * acv - dispSizeY) - dispPosY);
        actualPrbEven = prbOdd + d * dispPosY;
        actualPsbEven = psbOdd + d * ((c * acv - dispSizeY) - dispPosY);
    }

    actualAcv = dispSizeY / c;

    if (black) {
        actualPrbOdd += 2 * actualAcv - 2;
        actualPsbOdd += 2;
        actualPrbEven += 2 * actualAcv - 2;
        actualPsbEven += 2;
        actualAcv = 0;
    }

    vi->regs[0] = equ | actualAcv << 4;
    lbl_8053A598 |= VI_BITMASK(0);
    vi->regs[7] = actualPrbOdd;
    lbl_8053A598 |= VI_BITMASK(7);
    vi->regs[6] = actualPsbOdd;
    lbl_8053A598 |= VI_BITMASK(6);
    vi->regs[9] = actualPrbEven;
    lbl_8053A598 |= VI_BITMASK(9);
    vi->regs[8] = actualPsbEven;
    lbl_8053A598 |= VI_BITMASK(8);
}

void fn_8004CF18(void) {
    extern s32 lbl_8053A5B8;
    VIBss* vi = &lbl_804B5A08;
    BOOL enabled;
    s32 regIndex;

    enabled = OSDisableInterrupts();
    lbl_8053A5A0 |= lbl_8053A590;
    lbl_8053A590 = 0;
    lbl_8053A5A8 |= lbl_8053A598;

    while (lbl_8053A598) {
        regIndex = cntlzd(lbl_8053A598);
        vi->shdwRegs[regIndex] = vi->regs[regIndex];
        lbl_8053A598 &= ~(1ULL << (63 - regIndex));
    }

    lbl_8053A570 = 1;
    lbl_8053A5B8 = vi->HorVer.bufAddr;
    OSRestoreInterrupts(enabled);
}

void fn_8004D048(void* fb) {
    VIBss* vi = &lbl_804B5A08;
    BOOL enabled = OSDisableInterrupts();

    vi->HorVer.bufAddr = (u32)fb;
    lbl_8053A5C0 = 1;
    fn_8004C27C(&vi->HorVer, &vi->HorVer.tfbb, &vi->HorVer.bfbb, &vi->HorVer.rtfbb, &vi->HorVer.rbfbb);
    OSRestoreInterrupts(enabled);
}

s32 fn_8004D0B4(void) {
    extern s32 lbl_8053A5B8;
    return lbl_8053A5B8;
}

s32 fn_8004D0BC(void) {
    extern s32 lbl_8053A5BC;
    return lbl_8053A5BC;
}

void fn_8004D0C4(BOOL black) {
    VIBss* vi = &lbl_804B5A08;
    VITiming* timing;
    BOOL enabled = OSDisableInterrupts();

    vi->HorVer.black = black;
    timing = vi->HorVer.timing;
    fn_8004C550(vi->HorVer.AdjustedDispPosY, vi->HorVer.DispSizeY, timing->equ, timing->acv, timing->prbOdd,
                timing->prbEven, timing->psbOdd, timing->psbEven, vi->HorVer.black);
    OSRestoreInterrupts(enabled);
}

s32 fn_8004D140(void) {
    extern volatile u32 lbl_8053A56C;
    return lbl_8053A56C;
}

void fn_8004D148(u32* hct, u32* vct) {
    u32 hcount;
    u32 vcount0;
    u32 vcount;

    vcount = __VIRegs[VI_VERT_COUNT] & 0x7FF;
    do {
        vcount0 = vcount;
        hcount = __VIRegs[VI_HORIZ_COUNT] & 0x7FF;
        vcount = __VIRegs[VI_VERT_COUNT] & 0x7FF;
    } while (vcount0 != vcount);
    *hct = hcount;
    *vct = vcount;
}

static inline u32 getCurrentHalfLine(void) {
    u32 hcount;
    u32 vcount;

    fn_8004D148(&hcount, &vcount);
    return ((vcount - 1) << 1) + (hcount - 1) / lbl_8053A5B0->hlw;
}

u32 fn_8004D184(void) {
    return getCurrentHalfLine() < lbl_8053A5B0->nhlines ? 1 : 0;
}

u32 fn_8004D1EC(void) {
    BOOL enabled = OSDisableInterrupts();
    u32 field = fn_8004D184() ^ 1;

    OSRestoreInterrupts(enabled);
    return field ^ (lbl_804B5AF8.AdjustedDispPosY & 1);
}

u32 fn_8004D288(void) {
    u32 halfLine;
    VITiming* timing = lbl_8053A5B0;
    BOOL enabled = OSDisableInterrupts();

    halfLine = getCurrentHalfLine();
    OSRestoreInterrupts(enabled);
    if (halfLine >= timing->nhlines) {
        halfLine -= timing->nhlines;
    }
    return halfLine >> 1;
}

u32 VIGetTvFormat(void) {
    extern u32 CurrTvMode_8053A5B4;
    u32 format;
    BOOL enabled = OSDisableInterrupts();

    switch (CurrTvMode_8053A5B4) {
        case 0: // VI_NTSC
        case 3: // VI_DEBUG
        case 6: // VI_GCA
            format = 0;
            break;
        case 1: // VI_PAL
        case 4: // VI_DEBUG_PAL
            format = 1;
            break;
        case 2: // VI_MPAL
        case 5: // VI_EURGB60
            format = CurrTvMode_8053A5B4;
            break;
    }
    OSRestoreInterrupts(enabled);
    return format;
}

u32 fn_8004D388(void) {
    u32 dtvStatus;
    BOOL enabled = OSDisableInterrupts();

    dtvStatus = __VIRegs[55] & 3;
    OSRestoreInterrupts(enabled);
    return dtvStatus & 1;
}

void fn_8004D3C4(u32 hct, u32 vct, s16* x, s16* y) {
    u32 halfLine = (vct - 1) * 2 + (hct - 1) / lbl_8053A5B0->hlw;

    if (lbl_804B5AF8.nonInter == 0) { // VI_INTERLACE
        if (halfLine < lbl_8053A5B0->nhlines) {
            if (halfLine < lbl_8053A5B0->equ * 3 + lbl_8053A5B0->prbOdd) {
                *y = -1;
            } else if (halfLine >= lbl_8053A5B0->nhlines - lbl_8053A5B0->psbOdd) {
                *y = -1;
            } else {
                *y = (s16)((halfLine - lbl_8053A5B0->equ * 3 - lbl_8053A5B0->prbOdd) & ~1);
            }
        } else {
            halfLine -= lbl_8053A5B0->nhlines;
            if (halfLine < lbl_8053A5B0->equ * 3 + lbl_8053A5B0->prbEven) {
                *y = -1;
            } else if (halfLine >= lbl_8053A5B0->nhlines - lbl_8053A5B0->psbEven) {
                *y = -1;
            } else {
                *y = (s16)(((halfLine - lbl_8053A5B0->equ * 3 - lbl_8053A5B0->prbEven) & ~1) + 1);
            }
        }
    } else if (lbl_804B5AF8.nonInter == 1) { // VI_NON_INTERLACE
        if (halfLine >= lbl_8053A5B0->nhlines) {
            halfLine -= lbl_8053A5B0->nhlines;
        }
        if (halfLine < lbl_8053A5B0->equ * 3 + lbl_8053A5B0->prbOdd) {
            *y = -1;
        } else if (halfLine >= lbl_8053A5B0->nhlines - lbl_8053A5B0->psbOdd) {
            *y = -1;
        } else {
            *y = (s16)((halfLine - lbl_8053A5B0->equ * 3 - lbl_8053A5B0->prbOdd) & ~1);
        }
    } else if (lbl_804B5AF8.nonInter == 2) { // VI_PROGRESSIVE
        if (halfLine < lbl_8053A5B0->nhlines) {
            if (halfLine < lbl_8053A5B0->equ * 3 + lbl_8053A5B0->prbOdd) {
                *y = -1;
            } else if (halfLine >= lbl_8053A5B0->nhlines - lbl_8053A5B0->psbOdd) {
                *y = -1;
            } else {
                *y = (s16)(halfLine - lbl_8053A5B0->equ * 3 - lbl_8053A5B0->prbOdd);
            }
        } else {
            halfLine -= lbl_8053A5B0->nhlines;
            if (halfLine < lbl_8053A5B0->equ * 3 + lbl_8053A5B0->prbEven) {
                *y = -1;
            } else if (halfLine >= lbl_8053A5B0->nhlines - lbl_8053A5B0->psbEven) {
                *y = -1;
            } else {
                *y = (s16)((halfLine - lbl_8053A5B0->equ * 3 - lbl_8053A5B0->prbEven) & ~1);
            }
        }
    }

    *x = (s16)(hct - 1);
}

extern void fn_8004D3C4(u32 hct, u32 vct, s16* x, s16* y);
void fn_8004D5E0(s16* x, s16* y) {
    u32 hcount;
    u32 vcount;

    fn_8004D148(&hcount, &vcount);
    fn_8004D3C4(hcount, vcount, x, y);
}

static inline f32 sqrtf(f32 x) {
    volatile f32 y;

    if (x > 0.0f) {
        f64 guess = __frsqrte((f64)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

void fn_8004D640(s8* px, s8* py, s8 max, s8 xy, s8 min) {
    int x = *px;
    int y = *py;
    int signX;
    int signY;
    int d;

    if (0 <= x) {
        signX = 1;
    } else {
        signX = -1;
        x = -x;
    }

    if (0 <= y) {
        signY = 1;
    } else {
        signY = -1;
        y = -y;
    }

    x = (x <= min) ? 0 : x - min;
    y = (y <= min) ? 0 : y - min;

    if (x == 0 && y == 0) {
        *px = *py = 0;
        return;
    }

    if (xy * y <= xy * x) {
        d = xy * x + (max - xy) * y;
        if (xy * max < d) {
            x = (s8)(xy * max * x / d);
            y = (s8)(xy * max * y / d);
        }
    } else {
        d = xy * y + (max - xy) * x;
        if (xy * max < d) {
            x = (s8)(xy * max * x / d);
            y = (s8)(xy * max * y / d);
        }
    }

    *px = (s8)(signX * x);
    *py = (s8)(signY * y);
}

void fn_8004D770(s8* px, s8* py, s8 radius, s8 min) {
    int x = *px;
    int y = *py;
    int squared;
    int length;

    if (-min < x && x < min) {
        x = 0;
    } else if (x > 0) {
        x -= min;
    } else {
        x += min;
    }

    if (-min < y && y < min) {
        y = 0;
    } else if (y > 0) {
        y -= min;
    } else {
        y += min;
    }

    squared = x * x + y * y;
    if (radius * radius < squared) {
        length = sqrtf(squared);
        x = (x * radius) / length;
        y = (y * radius) / length;
    }

    *px = x;
    *py = y;
}

// Dolphin SDK Pad.c, uninitialized data
typedef struct PADBss {
    /* 0x00 */ u32 type[PAD_MAX_CONTROLLERS];
    /* 0x10 */ PADStatus origin[PAD_MAX_CONTROLLERS]; // also lbl_804B5B60
    /* 0x40 */ u32 cmdProbeDevice[PAD_MAX_CONTROLLERS];
} PADBss; // size 0x50

#define __OSWirelessPadFixMode (*(u16*)0x800030E0)

extern PADBss lbl_804B5B50;
extern BOOL lbl_8053A5C8;                // Initialized
extern u32 lbl_8053A788;                 // __PADFixBits
extern const char* lbl_80539C78;         // __PADVersion
extern OSResetFunctionInfo lbl_80496800; // ResetFunctionInfo (Pad.c)
extern void fn_8004EADC(u32 spec);       // PADSetSpec
extern void fn_80075508(void);           // SIRefreshSamplingRate

#define SI_TYPE_MASK 0x18000000
#define SI_TYPE_GC 0x08000000
#define SI_GC_STANDARD 0x01000000

extern u32 lbl_80539C94; // CmdCalibrate
extern u32 lbl_8053A5D4; // RecalibrateBits

// DoReset, with Origin addressed from the start of Pad.c's .bss
static inline void DoResetBss(void) {
    u32 chanBit;

    lbl_80539C7C = __cntlzw(lbl_8053A5D0);
    if (lbl_80539C7C == 32) {
        return;
    }

    chanBit = PAD_CHAN0_BIT >> lbl_80539C7C;
    lbl_8053A5D0 &= ~chanBit;
    memset(&lbl_804B5B50.origin[lbl_80539C7C], 0, sizeof(PADStatus));
    fn_80075178(lbl_80539C7C, fn_8004DF44);
}

extern void fn_8004D640(s8* px, s8* py, s8 max, s8 xy, s8 min);
void fn_8004D918(PADStatus* status) {
    s32 i;

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++, status++) {
        if (status->err != PAD_ERR_NONE) {
            continue;
        }

        fn_8004D640(&status->stickX, &status->stickY, lbl_8045D440.maxStick, lbl_8045D440.xyStick, lbl_8045D440.minStick);
        fn_8004D640(&status->substickX, &status->substickY, lbl_8045D440.maxSubstick, lbl_8045D440.xySubstick, lbl_8045D440.minSubstick);
        ClampTrigger(&status->triggerLeft);
        ClampTrigger(&status->triggerRight);
    }
}

void fn_8004DA2C(PADStatus* status) {
    int i;

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++, status++) {
        if (status->err != PAD_ERR_NONE) {
            continue;
        }

        fn_8004D770(&status->stickX, &status->stickY, lbl_8045D440.radStick, lbl_8045D440.minStick);
        fn_8004D770(&status->substickX, &status->substickY, lbl_8045D440.radSubstick, lbl_8045D440.minSubstick);
        ClampTrigger(&status->triggerLeft);
        ClampTrigger(&status->triggerRight);
    }
}

#pragma dont_inline on
void fn_8004DB38(s32 chan) {
    PADStatus* origin;
    u32 chanBit;

    chanBit = PAD_CHAN0_BIT >> chan;
    origin = &lbl_804B5B60[chan];
    switch (lbl_80539C84 & 0x700) {
    case 0x000:
    case 0x500:
    case 0x600:
    case 0x700:
        origin->triggerLeft &= ~15;
        origin->triggerRight &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x100:
        origin->substickX &= ~15;
        origin->substickY &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x200:
        origin->substickX &= ~15;
        origin->substickY &= ~15;
        origin->triggerLeft &= ~15;
        origin->triggerRight &= ~15;
        break;
    case 0x300:
        break;
    case 0x400:
        break;
    }

    origin->stickX -= 128;
    origin->stickY -= 128;
    origin->substickX -= 128;
    origin->substickY -= 128;

    if (lbl_80539C80 & chanBit) {
        if (origin->stickX > 64 && (SIGetType(chan) & 0xFFFF0000) == SI_GC_CONTROLLER) {
            origin->stickX = 0;
        }
    }
}
#pragma dont_inline reset

void fn_8004DCDC(s32 chan, u32 error, OSContext* context) {
    if (!(error & 0xF)) {
        fn_8004DB38(lbl_80539C7C);
        PADEnable(lbl_80539C7C);
    }
    DoReset();
}

void fn_8004DDA0(s32 chan, u32 error, OSContext* context) {
    if (!(lbl_8053A5CC & (PAD_CHAN0_BIT >> chan))) {
        return;
    }
    if (!(error & 0xF)) {
        fn_8004DB38(chan);
    }
    if (error & 8) {
        PADDisable(chan);
    }
}

void fn_8004DE6C(s32 chan, u32 error, OSContext* context) {
    if (!(error & 0xF)) {
        PADEnable(lbl_80539C7C);
        lbl_8053A5D8 |= PAD_CHAN0_BIT >> lbl_80539C7C;
    }
    DoReset();
}

void fn_8004DF44(s32 chan, u32 type) {
    u32 chanBit;
    u32 recalibrate;
    BOOL rc = TRUE;
    u32 error;

    chanBit = PAD_CHAN0_BIT >> lbl_80539C7C;
    error = type & 0xFF;
    recalibrate = lbl_8053A5D4 & chanBit;
    lbl_8053A5D4 &= ~chanBit;

    if (error & 0xF) {
        DoResetBss();
        return;
    }

    type &= ~0xFF;
    lbl_804B5B50.type[lbl_80539C7C] = type;

    if ((type & SI_TYPE_MASK) != SI_TYPE_GC || !(type & SI_GC_STANDARD)) {
        DoResetBss();
        return;
    }

    if (lbl_80539C88 < PAD_SPEC_2) {
        PADEnable(lbl_80539C7C);
        DoResetBss();
        return;
    }

    if (!(type & SI_GC_WIRELESS) || (type & SI_WIRELESS_IR)) {
        if (recalibrate) {
            rc = SITransfer(lbl_80539C7C, &lbl_80539C94, 3, &lbl_804B5B50.origin[lbl_80539C7C], 10, fn_8004DCDC, 0);
        } else {
            rc = SITransfer(lbl_80539C7C, &lbl_80539C90, 1, &lbl_804B5B50.origin[lbl_80539C7C], 10, fn_8004DCDC, 0);
        }
    } else if ((type & SI_WIRELESS_FIX_ID) && !(type & SI_WIRELESS_CONT_MASK) && !(type & SI_WIRELESS_LITE)) {
        if (type & SI_WIRELESS_RECEIVED) {
            rc = SITransfer(lbl_80539C7C, &lbl_80539C90, 1, &lbl_804B5B50.origin[lbl_80539C7C], 10, fn_8004DCDC, 0);
        } else {
            rc = SITransfer(lbl_80539C7C, &lbl_804B5B50.cmdProbeDevice[lbl_80539C7C], 3, &lbl_804B5B50.origin[lbl_80539C7C], 8,
                            fn_8004DE6C, 0);
        }
    }

    if (!rc) {
        lbl_8053A5E0 |= chanBit;
        DoResetBss();
    }
}

void fn_8004E270(s32 chan, u32 type) {
    u32 error;
    u32 chanBit;

    chanBit = PAD_CHAN0_BIT >> chan;
    if (!(lbl_8053A5CC & chanBit)) {
        return;
    }

    error = type & 0xFF;
    type &= ~0xFF;

    lbl_8053A5D8 &= ~chanBit;
    lbl_8053A5DC &= ~chanBit;

    if (!(error & 0xF) && (type & SI_GC_WIRELESS) && (type & SI_WIRELESS_FIX_ID) &&
        (type & SI_WIRELESS_RECEIVED) && !(type & SI_WIRELESS_IR) &&
        !(type & SI_WIRELESS_CONT_MASK) && !(type & SI_WIRELESS_LITE)) {
        SITransfer(chan, &lbl_80539C90, 1, &lbl_804B5B60[chan], 10, fn_8004DDA0, 0);
    } else {
        PADDisable(chan);
    }
}

extern u32 lbl_8053A5D4; /* RecalibrateBits */
BOOL fn_8004E3B0(u32 mask) {
    BOOL enabled;
    u32 disableBits;

    enabled = OSDisableInterrupts();

    mask |= lbl_8053A5E0;
    lbl_8053A5E0 = 0;
    mask &= ~(lbl_8053A5D8 | lbl_8053A5DC);
    lbl_8053A5D0 |= mask;
    disableBits = lbl_8053A5D0 & lbl_8053A5CC;
    lbl_8053A5CC &= ~mask;
    lbl_8053A5E4 &= ~mask;

    if (lbl_80539C88 == PAD_SPEC_4) {
        lbl_8053A5D4 |= mask;
    }

    fn_80074920(disableBits);

    if (lbl_80539C7C == 32) {
        DoReset();
    }

    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL fn_8004E4C0(u32 mask) {
    BOOL enabled;
    u32 disableBits;

    enabled = OSDisableInterrupts();

    mask |= lbl_8053A5E0;
    lbl_8053A5E0 = 0;
    mask &= ~(lbl_8053A5D8 | lbl_8053A5DC);
    lbl_8053A5D0 |= mask;
    disableBits = lbl_8053A5D0 & lbl_8053A5CC;
    lbl_8053A5CC &= ~mask;
    lbl_8053A5E4 &= ~mask;

    if (!(*(u8*)0x800030E3 & 0x40)) {
        lbl_8053A5D4 |= mask;
    }

    fn_80074920(disableBits);

    if (lbl_80539C7C == 32) {
        DoReset();
    }

    OSRestoreInterrupts(enabled);
    return TRUE;
}

#pragma dont_inline on
#pragma use_lmw_stmw on
BOOL fn_8004E5D4(void) {
    s32 chan;

    if (lbl_8053A5C8) {
        return TRUE;
    }

    OSRegisterVersion(lbl_80539C78);

    if (__PADSpec) {
        fn_8004EADC(__PADSpec);
    }

    lbl_8053A5C8 = TRUE;

    if (lbl_8053A788 != 0) {
        s64 time = OSGetTime();

        __OSWirelessPadFixMode = (u16)(((time & 0xFFFF) + ((time >> 16) & 0xFFFF) + ((time >> 32) & 0xFFFF) +
                                        ((time >> 48) & 0xFFFF)) &
                                       0x3FFF);
        lbl_8053A5D4 = PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT;
    }

    for (chan = 0; chan < PAD_MAX_CONTROLLERS; ++chan) {
        lbl_804B5B50.cmdProbeDevice[chan] = (0x4D << 24) | (chan << 22) | ((__OSWirelessPadFixMode & 0x3FFF) << 8);
    }

    fn_80075508();
    OSRegisterResetFunction(&lbl_80496800);
    return fn_8004E3B0(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT);
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

#pragma use_lmw_stmw on
u32 fn_8004E724(PADStatus* status) {
    BOOL enabled;
    s32 chan;
    u32 data[2];
    u32 chanBit;
    u32 motor;

    enabled = OSDisableInterrupts();

    motor = 0;
    for (chan = 0; chan < PAD_MAX_CONTROLLERS; chan++, status++) {
        chanBit = PAD_CHAN0_BIT >> chan;

        if (lbl_8053A5E0 & chanBit) {
            fn_8004E3B0(0);
            status->err = PAD_ERR_NOT_READY;
            memset(status, 0, offsetof(PADStatus, err));
            continue;
        }

        if ((lbl_8053A5D0 & chanBit) || lbl_80539C7C == chan) {
            status->err = PAD_ERR_NOT_READY;
            memset(status, 0, offsetof(PADStatus, err));
            continue;
        }

        if (!(lbl_8053A5CC & chanBit)) {
            status->err = PAD_ERR_NO_CONTROLLER;
            memset(status, 0, offsetof(PADStatus, err));
            continue;
        }

        if (fn_80073BE4(chan)) {
            status->err = PAD_ERR_TRANSFER;
            memset(status, 0, offsetof(PADStatus, err));
            continue;
        }

        if (fn_80074778(chan) & SI_ERROR_NO_RESPONSE) {
            fn_80074A60(chan, data);

            if (lbl_8053A5D8 & chanBit) {
                status->err = PAD_ERR_NONE;
                memset(status, 0, offsetof(PADStatus, err));

                if (!(lbl_8053A5DC & chanBit)) {
                    lbl_8053A5DC |= chanBit;
                    fn_80075178(chan, fn_8004E270);
                }
                continue;
            }

            PADDisable(chan);

            status->err = PAD_ERR_NO_CONTROLLER;
            memset(status, 0, offsetof(PADStatus, err));
            continue;
        }

        if (!(SIGetType(chan) & SI_GC_NOMOTOR)) {
            motor |= chanBit;
        }

        if (!fn_80074A60(chan, data)) {
            status->err = PAD_ERR_TRANSFER;
            memset(status, 0, offsetof(PADStatus, err));
            continue;
        }

        if (data[0] & 0x80000000) {
            status->err = PAD_ERR_TRANSFER;
            memset(status, 0, offsetof(PADStatus, err));
            continue;
        }

        lbl_80539C8C(chan, status, data);

        if (status->button & PAD_ORIGIN) {
            status->err = PAD_ERR_TRANSFER;
            memset(status, 0, offsetof(PADStatus, err));
            SITransfer(chan, &lbl_80539C90, 1, &lbl_804B5B60[chan], 10, fn_8004DDA0, 0);
            continue;
        }

        status->err = PAD_ERR_NONE;
        status->button &= ~PAD_USE_ORIGIN;
    }

    OSRestoreInterrupts(enabled);
    return motor;
}
#pragma use_lmw_stmw reset

void fn_8004EA24(s32 chan, u32 command) {
    BOOL enabled;
    u32 chanBit;

    enabled = OSDisableInterrupts();
    chanBit = PAD_CHAN0_BIT >> chan;
    if ((lbl_8053A5CC & chanBit) && !(SIGetType(chan) & SI_GC_NOMOTOR)) {
        if (lbl_80539C88 < PAD_SPEC_2 && command == PAD_MOTOR_STOP_HARD) {
            command = PAD_MOTOR_STOP;
        }
        if (*(u8*)0x800030E3 & 0x20) {
            command = PAD_MOTOR_STOP;
        }
        fn_800747F4(chan, lbl_80539C84 | 0x400000 | (command & 3));
        fn_80074808();
    }
    OSRestoreInterrupts(enabled);
}

void fn_8004EADC(u32 spec) {
    __PADSpec = 0;
    switch (spec) {
        case PAD_SPEC_0:
            lbl_80539C8C = fn_8004EB3C;
            break;
        case PAD_SPEC_1:
            lbl_80539C8C = fn_8004ECB0;
            break;
        case PAD_SPEC_2:
        case PAD_SPEC_3:
        case PAD_SPEC_4:
        case PAD_SPEC_5:
            lbl_80539C8C = fn_8004EE24;
            break;
    }
    lbl_80539C88 = spec;
}

void fn_8004EB3C(s32 chan, PADStatus* status, u32 data[2]) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0008) ? PAD_BUTTON_A : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? PAD_BUTTON_B : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? PAD_BUTTON_X : 0;
    status->button |= ((data[0] >> 16) & 0x0001) ? PAD_BUTTON_Y : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? PAD_BUTTON_START : 0;
    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);
    status->triggerLeft = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];
    status->analogA = 0;
    status->analogB = 0;
    if (170 <= status->triggerLeft) {
        status->button |= PAD_TRIGGER_L;
    }
    if (170 <= status->triggerRight) {
        status->button |= PAD_TRIGGER_R;
    }
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

void fn_8004ECB0(s32 chan, PADStatus* status, u32 data[2]) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0080) ? PAD_BUTTON_A : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? PAD_BUTTON_B : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? PAD_BUTTON_X : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? PAD_BUTTON_Y : 0;
    status->button |= ((data[0] >> 16) & 0x0200) ? PAD_BUTTON_START : 0;
    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);
    status->triggerLeft = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];
    status->analogA = 0;
    status->analogB = 0;
    if (170 <= status->triggerLeft) {
        status->button |= PAD_TRIGGER_L;
    }
    if (170 <= status->triggerRight) {
        status->button |= PAD_TRIGGER_R;
    }
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

#pragma peephole off
void fn_8004EE24(s32 chan, PADStatus* status, u32 data[2]) {
    PADStatus* origin;

    status->button = (u16)((data[0] >> 16) & 0x3FFF);
    status->stickX = (s8)(data[0] >> 8);
    status->stickY = (s8)(data[0]);

    switch (lbl_80539C84 & 0x700) {
    case 0x000:
    case 0x500:
    case 0x600:
    case 0x700:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerLeft = (u8)((data[1] >> 8) & 0xF0);
        status->triggerRight = (u8)((data[1] >> 4) & 0xF0);
        status->analogA = (u8)(data[1] & 0xF0);
        status->analogB = (u8)((data[1] << 4) & 0xF0);
        break;
    case 0x100:
        status->substickX = (s8)((data[1] >> 24) & 0xF0);
        status->substickY = (s8)((data[1] >> 20) & 0xF0);
        status->triggerLeft = (u8)(data[1] >> 16);
        status->triggerRight = (u8)(data[1] >> 8);
        status->analogA = (u8)(data[1] & 0xF0);
        status->analogB = (u8)((data[1] << 4) & 0xF0);
        break;
    case 0x200:
        status->substickX = (s8)((data[1] >> 24) & 0xF0);
        status->substickY = (s8)((data[1] >> 20) & 0xF0);
        status->triggerLeft = (u8)((data[1] >> 16) & 0xF0);
        status->triggerRight = (u8)((data[1] >> 12) & 0xF0);
        status->analogA = (u8)(data[1] >> 8);
        status->analogB = (u8)(data[1]);
        break;
    case 0x300:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerLeft = (u8)(data[1] >> 8);
        status->triggerRight = (u8)(data[1]);
        status->analogA = 0;
        status->analogB = 0;
        break;
    case 0x400:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerLeft = 0;
        status->triggerRight = 0;
        status->analogA = (u8)(data[1] >> 8);
        status->analogB = (u8)(data[1]);
        break;
    }

    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;

    if ((lbl_804B5B50.type[chan] & 0xFFFF0000) == SI_GC_CONTROLLER &&
        ((status->button & PAD_USE_ORIGIN) ^ PAD_USE_ORIGIN)) {
        lbl_8053A5E4 |= PAD_CHAN0_BIT >> chan;
        status->stickX = 0;
        status->stickY = 0;
        status->substickX = 0;
        status->substickY = 0;
        return;
    }
    lbl_8053A5E4 &= ~(PAD_CHAN0_BIT >> chan);

    origin = &lbl_804B5B60[chan];
    status->stickX = ClampS8(status->stickX, origin->stickX);
    status->stickY = ClampS8(status->stickY, origin->stickY);
    status->substickX = ClampS8(status->substickX, origin->substickX);
    status->substickY = ClampS8(status->substickY, origin->substickY);
    status->triggerLeft = ClampU8(status->triggerLeft, origin->triggerLeft);
    status->triggerRight = ClampU8(status->triggerRight, origin->triggerRight);
}
#pragma peephole reset
void fn_8004F294(u32 mode) {
    BOOL enabled;
    u32 mask;

    enabled = OSDisableInterrupts();
    lbl_80539C84 = mode << 8;
    mask = lbl_8053A5CC;
    lbl_8053A5CC &= ~mask;
    lbl_8053A5D8 &= ~mask;
    lbl_8053A5DC &= ~mask;
    fn_80074920(mask);
    OSRestoreInterrupts(enabled);
}

BOOL fn_8004F308(BOOL final) {
    BOOL sync;

    if (lbl_8053A5E8 != NULL) {
        fn_8004F424(NULL);
    }

    if (!final) {
        sync = PADSync();
        if (!lbl_8053A5EC && sync) {
            lbl_8053A5EC = fn_8004E4C0(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT);
            return FALSE;
        }
        return sync;
    }

    lbl_8053A5EC = FALSE;
    return TRUE;
}

#pragma push
#pragma dont_inline on
void fn_8004F3C4(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;

    if (lbl_8053A5E8 != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        lbl_8053A5E8();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}
#pragma pop
PADSamplingCallback fn_8004F424(PADSamplingCallback callback) {
    PADSamplingCallback prev;

    prev = lbl_8053A5E8;
    lbl_8053A5E8 = callback;
    if (callback != NULL) {
        fn_800742F8(fn_8004F3C4);
    } else {
        fn_800743C4(fn_8004F3C4);
    }
    return prev;
}

BOOL __PADDisableRecalibration(BOOL disable) {
    BOOL enabled;
    BOOL prev;

    enabled = OSDisableInterrupts();
    prev = (*(u8*)0x800030E3 & 0x40) ? TRUE : FALSE;
    *(u8*)0x800030E3 &= ~0x40;
    if (disable) {
        *(u8*)0x800030E3 |= 0x40;
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

void fn_8004F538(u32 startAddr, u32 length) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    __DSPRegs[24] = (u16)((__DSPRegs[24] & ~0x3FF) | (startAddr >> 16));
    __DSPRegs[25] = (u16)((__DSPRegs[25] & ~0xFFE0) | (startAddr & 0xFFFF));
    __DSPRegs[27] = (u16)((__DSPRegs[27] & ~0x7FFF) | ((length >> 5) & 0xFFFF));
    OSRestoreInterrupts(enabled);
}

void fn_8004F5C0(void) {
    volatile u16* regs = (volatile u16*)0xCC005000;

    regs[27] |= 0x8000;
}

void fn_8004F5D8(void) {
    __DSPRegs[27] = (u16)(__DSPRegs[27] & ~0x8000);
}

void fn_8004F5F0(u32 state) {
    BOOL enabled;
    u32 volRight;
    u32 volLeft;

    if (state == fn_8004F6C8()) {
        return;
    }

    if (fn_8004F8A0() == 0 && state == AI_STREAM_START) {
        volRight = fn_8004F8F8();
        volLeft = fn_8004F8CC();
        fn_8004F8DC(0);
        fn_8004F8B0(0);

        enabled = OSDisableInterrupts();
        fn_8004FBF4();
        __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;
        OSRestoreInterrupts(enabled);

        // The original restores the volumes swapped
        fn_8004F8B0(volRight);
        fn_8004F8DC(volLeft);
    } else {
        __AIRegs[0] = (__AIRegs[0] & ~1) | state;
    }
}

u32 fn_8004F6C8(void) {
    return __AIRegs[0] & 1;
}

void fn_8004F6D8(u32 rate) {
    u32 state;
    u32 sampleRate;
    u8 volLeft;
    u8 volRight;
    BOOL enabled;

    if (rate == fn_8004F7B8()) {
        return;
    }

    __AIRegs[0] &= ~0x40;
    if (rate == 0) {
        volLeft = fn_8004F8CC();
        volRight = fn_8004F8F8();
        state = __AIRegs[0] & 1;
        sampleRate = fn_8004F8A0();
        fn_8004F8B0(0);
        fn_8004F8DC(0);

        enabled = OSDisableInterrupts();
        fn_8004FBF4();
        __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
        __AIRegs[0] = (__AIRegs[0] & ~2) | (sampleRate << 1);
        __AIRegs[0] = (__AIRegs[0] & ~1) | state;
        __AIRegs[0] |= 0x40;
        OSRestoreInterrupts(enabled);

        fn_8004F8B0(volLeft);
        fn_8004F8DC(volRight);
    }
}

u32 fn_8004F7B8(void) {
    return ((__AIRegs[0] >> 6) & 1) ^ 1;
}

void fn_8004F7CC(u32 rate) {
    BOOL enabled;
    u32 state;
    u8 volLeft;
    u8 volRight;
    u32 dspRate;

    if (rate == fn_8004F8A0()) {
        return;
    }

    state = __AIRegs[0] & 1;
    volLeft = fn_8004F8CC();
    volRight = fn_8004F8F8();
    fn_8004F8DC(0);
    fn_8004F8B0(0);

    dspRate = __AIRegs[0] & 0x40;
    __AIRegs[0] &= ~0x40;

    enabled = OSDisableInterrupts();
    fn_8004FBF4();
    __AIRegs[0] |= dspRate;
    __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
    __AIRegs[0] = (__AIRegs[0] & ~2) | (rate << 1);
    OSRestoreInterrupts(enabled);

    fn_8004F5F0(state);
    fn_8004F8B0(volLeft);
    fn_8004F8DC(volRight);
}

u32 fn_8004F8A0(void) {
    return (__AIRegs[0] >> 1) & 1;
}

// AIInit inlines the two volume setters
static inline void AISetStreamVolLeft(u8 volume) {
    __AIRegs[1] = (__AIRegs[1] & ~0xFF) | (volume & 0xFF);
}

static inline void AISetStreamVolRight(u8 volume) {
    __AIRegs[1] = (__AIRegs[1] & ~0xFF00) | ((volume & 0xFF) << 8);
}

void fn_8004F8B0(u8 volume) {
    AISetStreamVolLeft(volume);
}

u8 fn_8004F8CC(void) {
    return __AIRegs[1] & 0xFF;
}

void fn_8004F8DC(u8 volume) {
    AISetStreamVolRight(volume);
}

u8 fn_8004F8F8(void) {
    return (__AIRegs[1] >> 8) & 0xFF;
}

// AIInit
void fn_8004F908(u8* stack) {
    if (lbl_8053A608 == TRUE) {
        return;
    }

    OSRegisterVersion(lbl_80539C98);

    lbl_8053A610 = OSNanosecondsToTicks(31524);
    lbl_8053A618 = OSNanosecondsToTicks(42024);
    lbl_8053A620 = OSNanosecondsToTicks(42000);
    lbl_8053A628 = OSNanosecondsToTicks(63000);
    lbl_8053A630 = OSNanosecondsToTicks(3000);

    __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
    AISetStreamVolRight(0);
    AISetStreamVolLeft(0);
    __AIRegs[3] = 0;

    fn_8004F7CC(1);
    fn_8004F6D8(0);

    lbl_8053A5F8 = NULL;
    lbl_8053A5FC = NULL;
    lbl_8053A600 = stack;

    __OSSetInterruptHandler(5, fn_8004FAF0);
    __OSUnmaskInterrupts(0x04000000);
    __OSSetInterruptHandler(8, fn_8004FA74);
    __OSUnmaskInterrupts(0x800000);

    lbl_8053A608 = TRUE;
}

#pragma dont_inline on
void fn_8004FA74(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;

    __AIRegs[0] |= 8;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (lbl_8053A5F8 != NULL) {
        lbl_8053A5F8(__AIRegs[2]);
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

#pragma dont_inline on
void fn_8004FAF0(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;
    u16 tmp;

    tmp = __DSPRegs[5];
    tmp = (u16)((tmp & ~0xA0) | 8);
    __DSPRegs[5] = tmp;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    if (lbl_8053A5FC && !lbl_8053A60C) {
        lbl_8053A60C = TRUE;
        if (lbl_8053A600) {
            fn_8004FB9C(lbl_8053A5FC);
        } else {
            lbl_8053A5FC();
        }
        lbl_8053A60C = FALSE;
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

#pragma dont_inline reset

// __AI_SRC_INIT
#pragma use_lmw_stmw on
void fn_8004FBF4(void) {
    s64 rising_32khz = 0;
    s64 rising_48khz = 0;
    s64 diff = 0;
    s64 temp = 0;
    u32 temp0 = 0;
    u32 temp1 = 0;
    u32 done = 0;

    while (!done) {
        __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
        __AIRegs[0] &= ~2;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;

        temp0 = __AIRegs[2];
        while (temp0 == __AIRegs[2]) {
        }
        rising_32khz = OSGetTime();

        __AIRegs[0] = (__AIRegs[0] & ~2) | 2;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;

        temp1 = __AIRegs[2];
        while (temp1 == __AIRegs[2]) {
        }
        rising_48khz = OSGetTime();

        diff = rising_48khz - rising_32khz;
        __AIRegs[0] &= ~2;
        __AIRegs[0] &= ~1;

        if (diff < lbl_8053A610 - lbl_8053A630) {
            temp = lbl_8053A620;
            done = 1;
        } else if (diff >= lbl_8053A610 + lbl_8053A630 && diff < lbl_8053A618 - lbl_8053A630) {
            temp = lbl_8053A628;
            done = 1;
        } else {
            done = 0;
        }
    }

    while (rising_48khz + temp > OSGetTime()) {
    }
}
#pragma use_lmw_stmw reset

u32 fn_8004FE1C(void) {
    BOOL enabled;
    u32 val;

    enabled = OSDisableInterrupts();
    val = __DSPRegs[5] & 0x200;
    OSRestoreInterrupts(enabled);
    return val;
}

void fn_8004FE58(u32 type, u32 mainmem_addr, u32 aram_addr, u32 length) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    __DSPRegs[16] = (__DSPRegs[16] & ~0x3FF) | (mainmem_addr >> 16);
    __DSPRegs[17] = (__DSPRegs[17] & ~0xFFE0) | (mainmem_addr & 0xFFFF);
    __DSPRegs[18] = (__DSPRegs[18] & ~0x3FF) | (aram_addr >> 16);
    __DSPRegs[19] = (__DSPRegs[19] & ~0xFFE0) | (aram_addr & 0xFFFF);
    __DSPRegs[20] = (__DSPRegs[20] & ~0x8000) | (type << 15);
    __DSPRegs[20] = (__DSPRegs[20] & ~0x3FF) | (length >> 16);
    __DSPRegs[21] = (__DSPRegs[21] & ~0xFFE0) | (length & 0xFFFF);
    OSRestoreInterrupts(enabled);
}

u32 fn_8004FF48(u32 length) {
    u32 tmp;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    tmp = lbl_8053A648;
    lbl_8053A648 += length;
    *lbl_8053A650 = length;
    lbl_8053A650++;
    lbl_8053A64C--;
    OSRestoreInterrupts(enabled);
    return tmp;
}

#pragma dont_inline reset

#pragma dont_inline on
u32 fn_8004FFB0(u32* stackIndexAddr, u32 numEntries) {
    BOOL old;

    if (lbl_8053A654 == TRUE) {
        return 0x4000;
    }

    OSRegisterVersion(lbl_80539CA0);

    old = OSDisableInterrupts();

    lbl_8053A638 = NULL;

    __OSSetInterruptHandler(6, fn_8005007C);
    __OSUnmaskInterrupts(0x02000000);

    lbl_8053A648 = 0x4000;
    lbl_8053A64C = numEntries;
    lbl_8053A650 = stackIndexAddr;

    __DSPRegs[13] = (u16)((__DSPRegs[13] & ~0xFF) | (__DSPRegs[13] & 0xFF));

    fn_80050124();

    lbl_8053A654 = TRUE;

    OSRestoreInterrupts(old);

    return lbl_8053A648;
}
#pragma dont_inline reset
s32 fn_80050074(void) {
    extern s32 lbl_8053A63C;
    return lbl_8053A63C;
}

#pragma dont_inline on
void fn_8005007C(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;
    u16 tmp;

    tmp = __DSPRegs[5];
    tmp = (u16)((tmp & ~0x88) | 0x20);
    __DSPRegs[5] = tmp;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    if (lbl_8053A638) {
        lbl_8053A638();
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}
#pragma dont_inline reset
void fn_800500F4(void) {
    u16 tmp;

    tmp = __DSPRegs[5];
    tmp = (u16)((tmp & ~0x88) | 0x20);
    __DSPRegs[5] = tmp;
}

u16 fn_80050114(void) {
    return (u16)(__DSPRegs[5] & 0x20);
}

#pragma dont_inline on
void fn_80051918(void) {
    if (lbl_8053A66C == NULL && lbl_8053A660 != NULL) {
        lbl_8053A66C = lbl_8053A660;
        lbl_8053A660 = lbl_8053A660->next;
    }

    if (lbl_8053A66C != NULL) {
        if (lbl_8053A66C->length <= lbl_8053A678) {
            if (lbl_8053A66C->type == ARQ_TYPE_MRAM_TO_ARAM) {
                fn_8004FE58(lbl_8053A66C->type, lbl_8053A66C->source, lbl_8053A66C->dest, lbl_8053A66C->length);
            } else {
                fn_8004FE58(lbl_8053A66C->type, lbl_8053A66C->dest, lbl_8053A66C->source, lbl_8053A66C->length);
            }
            lbl_8053A674 = lbl_8053A66C->callback;
        } else if (lbl_8053A66C->type == ARQ_TYPE_MRAM_TO_ARAM) {
            fn_8004FE58(lbl_8053A66C->type, lbl_8053A66C->source, lbl_8053A66C->dest, lbl_8053A678);
        } else {
            fn_8004FE58(lbl_8053A66C->type, lbl_8053A66C->dest, lbl_8053A66C->source, lbl_8053A678);
        }

        lbl_8053A66C->length -= lbl_8053A678;
        lbl_8053A66C->source += lbl_8053A678;
        lbl_8053A66C->dest += lbl_8053A678;
    }
}
#pragma dont_inline reset

void fn_80051A18(void) {

}

void fn_80051A1C(void) {
    if (lbl_8053A670 != NULL) {
        lbl_8053A670((u32)lbl_8053A668);
        lbl_8053A668 = NULL;
        lbl_8053A670 = NULL;
    } else if (lbl_8053A674 != NULL) {
        lbl_8053A674((u32)lbl_8053A66C);
        lbl_8053A66C = NULL;
        lbl_8053A674 = NULL;
    }

    if (lbl_8053A658 != NULL) {
        if (lbl_8053A658->type == ARQ_TYPE_MRAM_TO_ARAM) {
            fn_8004FE58(lbl_8053A658->type, lbl_8053A658->source, lbl_8053A658->dest, lbl_8053A658->length);
        } else {
            fn_8004FE58(lbl_8053A658->type, lbl_8053A658->dest, lbl_8053A658->source, lbl_8053A658->length);
        }
        lbl_8053A670 = lbl_8053A658->callback;
        lbl_8053A668 = lbl_8053A658;
        lbl_8053A658 = lbl_8053A658->next;
    }

    if (lbl_8053A668 == NULL) {
        fn_80051918();
    }
}

#pragma dont_inline on
void fn_80051AE8(void) {
    if (lbl_8053A67C != TRUE) {
        OSRegisterVersion(lbl_80539CA8);
        lbl_8053A660 = NULL;
        lbl_8053A658 = NULL;
        lbl_8053A678 = ARQ_CHUNK_SIZE_DEFAULT;
        fn_8004FDD8(fn_80051A1C);
        lbl_8053A668 = NULL;
        lbl_8053A66C = NULL;
        lbl_8053A670 = NULL;
        lbl_8053A674 = NULL;
        lbl_8053A67C = TRUE;
    }
}

#pragma dont_inline on
void fn_80051B58(ARQRequest* request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length,
                 ARQCallback callback) {
    BOOL enabled;

    request->next = NULL;
    request->owner = owner;
    request->type = type;
    request->source = source;
    request->dest = dest;
    request->length = length;

    if (callback != NULL) {
        request->callback = callback;
    } else {
        request->callback = (ARQCallback)fn_80051A18;
    }

    enabled = OSDisableInterrupts();

    switch (priority) {
        case ARQ_PRIORITY_LOW:
            if (lbl_8053A660 != NULL) {
                lbl_8053A664->next = request;
            } else {
                lbl_8053A660 = request;
            }
            lbl_8053A664 = request;
            break;
        case ARQ_PRIORITY_HIGH:
            if (lbl_8053A658 != NULL) {
                lbl_8053A65C->next = request;
            } else {
                lbl_8053A658 = request;
            }
            lbl_8053A65C = request;
            break;
    }

    if (lbl_8053A668 == NULL && lbl_8053A66C == NULL) {
        if (lbl_8053A658 != NULL) {
            if (lbl_8053A658->type == ARQ_TYPE_MRAM_TO_ARAM) {
                fn_8004FE58(lbl_8053A658->type, lbl_8053A658->source, lbl_8053A658->dest, lbl_8053A658->length);
            } else {
                fn_8004FE58(lbl_8053A658->type, lbl_8053A658->dest, lbl_8053A658->source, lbl_8053A658->length);
            }
            lbl_8053A670 = lbl_8053A658->callback;
            lbl_8053A668 = lbl_8053A658;
            lbl_8053A658 = lbl_8053A658->next;
        }

        if (lbl_8053A668 == NULL) {
            fn_80051918();
        }
    }

    OSRestoreInterrupts(enabled);
}
#pragma dont_inline reset

#pragma dont_inline reset

u32 fn_80051CB4(void) {
    return (__DSPRegs[0] >> 15) & 1;
}

u32 fn_80051CC4(void) {
    return (__DSPRegs[2] >> 15) & 1;
}

u32 fn_80051CD4(void) {
    return (__DSPRegs[2] << 16) | __DSPRegs[3];
}

/* DSPSendMailToDSP */
void fn_80051CEC(u32 mail) {
    __DSPRegs[0] = mail >> 16;
    __DSPRegs[1] = mail;
}

void fn_80051D00(void) {
    BOOL enabled = OSDisableInterrupts();
    u16 reg = __DSPRegs[5];

    __DSPRegs[5] = (reg & ~0xA8) | 2;
    OSRestoreInterrupts(enabled);
}

#pragma dont_inline on
void fn_80051D40(void) {
    BOOL enabled;
    u16 reg;

    fn_80051E04("DSPInit(): Build Date: %s %s\n", "Apr 17 2003", "12:34:16");

    if (lbl_8053A680 != TRUE) {
        OSRegisterVersion(lbl_80539CB0);
        enabled = OSDisableInterrupts();
        __OSSetInterruptHandler(7, fn_8003A120);
        __OSUnmaskInterrupts(0x1000000);

        reg = __DSPRegs[5];
        reg = (reg & ~0xA8) | 0x800;
        __DSPRegs[5] = reg;
        reg = __DSPRegs[5];
        reg = reg & ~0xAC;
        __DSPRegs[5] = reg;

        lbl_8053A688 = NULL;
        lbl_8053A694 = NULL;
        lbl_8053A68C = NULL;
        lbl_8053A690 = NULL;
        lbl_8053A680 = TRUE;
        OSRestoreInterrupts(enabled);
    }
}
#pragma dont_inline reset
void fn_80051E04(char* str, ...) {
}

#pragma dont_inline on
void fn_80051E54(DSPTaskInfo* curr, DSPTaskInfo* next) {
    if (curr != NULL) {
        fn_80051CEC((u32)curr->dram_mmem_addr);
        while (fn_80051CB4() != 0) {
        }
        fn_80051CEC(curr->dram_length);
        while (fn_80051CB4() != 0) {
        }
        fn_80051CEC(curr->dram_addr);
        while (fn_80051CB4() != 0) {
        }
    } else {
        fn_80051CEC(0);
        while (fn_80051CB4() != 0) {
        }
        fn_80051CEC(0);
        while (fn_80051CB4() != 0) {
        }
        fn_80051CEC(0);
        while (fn_80051CB4() != 0) {
        }
    }

    fn_80051CEC((u32)next->iram_mmem_addr);
    while (fn_80051CB4() != 0) {
    }
    fn_80051CEC(next->iram_length);
    while (fn_80051CB4() != 0) {
    }
    fn_80051CEC(next->iram_addr);
    while (fn_80051CB4() != 0) {
    }

    if (next->state == 0) {
        fn_80051CEC(next->dsp_init_vector);
        while (fn_80051CB4() != 0) {
        }
        fn_80051CEC(0);
        while (fn_80051CB4() != 0) {
        }
        fn_80051CEC(0);
        while (fn_80051CB4() != 0) {
        }
        fn_80051CEC(0);
        while (fn_80051CB4() != 0) {
        }
    } else {
        fn_80051CEC(next->dsp_resume_vector);
        while (fn_80051CB4() != 0) {
        }
        fn_80051CEC((u32)next->dram_mmem_addr);
        while (fn_80051CB4() != 0) {
        }
        fn_80051CEC(next->dram_length);
        while (fn_80051CB4() != 0) {
        }
        fn_80051CEC(next->dram_addr);
        while (fn_80051CB4() != 0) {
        }
    }
}
#pragma dont_inline reset

#pragma dont_inline on
void fn_80051FF4(DSPTaskInfo* task) {
    volatile u32 mail;

    while (fn_80051CC4() == 0) {
    }
    mail = fn_80051CD4();

    fn_80051CEC(0x80F3A001);
    while (fn_80051CB4() != 0) {
    }
    fn_80051CEC((u32)task->iram_mmem_addr);
    while (fn_80051CB4() != 0) {
    }

    fn_80051CEC(0x80F3C002);
    while (fn_80051CB4() != 0) {
    }
    fn_80051CEC(task->iram_addr & 0xFFFF);
    while (fn_80051CB4() != 0) {
    }

    fn_80051CEC(0x80F3A002);
    while (fn_80051CB4() != 0) {
    }
    fn_80051CEC(task->iram_length);
    while (fn_80051CB4() != 0) {
    }

    fn_80051CEC(0x80F3B002);
    while (fn_80051CB4() != 0) {
    }
    fn_80051CEC(0);
    while (fn_80051CB4() != 0) {
    }

    fn_80051CEC(0x80F3D001);
    while (fn_80051CB4() != 0) {
    }
    fn_80051CEC(task->dsp_init_vector);
    while (fn_80051CB4() != 0) {
    }

    fn_80051E04("DSP is booting task: 0x%08X\n", task);
    fn_80051E04("__DSP_boot_task()  : IRAM MMEM ADDR: 0x%08X\n", task->iram_mmem_addr);
    fn_80051E04("__DSP_boot_task()  : IRAM DSP ADDR : 0x%08X\n", task->iram_addr);
    fn_80051E04("__DSP_boot_task()  : IRAM LENGTH   : 0x%08X\n", task->iram_length);
    fn_80051E04("__DSP_boot_task()  : DRAM MMEM ADDR: 0x%08X\n", task->dram_length);
    fn_80051E04("__DSP_boot_task()  : Start Vector  : 0x%08X\n", task->dsp_init_vector);
}
#pragma dont_inline reset

void fn_80052180(DSPTaskInfo* task) {
    DSPTaskInfo* t;

    if (lbl_8053A690 == NULL) {
        lbl_8053A690 = lbl_8053A68C = lbl_8053A694 = task;
        task->next = task->prev = NULL;
        return;
    }

    t = lbl_8053A690;
    while (t != NULL) {
        if (task->priority < t->priority) {
            task->prev = t->prev;
            t->prev = task;
            task->next = t;
            if (task->prev == NULL) {
                lbl_8053A690 = task;
            } else {
                task->prev->next = task;
            }
            break;
        }
        t = t->next;
    }

    if (t == NULL) {
        lbl_8053A68C->next = task;
        task->next = NULL;
        task->prev = lbl_8053A68C;
        lbl_8053A68C = task;
    }
}

void fn_80052220(DSPTaskInfo* task) {
    task->flags = 0;
    task->state = 3;

    if (lbl_8053A690 == task) {
        if (task->next != NULL) {
            lbl_8053A690 = task->next;
            task->next->prev = NULL;
        } else {
            lbl_8053A690 = lbl_8053A68C = lbl_8053A694 = NULL;
        }
    } else if (lbl_8053A68C == task) {
        lbl_8053A68C = task->prev;
        task->prev->next = NULL;
        lbl_8053A694 = lbl_8053A690;
    } else {
        lbl_8053A694 = task->next;
        task->prev->next = task->next;
        task->next->prev = task->prev;
    }
}

void fn_800522B4(s32 chan, s32 result) {
}

void fn_800522B8(s32 chan, s32 result) {
    CARDControl* card = &lbl_804B5BA0[chan];

    fn_80046228(&card->threadQueue);
}

void fn_800522EC(s32 chan, OSContext* context) {
    CARDControl* card = &lbl_804B5BA0[chan];
    CARDCallback callback;

    if (card->attached) {
        card->attached = FALSE;
        fn_80072384(chan, NULL);
        fn_8004061C(&card->alarm);

        callback = card->exiCallback;
        if (callback != NULL) {
            card->exiCallback = NULL;
            callback(chan, CARD_RESULT_NOCARD);
        }

        if (card->result != CARD_RESULT_BUSY) {
            card->result = CARD_RESULT_NOCARD;
        }

        callback = card->extCallback;
        if (callback != NULL && card->mountStep >= 7) {
            card->extCallback = NULL;
            callback(chan, CARD_RESULT_NOCARD);
        }
    }
}

#pragma dont_inline on
void fn_800523C4(s32 chan, OSContext* context) {
    CARDControl* card;
    CARDCallback callback;
    u8 status;
    s32 result;

    card = &lbl_804B5BA0[chan];

    fn_8004061C(&card->alarm);

    if (!card->attached) {
        return;
    }

    if (!EXILock(chan, 0, NULL)) {
        result = CARD_RESULT_FATAL_ERROR;
        goto fatal;
    }

    if ((result = fn_800526C8(chan, &status)) < 0 || (result = fn_800527B8(chan)) < 0) {
        goto error;
    }

    if ((result = (status & 0x18) ? CARD_RESULT_IOERROR : CARD_RESULT_READY) == CARD_RESULT_IOERROR &&
        --card->retry > 0) {
        result = fn_80052908(chan);
        if (result >= 0) {
            return;
        }
        goto fatal;
    }

error:
    EXIUnlock(chan);

fatal:
    callback = card->exiCallback;
    if (callback != NULL) {
        card->exiCallback = NULL;
        callback(chan, result);
    }
}
#pragma dont_inline reset

void fn_800524DC(s32 chan, OSContext* context) {
    CARDControl* card = &lbl_804B5BA0[chan];
    CARDCallback callback;
    BOOL err;

    err = !EXIDeselect(chan);
    EXIUnlock(chan);
    callback = card->txCallback;
    if (callback != NULL) {
        card->txCallback = NULL;
        callback(chan, (!err && fn_80072574(chan)) ? CARD_RESULT_READY : CARD_RESULT_NOCARD);
    }
}

extern BOOL EXISelect(s32 chan, u32 dev, u32 freq);
extern BOOL EXIImm(s32 chan, void* buf, s32 len, u32 type, void* callback);
extern BOOL EXISync(s32 chan);
void fn_80052584(s32 chan, OSContext* context) {
    CARDControl* card = &lbl_804B5BA0[chan];
    CARDCallback callback;

    callback = card->unlockCallback;
    if (callback != NULL) {
        card->unlockCallback = NULL;
        callback(chan, fn_80072574(chan) ? 1 : CARD_RESULT_NOCARD);
    }
}

s32 fn_80052608(s32 chan, BOOL enable) {
    BOOL err;
    u32 cmd;

    if (!EXISelect(chan, 0, 4)) {
        return CARD_RESULT_NOCARD;
    }

    cmd = enable ? 0x81010000 : 0x81000000;
    err = FALSE;
    err |= !EXIImm(chan, &cmd, 2, 1, NULL);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);
    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

s32 fn_800526C8(s32 chan, u8* status) {
    BOOL err;
    u32 cmd;

    if (!EXISelect(chan, 0, 4)) {
        return CARD_RESULT_NOCARD;
    }

    cmd = 0x83000000;
    err = FALSE;
    err |= !EXIImm(chan, &cmd, 2, 1, NULL);
    err |= !EXISync(chan);
    err |= !EXIImm(chan, status, 1, 0, NULL);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);
    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

s32 fn_800527B8(s32 chan) {
    BOOL err;
    u32 cmd;

    if (!EXISelect(chan, 0, 4)) {
        return CARD_RESULT_NOCARD;
    }

    cmd = 0x89000000;
    err = FALSE;
    err |= !EXIImm(chan, &cmd, 1, 1, NULL);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);
    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

void fn_80052864(OSAlarm* alarm, OSContext* context); // TimeoutHandler

static inline void SetupTimeoutAlarm(CARDControl* card) {
    fn_8004061C(&card->alarm);
    switch (card->cmd[0]) {
    case 0xF2:
        OSSetAlarm(&card->alarm, OSMillisecondsToTicks(100), fn_80052864);
        break;
    case 0xF3:
        break;
    case 0xF4:
    case 0xF1:
        OSSetAlarm(&card->alarm, OSSecondsToTicks((s64)2) * (card->sectorSize / 0x2000), fn_80052864);
        break;
    }
}

#pragma dont_inline on
void fn_80052864(OSAlarm* alarm, OSContext* context) {
    s32 chan;
    CARDControl* card;
    CARDCallback callback;

    for (chan = 0; chan < 2; chan++) {
        card = &lbl_804B5BA0[chan];
        if (alarm == &card->alarm) {
            break;
        }
    }

    if (!card->attached) {
        return;
    }

    fn_80072384(chan, NULL);
    callback = card->exiCallback;
    if (callback != NULL) {
        card->exiCallback = NULL;
        callback(chan, CARD_RESULT_IOERROR);
    }
}

#pragma dont_inline off
s32 fn_80052908(s32 chan) {
    CARDControl* card = &lbl_804B5BA0[chan];

    if (!EXISelect(chan, 0, 4)) {
        EXIUnlock(chan);
        return CARD_RESULT_NOCARD;
    }

    SetupTimeoutAlarm(card);

    if (!fn_80071F64(chan, card->cmd, card->cmdlen, 1)) {
        EXIDeselect(chan);
        EXIUnlock(chan);
        return CARD_RESULT_NOCARD;
    }

    if (card->cmd[0] == 0x52 && !fn_80071F64(chan, (u8*)card->workArea + CARD_SEG_SIZE, card->latency, 1)) {
        EXIDeselect(chan);
        EXIUnlock(chan);
        return CARD_RESULT_NOCARD;
    }

    if (card->mode == 0xFFFFFFFF) {
        EXIDeselect(chan);
        EXIUnlock(chan);
        return CARD_RESULT_READY;
    }

    if (!EXIDma(chan, card->buffer, card->cmd[0] == 0x52 ? CARD_SEG_SIZE : CARD_PAGE_SIZE, card->mode, fn_800524DC)) {
        EXIDeselect(chan);
        EXIUnlock(chan);
        return CARD_RESULT_NOCARD;
    }

    return CARD_RESULT_READY;
}
#pragma dont_inline on

extern BOOL EXILock(s32 chan, u32 dev, void (*unlockedCallback)(s32 chan, OSContext* context));
void fn_80052B34(s32 chan, s32 result) {
    CARDControl* card = &lbl_804B5BA0[chan];
    CARDCallback callback;

    if (result >= 0) {
        card->unlockCallback = fn_80052B34;
        if (!EXILock(chan, 0, fn_80052584)) {
            result = CARD_RESULT_READY;
        } else {
            card->unlockCallback = NULL;
            result = fn_80052908(chan);
        }
    }

    if (result < 0) {
        switch (card->cmd[0]) {
        case 0x52:
            callback = card->txCallback;
            if (callback != NULL) {
                card->txCallback = NULL;
                callback(chan, result);
            }
            break;
        case 0xF1:
        case 0xF2:
        case 0xF4:
            callback = card->exiCallback;
            if (callback != NULL) {
                card->exiCallback = NULL;
                callback(chan, result);
            }
            break;
        }
    }
}

#pragma dont_inline reset
#pragma use_lmw_stmw on
s32 fn_80052C44(s32 chan, CARDCallback txCallback, CARDCallback exiCallback) {
    CARDControl* card;
    s32 result;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    card = &lbl_804B5BA0[chan];
    if (!card->attached) {
        result = CARD_RESULT_NOCARD;
    } else {
        if (txCallback != NULL) {
            card->txCallback = txCallback;
        }
        if (exiCallback != NULL) {
            card->exiCallback = exiCallback;
        }
        card->unlockCallback = fn_80052B34;
        if (!EXILock(chan, 0, fn_80052584)) {
            result = CARD_RESULT_BUSY;
        } else {
            card->unlockCallback = NULL;
            if (!EXISelect(chan, 0, 4)) {
                EXIUnlock(chan);
                result = CARD_RESULT_NOCARD;
            } else {
                SetupTimeoutAlarm(card);
                result = CARD_RESULT_READY;
            }
        }
    }
    OSRestoreInterrupts(enabled);
    return result;
}
#pragma use_lmw_stmw reset

#pragma dont_inline on
s32 fn_80052DF8(s32 chan, CARDCallback callback) {
    CARDControl* card = &lbl_804B5BA0[chan];
    s32 result;

    card->cmd[0] = 0x52;
    card->cmd[1] = (card->addr >> 17) & 0x7F;
    card->cmd[2] = (card->addr >> 9) & 0xFF;
    card->cmd[3] = (card->addr >> 7) & 0x03;
    card->cmd[4] = card->addr & 0x7F;
    card->cmdlen = 5;
    card->mode = 0;
    card->retry = 0;

    result = fn_80052C44(chan, callback, NULL);
    if (result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_READY;
    } else if (result >= 0) {
        if (!fn_80071F64(chan, card->cmd, card->cmdlen, 1) ||
            !fn_80071F64(chan, (u8*)card->workArea + CARD_SEG_SIZE, card->latency, 1) ||
            !EXIDma(chan, card->buffer, CARD_SEG_SIZE, card->mode, fn_800524DC)) {
            card->txCallback = NULL;
            EXIDeselect(chan);
            EXIUnlock(chan);
            result = CARD_RESULT_NOCARD;
        } else {
            result = CARD_RESULT_READY;
        }
    }
    return result;
}

s32 fn_80052F2C(s32 chan, CARDCallback callback) {
    CARDControl* card = &lbl_804B5BA0[chan];
    s32 result;

    card->cmd[0] = 0xF2;
    card->cmd[1] = (card->addr >> 17) & 0x7F;
    card->cmd[2] = (card->addr >> 9) & 0xFF;
    card->cmd[3] = (card->addr >> 7) & 0x03;
    card->cmd[4] = card->addr & 0x7F;
    card->cmdlen = 5;
    card->mode = 1;
    card->retry = 3;

    result = fn_80052C44(chan, NULL, callback);
    if (result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_READY;
    } else if (result >= 0) {
        if (!fn_80071F64(chan, card->cmd, card->cmdlen, 1) ||
            !EXIDma(chan, card->buffer, CARD_PAGE_SIZE, card->mode, fn_800524DC)) {
            card->exiCallback = NULL;
            EXIDeselect(chan);
            EXIUnlock(chan);
            result = CARD_RESULT_NOCARD;
        } else {
            result = CARD_RESULT_READY;
        }
    }
    return result;
}

#pragma dont_inline reset

s32 fn_80053048(s32 chan, u32 addr, CARDCallback callback) {
    CARDControl* card = &lbl_804B5BA0[chan];
    s32 result;

    card->cmd[0] = 0xF1;
    card->cmd[1] = (addr >> 17) & 0x7F;
    card->cmd[2] = (addr >> 9) & 0xFF;
    card->cmdlen = 3;
    card->mode = -1;
    card->retry = 3;

    result = fn_80052C44(chan, NULL, callback);
    if (result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_READY;
    } else if (result >= 0) {
        if (!fn_80071F64(chan, card->cmd, card->cmdlen, 1)) {
            card->exiCallback = NULL;
            result = CARD_RESULT_NOCARD;
        } else {
            result = CARD_RESULT_READY;
        }
        EXIDeselect(chan);
        EXIUnlock(chan);
    }
    return result;
}

#pragma dont_inline on
void fn_80053128(void) {
    s32 chan;

    if (lbl_804B5BA0[0].diskID != NULL && lbl_804B5BA0[1].diskID != NULL) {
        return;
    }

    lbl_8053A698 = fn_800425E0();
    OSRegisterVersion(lbl_80539CB8);
    fn_80051D40();
    OSInitAlarm();

    for (chan = 0; chan < 2; chan++) {
        CARDControl* card = &lbl_804B5BA0[chan];

        card->result = CARD_RESULT_NOCARD;
        OSInitThreadQueue(&card->threadQueue);
        OSCreateAlarm(&card->alarm);
    }
    fn_800531DC((DVDDiskID*)OSPhysicalToCached(0));
    OSRegisterResetFunction(&lbl_80496AF0);
}
#pragma dont_inline reset
u16 fn_800531D4(void) {
    extern u16 lbl_8053A698;
    return lbl_8053A698;
}

void fn_800531DC(DVDDiskID* id) {
    lbl_804B5BA0[0].diskID = id ? id : &lbl_804B5DC0;
    lbl_804B5BA0[1].diskID = id ? id : &lbl_804B5DC0;
}

s32 fn_80053214(s32 chan, CARDControl** pcard) {
    BOOL enabled;
    s32 result;
    CARDControl* card = &lbl_804B5BA0[chan];

    if (chan < 0 || chan >= 2 || card->diskID == NULL) {
        return CARD_RESULT_FATAL_ERROR;
    }

    enabled = OSDisableInterrupts();
    if (!card->attached) {
        result = CARD_RESULT_NOCARD;
    } else if (card->result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_BUSY;
    } else {
        card->result = CARD_RESULT_BUSY;
        result = CARD_RESULT_READY;
        card->apiCallback = NULL;
        *pcard = card;
    }
    OSRestoreInterrupts(enabled);
    return result;
}

static inline s32 CARDPutControlBlock(CARDControl* card, s32 result) {
    BOOL enabled = OSDisableInterrupts();

    if (card->attached) {
        card->result = result;
    } else if (card->result == CARD_RESULT_BUSY) {
        card->result = result;
    }
    OSRestoreInterrupts(enabled);
    return result;
}

s32 fn_800532CC(CARDControl* card, s32 result) {
    return CARDPutControlBlock(card, result);
}

extern u16* fn_80054A48(CARDControl* card);
s32 fn_80053330(s32 chan, s32* byteNotUsed, s32* filesNotUsed) {
    CARDControl* card;
    s32 result;
    u16* fat;
    CARDDir* dir;
    u16 fileNo;

    result = fn_80053214(chan, &card);
    if (result < 0) {
        return result;
    }

    fat = fn_80054A48(card);
    dir = fn_80054DB0(card);
    if (fat == NULL || dir == NULL) {
        return CARDPutControlBlock(card, CARD_RESULT_BROKEN);
    }

    if (byteNotUsed != NULL) {
        *byteNotUsed = card->sectorSize * fat[CARD_FAT_FREEBLOCKS];
    }

    if (filesNotUsed != NULL) {
        *filesNotUsed = 0;
        for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++, dir++) {
            if (dir->fileName[0] == 0xFF) {
                ++*filesNotUsed;
            }
        }
    }

    return CARDPutControlBlock(card, CARD_RESULT_READY);
}

s32 fn_80053480(s32 chan) {
    CARDControl* card = &lbl_804B5BA0[chan];
    s32 result;
    BOOL enabled = OSDisableInterrupts();

    while ((result = CARDGetResultCode(chan)) == CARD_RESULT_BUSY) {
        fn_8004613C(&card->threadQueue);
    }
    OSRestoreInterrupts(enabled);
    return result;
}

BOOL fn_80053518(BOOL final) {
    if (!final) {
        if (fn_800569C8(0) == CARD_RESULT_BUSY || fn_800569C8(1) == CARD_RESULT_BUSY) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 fn_80053568(u32 arg0) {
    s32 var_ctr;
    s32 var_r10;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r7_4;
    s32 var_r9;
    u32 temp_r6;
    u32 temp_r8;
    u32 temp_r8_2;
    u32 temp_r8_3;
    u32 var_r8;

    var_ctr = 8;
    temp_r6 = arg0 >> 0x1FU;
    var_r9 = 0;
    var_r10 = 1;
    var_r7 = 0;
    var_r8 = 0;
    do {
        if (var_r8 > 0xFU) {
            if (var_r8 == 0x1F) {
                var_r7_2 = var_r7 | temp_r6;
            } else {
                var_r7_2 = var_r7 | ((u32) (arg0 & (1 << var_r8)) >> var_r10);
                var_r10 += 2;
            }
        } else {
            var_r7_2 = var_r7 | ((arg0 & (1 << var_r8)) << ((0x1F - var_r8) - var_r9));
            var_r9 += 1;
        }
        temp_r8 = var_r8 + 1;
        if (temp_r8 > 0xFU) {
            if (temp_r8 == 0x1F) {
                var_r7_3 = var_r7_2 | temp_r6;
            } else {
                var_r7_3 = var_r7_2 | ((u32) (arg0 & (1 << temp_r8)) >> var_r10);
                var_r10 += 2;
            }
        } else {
            var_r7_3 = var_r7_2 | ((arg0 & (1 << temp_r8)) << ((0x1F - temp_r8) - var_r9));
            var_r9 += 1;
        }
        temp_r8_2 = temp_r8 + 1;
        if (temp_r8_2 > 0xFU) {
            if (temp_r8_2 == 0x1F) {
                var_r7_4 = var_r7_3 | temp_r6;
            } else {
                var_r7_4 = var_r7_3 | ((u32) (arg0 & (1 << temp_r8_2)) >> var_r10);
                var_r10 += 2;
            }
        } else {
            var_r7_4 = var_r7_3 | ((arg0 & (1 << temp_r8_2)) << ((0x1F - temp_r8_2) - var_r9));
            var_r9 += 1;
        }
        temp_r8_3 = temp_r8_2 + 1;
        if (temp_r8_3 > 0xFU) {
            if (temp_r8_3 == 0x1F) {
                var_r7 = var_r7_4 | temp_r6;
            } else {
                var_r7 = var_r7_4 | ((u32) (arg0 & (1 << temp_r8_3)) >> var_r10);
                var_r10 += 2;
            }
        } else {
            var_r7 = var_r7_4 | ((arg0 & (1 << temp_r8_3)) << ((0x1F - temp_r8_3) - var_r9));
            var_r9 += 1;
        }
        var_r8 = temp_r8_3 + 1;
        var_ctr -= 1;
    } while (var_ctr != 0);
    return var_r7;
}

#pragma dont_inline on
#pragma use_lmw_stmw on
s32 fn_800536D4(s32 chan, u32 data, void* rbuf, s32 rlen, s32 mode) {
    CARDControl* card;
    BOOL err;
    u8 cmd[5];

    card = &lbl_804B5BA0[chan];
    if (!EXISelect(chan, 0, 4)) {
        return CARD_RESULT_NOCARD;
    }

    data &= 0xFFFFF000;
    memset(cmd, 0, sizeof(cmd));
    cmd[0] = 0x52;
    if (mode == 0) {
        cmd[1] = (u8)((data & 0x60000000) >> 29);
        cmd[2] = (u8)((data & 0x1FE00000) >> 21);
        cmd[3] = (u8)((data & 0x00180000) >> 19);
        cmd[4] = (u8)((data & 0x0007F000) >> 12);
    } else {
        cmd[1] = (u8)((data & 0xFF000000) >> 24);
        cmd[2] = (u8)((data & 0x00FF0000) >> 16);
    }

    err = FALSE;
    err |= !fn_80071F64(chan, cmd, sizeof(cmd), 1);
    err |= !fn_80071F64(chan, (u8*)card->workArea + CARD_SEG_SIZE, card->latency, 1);
    err |= !fn_80071F64(chan, rbuf, rlen, 0);
    err |= !EXIDeselect(chan);

    if (err) {
        return CARD_RESULT_NOCARD;
    }
    return CARD_RESULT_READY;
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

#pragma dont_inline on
s32 fn_80053818(void) {
    s32 length;
    u32 shift = 1;
    u32 count = 0;

    lbl_80539CC0 = OSGetTick();
    lbl_80539CC0 = lbl_80539CC0 * 1103515245 + 12345;
    length = ((lbl_80539CC0 / 65536) & 0x1F) + 1;

    while (length < 4 && count < 10) {
        u32 seed = OSGetTick() << shift;
        shift++;
        if (shift > 16) {
            shift = 1;
        }
        lbl_80539CC0 = seed;
        count++;
        lbl_80539CC0 = lbl_80539CC0 * 1103515245 + 12345;
        length = ((lbl_80539CC0 / 65536) & 0x1F) + 1;
    }

    if (length < 4) {
        length = 4;
    }
    return length;
}
#pragma dont_inline reset

typedef struct CARDDecParam {
    /* 0x0 */ u8* inputAddr;
    /* 0x4 */ u32 inputLength;
    /* 0x8 */ u32 aramAddr;
    /* 0xC */ u8* outputAddr;
} CARDDecParam; // size 0x10

extern void fn_8005660C(s32 chan, s32 result); // __CARDMountCallback

// Advances the card's scramble register by rshift bits
static inline u32 exnor(u32 data, u32 rshift) {
    u32 wk;
    u32 w;
    u32 i;

    w = data;
    for (i = 0; i < rshift; i++) {
        wk = ~(w ^ (w << 7) ^ (w << 15) ^ (w << 23));
        w = (w << 1) | ((wk >> 30) & 0x00000002);
    }
    return w;
}

void fn_80054434(void* task) {
    s32 chan;
    CARDControl* card;
    void* param;

    for (chan = 0; chan < 2; chan++) {
        card = &lbl_804B5BA0[chan];
        if ((void*)card->task == task) {
            break;
        }
    }
    param = card->workArea;

    fn_80051CEC(0xFF000000);
    while (fn_80051CB4()) {
    }

    fn_80051CEC((u32)param);
    while (fn_80051CB4()) {
    }
}

void fn_800544A4(void* task) {
    u8 rbuf[64];
    u8 status;
    s32 chan;
    u32 ans;
    CARDControl* card;
    s32 result;
    s32 dummy;
    CARDDecParam* param;
    u8* input;
    u8* output;
    u32 wk;
    u32 wk1;
    u32 rshift;

    for (chan = 0; chan < 2; chan++) {
        card = &lbl_804B5BA0[chan];
        if ((void*)card->task == task) {
            break;
        }
    }

    param = (CARDDecParam*)card->workArea;
    input = (u8*)ROUND_UP_32((u8*)param + sizeof(CARDDecParam));
    output = input + 32;
    ans = *(u32*)output;

    dummy = fn_80053818();
    if (fn_800536D4(chan, (ans ^ card->scramble) & 0xFFFF0000, rbuf, dummy, 1) < 0) {
        EXIUnlock(chan);
        fn_8005660C(chan, CARD_RESULT_NOCARD);
        return;
    }

    rshift = (dummy + card->latency + 4) * 8 + 1;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = wk | ((wk1 >> 31) & 0x00000001);

    dummy = fn_80053818();
    if (fn_800536D4(chan, ((ans << 16) ^ card->scramble) & 0xFFFF0000, rbuf, dummy, 1) < 0) {
        EXIUnlock(chan);
        fn_8005660C(chan, CARD_RESULT_NOCARD);
        return;
    }

    result = fn_800526C8(chan, &status);
    if (!fn_80072574(chan)) {
        EXIUnlock(chan);
        fn_8005660C(chan, CARD_RESULT_NOCARD);
        return;
    }
    if (result == CARD_RESULT_READY && !(status & 0x40)) {
        EXIUnlock(chan);
        result = CARD_RESULT_IOERROR;
    }
    fn_8005660C(chan, result);
}

void fn_800547C8(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;

    card = &lbl_804B5BA0[chan];
    if (result < 0) {
        goto error;
    }

    card->xferred += 512;
    card->addr += 512;
    card->buffer = (u8*)card->buffer + 512;
    if (--card->repeat <= 0) {
        goto error;
    }

    result = fn_80052DF8(chan, fn_800547C8);
    if (result < 0) {
        goto error;
    }
    return;

error:
    if (card->apiCallback == NULL) {
        fn_800532CC(card, result);
    }
    callback = card->xferCallback;
    if (callback != NULL) {
        card->xferCallback = NULL;
        callback(chan, result);
    }
}

s32 fn_800548A4(s32 chan, u32 addr, s32 length, void* dst, CARDCallback callback) {
    CARDControl* card;

    card = &lbl_804B5BA0[chan];
    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }

    card->xferCallback = callback;
    card->repeat = (u32)length / 512;
    card->addr = addr;
    card->buffer = dst;

    return fn_80052DF8(chan, fn_800547C8);
}

void fn_80054908(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;

    card = &lbl_804B5BA0[chan];
    if (result < 0) {
        goto error;
    }

    card->xferred += 128;
    card->addr += 128;
    card->buffer = (u8*)card->buffer + 128;
    if (--card->repeat <= 0) {
        goto error;
    }

    result = fn_80052F2C(chan, fn_80054908);
    if (result < 0) {
        goto error;
    }
    return;

error:
    if (card->apiCallback == NULL) {
        fn_800532CC(card, result);
    }
    callback = card->xferCallback;
    if (callback != NULL) {
        card->xferCallback = NULL;
        callback(chan, result);
    }
}

s32 fn_800549E4(s32 chan, u32 addr, s32 length, void* dst, CARDCallback callback) {
    CARDControl* card;

    card = &lbl_804B5BA0[chan];
    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }

    card->xferCallback = callback;
    card->repeat = (u32)length / 128;
    card->addr = addr;
    card->buffer = dst;

    return fn_80052F2C(chan, fn_80054908);
}

// __CARDGetFatBlock
u16* fn_80054A48(CARDControl* card) {
    return card->currentFat;
}

void fn_80054A50(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;
    u16* fat0;
    u16* fat1;

    card = &lbl_804B5BA0[chan];
    if (result >= 0) {
        fat0 = (u16*)((u8*)card->workArea + 3 * CARD_SYSTEM_BLOCK_SIZE);
        fat1 = (u16*)((u8*)card->workArea + 4 * CARD_SYSTEM_BLOCK_SIZE);
        if (card->currentFat == fat0) {
            card->currentFat = fat1;
            memcpy(fat1, fat0, CARD_SYSTEM_BLOCK_SIZE);
        } else {
            card->currentFat = fat0;
            memcpy(fat0, fat1, CARD_SYSTEM_BLOCK_SIZE);
        }
    }

    if (card->apiCallback == NULL) {
        fn_800532CC(card, result);
    }
    callback = card->eraseCallback;
    if (callback != NULL) {
        card->eraseCallback = NULL;
        callback(chan, result);
    }
}

void fn_80054B24(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;
    u16* fat;
    u32 addr;

    card = &lbl_804B5BA0[chan];
    if (result < 0) {
        goto error;
    }

    fat = card->currentFat;
    addr = ((u32)fat - (u32)card->workArea) / CARD_SYSTEM_BLOCK_SIZE * card->sectorSize;
    result = fn_800549E4(chan, addr, CARD_SYSTEM_BLOCK_SIZE, fat, fn_80054A50);
    if (result < 0) {
        goto error;
    }
    return;

error:
    if (card->apiCallback == NULL) {
        fn_800532CC(card, result);
    }
    callback = card->eraseCallback;
    if (callback != NULL) {
        card->eraseCallback = NULL;
        callback(chan, result);
    }
}

extern s32 fn_80054D04(s32 chan, u16* fat, CARDCallback callback);
#pragma dont_inline on
s32 fn_80054BEC(s32 chan, u32 cBlock, CARDCallback callback) {
    CARDControl* card;
    u16* fat;
    u16 iBlock;
    u16 startBlock;
    u16 prevBlock;
    u16 count;

    card = &lbl_804B5BA0[chan];
    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }

    fat = card->currentFat;
    if (fat[CARD_FAT_FREEBLOCKS] < cBlock) {
        return CARD_RESULT_INSSPACE;
    }

    fat[CARD_FAT_FREEBLOCKS] -= cBlock;
    startBlock = 0xFFFF;
    iBlock = fat[CARD_FAT_LASTSLOT];
    count = 0;
    while (0 < cBlock) {
        if (card->cBlock - CARD_NUM_SYSTEM_BLOCK < ++count) {
            return CARD_RESULT_BROKEN;
        }

        iBlock++;
        if (!CARDIsValidBlockNo(card, iBlock)) {
            iBlock = CARD_NUM_SYSTEM_BLOCK;
        }

        if (fat[iBlock] == CARD_FAT_AVAIL) {
            if (startBlock == 0xFFFF) {
                startBlock = iBlock;
            } else {
                fat[prevBlock] = iBlock;
            }
            prevBlock = iBlock;
            fat[iBlock] = 0xFFFF;
            --cBlock;
        }
    }
    fat[CARD_FAT_LASTSLOT] = iBlock;
    card->startBlock = startBlock;

    return fn_80054D04(chan, fat, callback);
}
#pragma dont_inline reset

s32 fn_80054D04(s32 chan, u16* fat, CARDCallback callback) {
    CARDControl* card;
    u32 addr;

    card = &lbl_804B5BA0[chan];
    ++fat[2];
    fn_80055014(fat + 2, CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), &fat[0], &fat[1]);
    fn_80040F90(fat, CARD_SYSTEM_BLOCK_SIZE);

    card->eraseCallback = callback;
    addr = ((u32)fat - (u32)card->workArea) / CARD_SYSTEM_BLOCK_SIZE * card->sectorSize;
    return fn_80053048(chan, addr, fn_80054B24);
}

CARDDir* fn_80054DB0(CARDControl* card) {
    return card->currentDir;
}

void fn_80054DB8(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;
    CARDDir* dir0;
    CARDDir* dir1;

    card = &lbl_804B5BA0[chan];
    if (result >= 0) {
        dir0 = (CARDDir*)((u8*)card->workArea + 1 * CARD_SYSTEM_BLOCK_SIZE);
        dir1 = (CARDDir*)((u8*)card->workArea + 2 * CARD_SYSTEM_BLOCK_SIZE);
        if (card->currentDir == dir0) {
            card->currentDir = dir1;
            memcpy(dir1, dir0, CARD_SYSTEM_BLOCK_SIZE);
        } else {
            card->currentDir = dir0;
            memcpy(dir0, dir1, CARD_SYSTEM_BLOCK_SIZE);
        }
    }

    if (card->apiCallback == NULL) {
        fn_800532CC(card, result);
    }
    callback = card->eraseCallback;
    if (callback != NULL) {
        card->eraseCallback = NULL;
        callback(chan, result);
    }
}

void fn_80054E88(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;
    CARDDir* dir;
    u32 addr;

    card = &lbl_804B5BA0[chan];
    if (result < 0) {
        goto error;
    }

    dir = card->currentDir;
    addr = ((u32)dir - (u32)card->workArea) / CARD_SYSTEM_BLOCK_SIZE * card->sectorSize;
    result = fn_800549E4(chan, addr, CARD_SYSTEM_BLOCK_SIZE, dir, fn_80054DB8);
    if (result < 0) {
        goto error;
    }
    return;

error:
    if (card->apiCallback == NULL) {
        fn_800532CC(card, result);
    }
    callback = card->eraseCallback;
    if (callback != NULL) {
        card->eraseCallback = NULL;
        callback(chan, result);
    }
}

s32 fn_80054F50(s32 chan, CARDCallback callback) {
    CARDDir* dir;
    CARDControl* card;
    CARDDirCheck* check;
    u32 addr;

    card = &lbl_804B5BA0[chan];
    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }

    dir = card->currentDir;
    check = CARDGetDirCheck(dir);
    ++check->checkCode;
    fn_80055014(dir, CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), &check->checkSum, &check->checkSumInv);
    fn_80040F90(dir, CARD_SYSTEM_BLOCK_SIZE);

    card->eraseCallback = callback;
    addr = ((u32)dir - (u32)card->workArea) / CARD_SYSTEM_BLOCK_SIZE * card->sectorSize;
    return fn_80053048(chan, addr, fn_80054E88);
}

#pragma push
#pragma auto_inline on /* CARDCheck.c: VerifyID, VerifyDir and VerifyFAT inline this */
void fn_80055014(void* ptr, s32 length, u16* checkSum, u16* checkSumInv) {
    u16* p;
    s32 i;

    length /= 2;
    *checkSum = *checkSumInv = 0;
    for (i = 0, p = ptr; i < length; i++, p++) {
        *checkSum += *p;
        *checkSumInv += ~*p;
    }
    if (*checkSum == 0xffff) {
        *checkSum = 0;
    }
    if (*checkSumInv == 0xffff) {
        *checkSumInv = 0;
    }
}

#pragma push
#pragma dont_inline off
#pragma auto_inline on
#pragma use_lmw_stmw on
s32 fn_800551C4(CARDControl* card) {
    CARDID* id;
    u16 checkSum;
    u16 checkSumInv;
    OSSramEx* sram;
    s64 rand;
    s32 i;

    id = (CARDID*)card->workArea;
    if (id->deviceID != 0 || id->size != card->size) {
        return CARD_RESULT_BROKEN;
    }

    fn_80055014(id, sizeof(CARDID) - sizeof(u32), &checkSum, &checkSumInv);
    if (id->checkSum != checkSum || id->checkSumInv != checkSumInv) {
        return CARD_RESULT_BROKEN;
    }

    rand = *(s64*)&id->serial[12];
    sram = __OSLockSramEx();
    for (i = 0; i < 12; i++) {
        rand = (rand * 1103515245 + 12345) >> 16;
        if (id->serial[i] != (u8)(sram->flashID[card - lbl_804B5BA0][i] + rand)) {
            __OSUnlockSramEx(FALSE);
            return CARD_RESULT_BROKEN;
        }
        rand = ((rand * 1103515245 + 12345) >> 16) & 0x7FFF;
    }
    __OSUnlockSramEx(FALSE);

    if (id->encode != fn_800531D4()) {
        return CARD_RESULT_ENCODING;
    }
    return CARD_RESULT_READY;
}
#pragma pop

#pragma pop

#pragma push
#pragma dont_inline off
#pragma auto_inline on
#pragma use_lmw_stmw on
s32 fn_80055448(CARDControl* card, s32* outCurrent) {
    CARDDir* dir[2];
    CARDDirCheck* check[2];
    u16 checkSum;
    u16 checkSumInv;
    s32 i;
    s32 errors;
    s32 current;

    current = errors = 0;
    for (i = 0; i < 2; i++) {
        dir[i] = (CARDDir*)((u8*)card->workArea + (1 + i) * CARD_SYSTEM_BLOCK_SIZE);
        check[i] = CARDGetDirCheck(dir[i]);
        fn_80055014(dir[i], CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), &checkSum, &checkSumInv);
        if (checkSum != check[i]->checkSum || checkSumInv != check[i]->checkSumInv) {
            ++errors;
            current = i;
            card->currentDir = NULL;
        }
    }

    if (errors == 0) {
        if (card->currentDir == NULL) {
            if (check[0]->checkCode - check[1]->checkCode < 0) {
                current = 0;
            } else {
                current = 1;
            }
            card->currentDir = dir[current];
            memcpy(dir[current], dir[current ^ 1], CARD_SYSTEM_BLOCK_SIZE);
        } else {
            current = (card->currentDir == dir[0]) ? 0 : 1;
        }
    }

    if (outCurrent != NULL) {
        *outCurrent = current;
    }
    return errors;
}

#pragma push
#pragma dont_inline off
s32 fn_80055688(CARDControl* card, s32* outCurrent) {
    u16* fat[2];
    u16* fatp;
    u16 nBlock;
    u16 cFree;
    s32 i;
    u16 checkSum;
    u16 checkSumInv;
    s32 errors;
    s32 current;

    current = errors = 0;
    for (i = 0; i < 2; i++) {
        fatp = fat[i] = (u16*)((u8*)card->workArea + (3 + i) * CARD_SYSTEM_BLOCK_SIZE);

        fn_80055014(&fatp[CARD_FAT_CHECKCODE], CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), &checkSum, &checkSumInv);
        if (fatp[CARD_FAT_CHECKSUM] != checkSum || fatp[CARD_FAT_CHECKSUMINV] != checkSumInv) {
            ++errors;
            current = i;
            card->currentFat = NULL;
            continue;
        }

        cFree = 0;
        for (nBlock = CARD_NUM_SYSTEM_BLOCK; nBlock < card->cBlock; nBlock++) {
            if (fatp[nBlock] == CARD_FAT_AVAIL) {
                cFree++;
            }
        }
        if (cFree != fatp[CARD_FAT_FREEBLOCKS]) {
            ++errors;
            current = i;
            card->currentFat = NULL;
            continue;
        }
    }

    if (errors == 0) {
        if (card->currentFat == NULL) {
            if ((s16)fat[0][CARD_FAT_CHECKCODE] - (s16)fat[1][CARD_FAT_CHECKCODE] < 0) {
                current = 0;
            } else {
                current = 1;
            }
            card->currentFat = fat[current];
            memcpy(fat[current], fat[current ^ 1], CARD_SYSTEM_BLOCK_SIZE);
        } else {
            current = (card->currentFat == fat[0]) ? 0 : 1;
        }
    }

    if (outCurrent != NULL) {
        *outCurrent = current;
    }
    return errors;
}
#pragma pop

#pragma pop
s32 fn_8005590C(CARDControl* card) {
    s32 result;
    s32 errors;

    result = fn_800551C4(card);
    if (result < 0) {
        return result;
    }

    errors = fn_80055448(card, NULL);
    errors += fn_80055688(card, NULL);
    switch (errors) {
        case 0:
            return CARD_RESULT_READY;
        case 1:
            return CARD_RESULT_BROKEN;
        default:
            return CARD_RESULT_BROKEN;
    }
}

s32 fn_80055F28(s32 chan) {
    s32 xferBytes;
    s32 result = fn_80055998(chan, &xferBytes, fn_800522B8);

    if (result < 0 || &xferBytes == NULL) {
        return result;
    }
    return fn_80053480(chan);
}

BOOL fn_80055F7C(u32 id) {
    u32 size;
    s32 sectorSize;

    if ((id & 0xFFFF0000) && (id != 0x80000004 || lbl_80539CC8 == 0xFFFF)) {
        return FALSE;
    }
    if ((id & 3) != 0) {
        return FALSE;
    }

    size = id & 0xFC;
    switch (size) {
        case 4:
        case 8:
        case 16:
        case 32:
        case 64:
        case 128:
            break;
        default:
            return FALSE;
    }

    sectorSize = lbl_80496C60[(id & 0x3800) >> 11];
    if (sectorSize == 0) {
        return FALSE;
    }
    if ((size * 1024 * 1024 / 8) / sectorSize < 8) {
        return FALSE;
    }
    return TRUE;
}

BOOL fn_80056048(s32 chan) {
    if (*(u8*)0x800030E3 & 0x80) {
        return FALSE;
    }
    return fn_80072574(chan);
}

extern s32 fn_800725F4(s32 chan);
extern u32 fn_80073200(s32 chan);
extern s32 EXIGetID(s32 chan, u32 dev, u32* id);
#pragma dont_inline on
s32 fn_80056080(s32 chan, s32* memSize, s32* sectorSize) {
    u32 id;
    CARDControl* card;
    BOOL enabled;
    s32 result;
    s32 probe;

    if (chan < 0 || chan >= 2) {
        return CARD_RESULT_FATAL_ERROR;
    }
    if (*(u8*)0x800030E3 & 0x80) {
        return CARD_RESULT_NOCARD;
    }

    card = &lbl_804B5BA0[chan];
    enabled = OSDisableInterrupts();

    probe = fn_800725F4(chan);
    if (probe == -1) {
        result = CARD_RESULT_NOCARD;
    } else if (probe == 0) {
        result = CARD_RESULT_BUSY;
    } else if (card->attached) {
        if (card->mountStep < 1) {
            result = CARD_RESULT_BUSY;
        } else {
            if (memSize != NULL) {
                *memSize = card->size;
            }
            if (sectorSize != NULL) {
                *sectorSize = card->sectorSize;
            }
            result = CARD_RESULT_READY;
        }
    } else if (fn_80073200(chan) & 8) {
        result = CARD_RESULT_WRONGDEVICE;
    } else if (!EXIGetID(chan, 0, &id)) {
        result = CARD_RESULT_BUSY;
    } else if (fn_80055F7C(id)) {
        if (memSize != NULL) {
            *memSize = (s32)(id & 0xFC);
        }
        if (sectorSize != NULL) {
            *sectorSize = lbl_80496C60[(id & 0x3800) >> 11];
        }
        result = CARD_RESULT_READY;
    } else {
        result = CARD_RESULT_WRONGDEVICE;
    }

    OSRestoreInterrupts(enabled);
    return result;
}

extern u32 lbl_80496C80[8];
extern s32 fn_800538DC(s32 chan, u8* flashID);
#pragma dont_inline on
s32 fn_800561FC(s32 chan) {
    CARDControl* card;
    u32 id;
    u8 status;
    s32 result;
    OSSramEx* sram;
    int i;
    u8 checkSum;
    int step;

    card = &lbl_804B5BA0[chan];

    if (card->mountStep == 0) {
        if (EXIGetID(chan, 0, &id) == 0) {
            result = CARD_RESULT_NOCARD;
        } else if (fn_80055F7C(id)) {
            result = CARD_RESULT_READY;
        } else {
            result = CARD_RESULT_WRONGDEVICE;
        }
        if (result < 0) {
            goto error;
        }

        card->unk_0x108 = id;
        card->size = (u16)(id & 0xFC);
        card->sectorSize = lbl_80496C60[(id & 0x3800) >> 11];
        card->cBlock = (u16)((card->size * 1024 * 1024 / 8) / card->sectorSize);
        card->latency = lbl_80496C80[(id & 0x700) >> 8];

        result = fn_800527B8(chan);
        if (result < 0) {
            goto error;
        }
        result = fn_800526C8(chan, &status);
        if (result < 0) {
            goto error;
        }
        if (!fn_80072574(chan)) {
            result = CARD_RESULT_NOCARD;
            goto error;
        }

        if (!(status & 0x40)) {
            result = fn_800538DC(chan, card->unk_0x18);
            if (result < 0) {
                goto error;
            }

            checkSum = 0;
            sram = __OSLockSramEx();
            for (i = 0; i < 12; i++) {
                sram->flashID[chan][i] = card->unk_0x18[i];
                checkSum += card->unk_0x18[i];
            }
            sram->flashIDCheckSum[chan] = (u8)~checkSum;
            __OSUnlockSramEx(TRUE);
            return result;
        } else {
            card->mountStep = 1;

            checkSum = 0;
            sram = __OSLockSramEx();
            for (i = 0; i < 12; i++) {
                checkSum += sram->flashID[chan][i];
            }
            __OSUnlockSramEx(FALSE);
            if (sram->flashIDCheckSum[chan] != (u8)~checkSum) {
                result = CARD_RESULT_IOERROR;
                goto error;
            }
        }
    }

    if (card->mountStep == 1) {
        if (card->unk_0x108 == 0x80000004) {
            u16 vendorID;

            sram = __OSLockSramEx();
            vendorID = *(u16*)sram->flashID[chan];
            __OSUnlockSramEx(FALSE);

            if (lbl_80539CC8 == 0xFFFF || vendorID != lbl_80539CC8) {
                result = CARD_RESULT_WRONGDEVICE;
                goto error;
            }
        }

        card->mountStep = 2;

        result = fn_80052608(chan, TRUE);
        if (result < 0) {
            goto error;
        }

        fn_80072384(chan, fn_800523C4);
        EXIUnlock(chan);
        DCInvalidateRange(card->workArea, CARD_NUM_SYSTEM_BLOCK * CARD_SYSTEM_BLOCK_SIZE);
    }

    step = card->mountStep - 2;
    result = fn_800548A4(chan, (u32)card->sectorSize * step, CARD_SYSTEM_BLOCK_SIZE,
                         (u8*)card->workArea + (CARD_SYSTEM_BLOCK_SIZE * step), fn_8005660C);
    if (result < 0) {
        fn_800532CC(card, result);
    }
    return result;

error:
    EXIUnlock(chan);
    fn_8005692C(chan, result);
    return result;
}
#pragma dont_inline reset

#pragma dont_inline reset

#pragma dont_inline on
void fn_8005660C(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;

    card = &lbl_804B5BA0[chan];

    switch (result) {
        case CARD_RESULT_READY:
            if (++card->mountStep < CARD_MAX_MOUNT_STEP) {
                result = fn_800561FC(chan);
                if (0 <= result) {
                    return;
                }
            } else {
                result = fn_8005590C(card);
            }
            break;
        case CARD_RESULT_UNLOCKED:
            card->unlockCallback = fn_8005660C;
            if (!EXILock(chan, 0, fn_80052584)) {
                return;
            }
            card->unlockCallback = NULL;
            result = fn_800561FC(chan);
            if (0 <= result) {
                return;
            }
            break;
        case CARD_RESULT_IOERROR:
        case CARD_RESULT_NOCARD:
            fn_8005692C(chan, result);
            break;
    }

    callback = card->apiCallback;
    card->apiCallback = NULL;
    fn_800532CC(card, result);
    callback(chan, result);
}

extern BOOL fn_800726A8(s32 chan, void* extCallback);
#pragma dont_inline on
#pragma use_lmw_stmw on
s32 fn_80056744(s32 chan, void* workArea, CARDCallback detachCallback, CARDCallback attachCallback) {
    CARDControl* card;
    BOOL enabled;

    if (chan < 0 || chan >= 2) {
        return CARD_RESULT_FATAL_ERROR;
    }
    if (*(u8*)0x800030E3 & 0x80) {
        return CARD_RESULT_NOCARD;
    }

    card = &lbl_804B5BA0[chan];
    enabled = OSDisableInterrupts();
    if (card->result == CARD_RESULT_BUSY) {
        OSRestoreInterrupts(enabled);
        return CARD_RESULT_BUSY;
    }

    if (!card->attached && (fn_80073200(chan) & 8)) {
        OSRestoreInterrupts(enabled);
        return CARD_RESULT_WRONGDEVICE;
    }

    card->result = CARD_RESULT_BUSY;
    card->workArea = workArea;
    card->extCallback = detachCallback;
    card->apiCallback = attachCallback ? attachCallback : fn_800522B4;
    card->exiCallback = NULL;

    if (!card->attached && !fn_800726A8(chan, fn_800522EC)) {
        card->result = CARD_RESULT_NOCARD;
        OSRestoreInterrupts(enabled);
        return CARD_RESULT_NOCARD;
    }

    card->mountStep = 0;
    card->attached = TRUE;
    fn_80072384(chan, NULL);
    fn_8004061C(&card->alarm);

    card->currentDir = NULL;
    card->currentFat = NULL;
    OSRestoreInterrupts(enabled);

    card->unlockCallback = fn_8005660C;
    if (!EXILock(chan, 0, fn_80052584)) {
        return CARD_RESULT_READY;
    }

    card->unlockCallback = NULL;
    return fn_800561FC(chan);
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

#pragma dont_inline reset

s32 fn_800568E4(s32 chan, void* workArea, CARDCallback detachCallback) {
    s32 result = fn_80056744(chan, workArea, detachCallback, fn_800522B8);

    if (result < 0) {
        return result;
    }
    return fn_80053480(chan);
}

void fn_8005692C(s32 chan, s32 result) {
    CARDControl* card;
    BOOL enabled;

    card = &lbl_804B5BA0[chan];
    enabled = OSDisableInterrupts();
    if (card->attached) {
        fn_80072384(chan, NULL);
        fn_800727B4(chan);
        fn_8004061C(&card->alarm);
        card->attached = FALSE;
        card->result = result;
        card->mountStep = 0;
    }
    OSRestoreInterrupts(enabled);
}

s32 fn_800569C8(s32 chan) {
    CARDControl* card;
    s32 result;

    result = fn_80053214(chan, &card);
    if (result < 0) {
        return result;
    }
    fn_8005692C(chan, CARD_RESULT_NOCARD);
    return CARD_RESULT_READY;
}

#pragma dont_inline on
void fn_80056A74(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;

    card = &lbl_804B5BA0[chan];

    if (result < 0) {
        goto error;
    }

    ++card->formatStep;
    if (card->formatStep < CARD_NUM_SYSTEM_BLOCK) {
        result = fn_80053048(chan, (u32)card->sectorSize * card->formatStep, fn_80056A74);
        if (0 <= result) {
            return;
        }
    } else if (card->formatStep < 2 * CARD_NUM_SYSTEM_BLOCK) {
        s32 step = card->formatStep - CARD_NUM_SYSTEM_BLOCK;

        result = fn_800549E4(chan, (u32)card->sectorSize * step, CARD_SYSTEM_BLOCK_SIZE,
                             (u8*)card->workArea + CARD_SYSTEM_BLOCK_SIZE * step, fn_80056A74);
        if (0 <= result) {
            return;
        }
    } else {
        card->currentDir = (CARDDir*)((u8*)card->workArea + 1 * CARD_SYSTEM_BLOCK_SIZE);
        memcpy(card->currentDir, (u8*)card->workArea + 2 * CARD_SYSTEM_BLOCK_SIZE, CARD_SYSTEM_BLOCK_SIZE);
        card->currentFat = (u16*)((u8*)card->workArea + 3 * CARD_SYSTEM_BLOCK_SIZE);
        memcpy(card->currentFat, (u8*)card->workArea + 4 * CARD_SYSTEM_BLOCK_SIZE, CARD_SYSTEM_BLOCK_SIZE);
    }

error:
    callback = card->apiCallback;
    card->apiCallback = NULL;
    fn_800532CC(card, result);
    callback(chan, result);
}
#pragma dont_inline reset

s32 fn_80057210(s32 chan) {
    s32 result = fn_80056BB8(chan, fn_800531D4(), fn_800522B8);

    if (result < 0) {
        return result;
    }
    return fn_80053480(chan);
}

BOOL fn_80057264(CARDDir* ent, const char* fileName) {
    char* entName;
    char c1;
    char c2;
    int n;

    entName = (char*)ent->fileName;
    n = CARD_FILENAME_MAX;
    while (0 <= --n) {
        if ((c1 = *entName++) != (c2 = *fileName++)) {
            return FALSE;
        } else if (c2 == '\0') {
            return TRUE;
        }
    }
    if (*fileName == '\0') {
        return TRUE;
    }
    return FALSE;
}

// __CARDIsWritable inlines this, the other callers call __CARDAccess
static inline s32 CARDAccess(CARDControl* card, CARDDir* ent) {
    DVDDiskID* diskID = card->diskID;

    if (ent->gameName[0] == 0xFF) {
        return CARD_RESULT_NOFILE;
    }

    if (diskID == &lbl_804B5DC0 ||
        (fn_8006AEE4(ent->gameName, diskID->gameName, sizeof(ent->gameName)) == 0 &&
         fn_8006AEE4(ent->company, diskID->company, sizeof(ent->company)) == 0)) {
        return CARD_RESULT_READY;
    }

    return CARD_RESULT_NOPERM;
}

s32 fn_800572CC(CARDControl* card, CARDDir* ent) {
    return CARDAccess(card, ent);
}

#pragma use_lmw_stmw on
s32 fn_80057360(CARDControl* card, CARDDir* ent) {
    DVDDiskID* diskID = card->diskID;
    DVDDiskID* diskNone;
    s32 result;
    u8 perm;

    result = CARDAccess(card, ent);
    if (result == CARD_RESULT_NOPERM) {
        perm = ent->permission & lbl_80539CCA;
        diskNone = &lbl_804B5DC0;
        if ((perm & CARD_ATTR_GLOBAL) && fn_8006AEE4(ent->gameName, diskNone->gameName, sizeof(ent->gameName)) == 0 &&
            fn_8006AEE4(ent->company, diskNone->company, sizeof(ent->company)) == 0) {
            return CARD_RESULT_READY;
        }
        if ((perm & CARD_ATTR_COMPANY) &&
            fn_8006AEE4(ent->gameName, diskNone->gameName, sizeof(ent->gameName)) == 0 &&
            fn_8006AEE4(ent->company, diskID->company, sizeof(ent->company)) == 0) {
            return CARD_RESULT_READY;
        }
    }

    return result;
}
#pragma use_lmw_stmw reset

// __CARDGetFileNo
static inline s32 CARDGetFileNo(CARDControl* card, const char* fileName, s32* pfileNo) {
    CARDDir* dir;
    CARDDir* ent;
    s32 fileNo;
    s32 result;

    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }

    dir = fn_80054DB0(card);
    for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
        ent = &dir[fileNo];
        result = fn_800572CC(card, ent);
        if (result < 0) {
            continue;
        }
        if (fn_80057264(ent, fileName)) {
            *pfileNo = fileNo;
            return CARD_RESULT_READY;
        }
    }
    return CARD_RESULT_NOFILE;
}

s32 fn_80057494(CARDControl* card, CARDDir* ent) {
    DVDDiskID* diskID = card->diskID;
    s32 result;
    u8 perm;

    result = fn_800572CC(card, ent);
    if (result == CARD_RESULT_NOPERM) {
        perm = ent->permission & lbl_80539CCA;
        if ((perm & CARD_ATTR_GLOBAL) && fn_8006AEE4(ent->gameName, lbl_804B5DC0.gameName, sizeof(ent->gameName)) == 0 &&
            fn_8006AEE4(ent->company, lbl_804B5DC0.company, sizeof(ent->company)) == 0) {
            result = CARD_RESULT_READY;
        } else if ((perm & CARD_ATTR_COMPANY) &&
                   fn_8006AEE4(ent->gameName, lbl_804B5DC0.gameName, sizeof(ent->gameName)) == 0 &&
                   fn_8006AEE4(ent->company, diskID->company, sizeof(ent->company)) == 0) {
            result = CARD_RESULT_READY;
        }
    }

    if (result == CARD_RESULT_NOPERM && (ent->permission & CARD_ATTR_PUBLIC)) {
        return CARD_RESULT_READY;
    }

    return result;
}

#pragma auto_inline off
#pragma use_lmw_stmw on
s32 fn_80057588(s32 chan, const char* fileName, CARDFileInfo* fileInfo) {
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;
    s32 fileNo;

    fileInfo->chan = -1;
    result = fn_80053214(chan, &card);
    if (result < 0) {
        return result;
    }

    result = CARDGetFileNo(card, fileName, &fileNo);
    if (result >= 0) {
        dir = fn_80054DB0(card);
        ent = &dir[fileNo];
        if (!CARDIsValidBlockNo(card, ent->startBlock)) {
            result = CARD_RESULT_BROKEN;
        } else {
            fileInfo->chan = chan;
            fileInfo->fileNo = fileNo;
            fileInfo->offset = 0;
            fileInfo->iBlock = ent->startBlock;
        }
    }
    return fn_800532CC(card, result);
}
#pragma use_lmw_stmw reset
#pragma auto_inline reset

s32 fn_800576A4(CARDFileInfo* fileInfo) {
    CARDControl* card;
    s32 result;

    result = fn_80053214(fileInfo->chan, &card);
    if (result < 0) {
        return result;
    }

    fileInfo->chan = -1;
    return fn_800532CC(card, CARD_RESULT_READY);
}

#pragma dont_inline on
#pragma use_lmw_stmw on
void fn_800576F8(s32 chan, s32 result) {
    CARDControl* card;
    CARDDir* ent;
    CARDCallback callback;

    card = &lbl_804B5BA0[chan];
    callback = card->apiCallback;
    card->apiCallback = NULL;
    if (result < 0) {
        goto error;
    }

    ent = fn_80054DB0(card) + card->freeNo;
    memcpy(ent->gameName, card->diskID->gameName, sizeof(ent->gameName));
    memcpy(ent->company, card->diskID->company, sizeof(ent->company));
    ent->permission = CARD_ATTR_PUBLIC;
    ent->copyTimes = 0;
    ent->startBlock = card->startBlock;

    ent->bannerFormat = 0;
    ent->iconAddr = 0xFFFFFFFF;
    ent->iconFormat = 0;
    ent->iconSpeed = 0;
    ent->commentAddr = 0xFFFFFFFF;
    ent->iconSpeed = (ent->iconSpeed & ~3) | 1;

    card->fileInfo->offset = 0;
    card->fileInfo->iBlock = ent->startBlock;

    ent->time = (u32)(OSGetTime() / OS_TIMER_CLOCK);

    result = fn_80054F50(chan, callback);
    if (result < 0) {
        goto error;
    }
    return;

error:
    fn_800532CC(card, result);
    if (callback != NULL) {
        callback(chan, result);
    }
}

#pragma dont_inline on
#pragma use_lmw_stmw on
s32 fn_80057828(s32 chan, const char* fileName, u32 size, CARDFileInfo* fileInfo, CARDCallback callback) {
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;
    u16 fileNo;
    u16 freeNo;
    u16* fat;

    if (strlen(fileName) > (u32)CARD_FILENAME_MAX) {
        return CARD_RESULT_NAMETOOLONG;
    }

    result = fn_80053214(chan, &card);
    if (result < 0) {
        return result;
    }

    if (size <= 0 || (size % card->sectorSize) != 0) {
        return CARD_RESULT_FATAL_ERROR;
    }

    freeNo = (u16)-1;
    dir = fn_80054DB0(card);
    for (ent = dir, fileNo = 0; fileNo < CARD_MAX_FILE; ent++, fileNo++) {
        if (ent->gameName[0] == 0xFF) {
            if (freeNo == (u16)-1) {
                freeNo = fileNo;
            }
        } else if (fn_8006AEE4(ent->gameName, card->diskID->gameName, sizeof(ent->gameName)) == 0 &&
                   fn_8006AEE4(ent->company, card->diskID->company, sizeof(ent->company)) == 0 &&
                   fn_80057264(ent, fileName)) {
            return fn_800532CC(card, CARD_RESULT_EXIST);
        }
    }
    if (freeNo == (u16)-1) {
        return fn_800532CC(card, CARD_RESULT_NOENT);
    }

    fat = fn_80054A48(card);
    if (card->sectorSize * fat[CARD_FAT_FREEBLOCKS] < size) {
        return fn_800532CC(card, CARD_RESULT_INSSPACE);
    }

    card->apiCallback = callback ? callback : fn_800522B4;
    card->freeNo = freeNo;
    ent = &dir[freeNo];
    ent->length = (u16)(size / card->sectorSize);
    fn_8006D97C((char*)ent->fileName, fileName, CARD_FILENAME_MAX);

    card->fileInfo = fileInfo;
    fileInfo->chan = chan;
    fileInfo->fileNo = freeNo;

    result = fn_80054BEC(chan, size / card->sectorSize, fn_800576F8);
    if (result < 0) {
        return fn_800532CC(card, result);
    }
    return result;
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

#pragma use_lmw_stmw reset
#pragma dont_inline reset

s32 fn_80057A48(s32 chan, const char* fileName, u32 size, CARDFileInfo* fileInfo) {
    s32 result = fn_80057828(chan, fileName, size, fileInfo, fn_800522B8);
    if (result < 0) {
        return result;
    }

    return fn_80053480(chan);
}

#pragma dont_inline on
s32 fn_80057A90(CARDFileInfo* fileInfo, s32 length, s32 offset, CARDControl** pcard) {
    CARDControl* card;
    CARDDir* ent;
    s32 result;
    u16* fat;

    result = fn_80053214(fileInfo->chan, &card);
    if (result < 0) {
        return result;
    }

    if (!CARDIsValidBlockNo(card, fileInfo->iBlock) || card->cBlock * card->sectorSize <= fileInfo->offset) {
        return fn_800532CC(card, CARD_RESULT_FATAL_ERROR);
    }

    ent = fn_80054DB0(card);
    ent += fileInfo->fileNo;
    if (ent->length * card->sectorSize <= offset || ent->length * card->sectorSize < offset + length) {
        return fn_800532CC(card, CARD_RESULT_LIMIT);
    }

    card->fileInfo = fileInfo;
    fileInfo->length = length;
    if (offset < fileInfo->offset) {
        fileInfo->offset = 0;
        fileInfo->iBlock = ent->startBlock;
        if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
            return fn_800532CC(card, CARD_RESULT_BROKEN);
        }
    }

    fat = fn_80054A48(card);
    while (fileInfo->offset < TRUNC(offset, card->sectorSize)) {
        fileInfo->offset += card->sectorSize;
        fileInfo->iBlock = fat[fileInfo->iBlock];
        if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
            return fn_800532CC(card, CARD_RESULT_BROKEN);
        }
    }

    fileInfo->offset = offset;
    *pcard = card;
    return CARD_RESULT_READY;
}
#pragma dont_inline reset

#pragma dont_inline on
#pragma use_lmw_stmw on
void fn_80057C48(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;
    u16* fat;
    CARDFileInfo* fileInfo;
    s32 length;

    card = &lbl_804B5BA0[chan];
    if (result < 0) {
        goto error;
    }

    fileInfo = card->fileInfo;
    if (fileInfo->length < 0) {
        result = CARD_RESULT_CANCELED;
        goto error;
    }

    length = (s32)TRUNC(fileInfo->offset + card->sectorSize, card->sectorSize) - fileInfo->offset;
    fileInfo->length -= length;
    if (fileInfo->length <= 0) {
        goto error;
    }

    fat = fn_80054A48(card);
    fileInfo->offset += length;
    fileInfo->iBlock = fat[fileInfo->iBlock];
    if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
        result = CARD_RESULT_BROKEN;
        goto error;
    }

    result = fn_800548A4(chan, card->sectorSize * (u32)fileInfo->iBlock,
                         (fileInfo->length < card->sectorSize) ? fileInfo->length : card->sectorSize, card->buffer,
                         fn_80057C48);
    if (result < 0) {
        goto error;
    }
    return;

error:
    callback = card->apiCallback;
    card->apiCallback = NULL;
    fn_800532CC(card, result);
    callback(chan, result);
}

s32 fn_80057D78(CARDFileInfo* fileInfo, void* buf, s32 length, s32 offset, CARDCallback callback) {
    CARDControl* card;
    s32 result;
    CARDDir* dir;
    CARDDir* ent;

    if ((offset & (CARD_SEG_SIZE - 1)) != 0 || (length & (CARD_SEG_SIZE - 1)) != 0) {
        return CARD_RESULT_FATAL_ERROR;
    }

    result = fn_80057A90(fileInfo, length, offset, &card);
    if (result < 0) {
        return result;
    }

    dir = fn_80054DB0(card);
    ent = &dir[fileInfo->fileNo];
    result = fn_80057494(card, ent);
    if (result < 0) {
        return fn_800532CC(card, result);
    }

    DCInvalidateRange(buf, length);
    card->apiCallback = callback ? callback : fn_800522B4;

    offset = fileInfo->offset & (card->sectorSize - 1);
    length = (length < card->sectorSize - offset) ? length : card->sectorSize - offset;

    result = fn_800548A4(fileInfo->chan, card->sectorSize * (u32)fileInfo->iBlock + offset, length, buf, fn_80057C48);
    if (result < 0) {
        fn_800532CC(card, result);
    }
    return result;
}

#pragma use_lmw_stmw reset
#pragma dont_inline reset

s32 fn_80057EBC(CARDFileInfo* fileInfo, void* buf, s32 length, s32 offset) {
    s32 result = fn_80057D78(fileInfo, buf, length, offset, fn_800522B8);
    if (result < 0) {
        return result;
    }

    return fn_80053480(fileInfo->chan);
}

#pragma dont_inline on
void fn_80057F04(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;
    u16* fat;
    CARDDir* dir;
    CARDDir* ent;
    CARDFileInfo* fileInfo;

    card = &lbl_804B5BA0[chan];
    if (result < 0) {
        goto error;
    }

    fileInfo = card->fileInfo;
    if (fileInfo->length < 0) {
        result = CARD_RESULT_CANCELED;
        goto error;
    }

    fileInfo->length -= card->sectorSize;
    if (fileInfo->length <= 0) {
        dir = fn_80054DB0(card);
        ent = &dir[fileInfo->fileNo];
        ent->time = (u32)(OSGetTime() / OS_TIMER_CLOCK);
        callback = card->apiCallback;
        card->apiCallback = NULL;
        result = fn_80054F50(chan, callback);
    } else {
        fat = fn_80054A48(card);
        fileInfo->offset += card->sectorSize;
        fileInfo->iBlock = fat[fileInfo->iBlock];
        if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
            result = CARD_RESULT_BROKEN;
            goto error;
        }
        result = fn_80053048(chan, card->sectorSize * (u32)fileInfo->iBlock, fn_80058074);
    }

    if (result < 0) {
        goto error;
    }
    return;

error:
    callback = card->apiCallback;
    card->apiCallback = NULL;
    fn_800532CC(card, result);
    callback(chan, result);
}
#pragma dont_inline reset

void fn_80058074(s32 chan, s32 result) {
    CARDControl* card;
    CARDCallback callback;
    CARDFileInfo* fileInfo;

    card = &lbl_804B5BA0[chan];
    if (result < 0) {
        goto error;
    }

    fileInfo = card->fileInfo;
    result = fn_800549E4(chan, card->sectorSize * (u32)fileInfo->iBlock, card->sectorSize, card->buffer, fn_80057F04);
    if (result < 0) {
        goto error;
    }
    return;

error:
    callback = card->apiCallback;
    card->apiCallback = NULL;
    fn_800532CC(card, result);
    callback(chan, result);
}

#pragma dont_inline on
#pragma use_lmw_stmw on
s32 fn_80058124(CARDFileInfo* fileInfo, void* buf, s32 length, s32 offset, CARDCallback callback) {
    CARDControl* card;
    s32 result;
    CARDDir* dir;
    CARDDir* ent;

    result = fn_80057A90(fileInfo, length, offset, &card);
    if (result < 0) {
        return result;
    }

    if ((offset & (card->sectorSize - 1)) != 0 || (length & (card->sectorSize - 1)) != 0) {
        return fn_800532CC(card, CARD_RESULT_FATAL_ERROR);
    }

    dir = fn_80054DB0(card);
    ent = &dir[fileInfo->fileNo];
    result = fn_80057360(card, ent);
    if (result < 0) {
        return fn_800532CC(card, result);
    }

    fn_80040F90(buf, length);
    card->apiCallback = callback ? callback : fn_800522B4;
    card->buffer = buf;
    result = fn_80053048(fileInfo->chan, card->sectorSize * (u32)fileInfo->iBlock, fn_80058074);
    if (result < 0) {
        fn_800532CC(card, result);
    }
    return result;
}

void fn_80058280(CARDDir* ent, CARDStat* stat) {
    u32 offset;
    BOOL iconTlut;
    int i;

    offset = ent->iconAddr;
    if (offset == 0xFFFFFFFF) {
        stat->bannerFormat = 0;
        stat->iconFormat = 0;
        stat->iconSpeed = 0;
        offset = 0;
    }

    iconTlut = FALSE;
    switch (CARDGetBannerFormat(ent)) {
        case CARD_STAT_BANNER_C8:
            stat->offsetBanner = offset;
            offset += 96 * 32;
            stat->offsetBannerTlut = offset;
            offset += 2 * 256;
            break;
        case CARD_STAT_BANNER_RGB5A3:
            stat->offsetBanner = offset;
            offset += 2 * 96 * 32;
            stat->offsetBannerTlut = 0xFFFFFFFF;
            break;
        default:
            stat->offsetBanner = 0xFFFFFFFF;
            stat->offsetBannerTlut = 0xFFFFFFFF;
            break;
    }

    for (i = 0; i < CARD_ICON_MAX; ++i) {
        switch (CARDGetIconFormat(ent, i)) {
            case CARD_STAT_ICON_C8:
                stat->offsetIcon[i] = offset;
                offset += 32 * 32;
                iconTlut = TRUE;
                break;
            case CARD_STAT_ICON_RGB5A3:
                stat->offsetIcon[i] = offset;
                offset += 2 * 32 * 32;
                break;
            default:
                stat->offsetIcon[i] = 0xFFFFFFFF;
                break;
        }
    }

    if (iconTlut) {
        stat->offsetIconTlut = offset;
        offset += 2 * 256;
    } else {
        stat->offsetIconTlut = 0xFFFFFFFF;
    }
    stat->offsetData = offset;
}

extern void fn_80058280(CARDDir* ent, CARDStat* stat);
#pragma dont_inline on
s32 fn_80058478(s32 chan, s32 fileNo, CARDStat* stat) {
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;

    if (fileNo < 0 || CARD_MAX_FILE <= fileNo) {
        return CARD_RESULT_FATAL_ERROR;
    }

    result = fn_80053214(chan, &card);
    if (result < 0) {
        return result;
    }

    dir = (CARDDir*)fn_80054DB0(card);
    ent = &dir[fileNo];
    result = fn_80057494(card, ent);
    if (result >= 0) {
        memcpy(stat->gameName, ent->gameName, sizeof(stat->gameName));
        memcpy(stat->company, ent->company, sizeof(stat->company));
        stat->length = (u32)ent->length * card->sectorSize;
        memcpy(stat->fileName, ent->fileName, CARD_FILENAME_MAX);
        stat->time = ent->time;

        stat->bannerFormat = ent->bannerFormat;
        stat->iconAddr = ent->iconAddr;
        stat->iconFormat = ent->iconFormat;
        stat->iconSpeed = ent->iconSpeed;
        stat->commentAddr = ent->commentAddr;

        fn_80058280(ent, stat);
    }
    return fn_800532CC(card, result);
}

#pragma dont_inline on
s32 fn_8005858C(s32 chan, s32 fileNo, CARDStat* stat, CARDCallback callback) {
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;

    if (fileNo < 0 || CARD_MAX_FILE <= fileNo ||
        (stat->iconAddr != 0xFFFFFFFF && CARD_SEG_SIZE <= stat->iconAddr) ||
        (stat->commentAddr != 0xFFFFFFFF &&
         CARD_SYSTEM_BLOCK_SIZE - CARD_COMMENT_SIZE < stat->commentAddr % CARD_SYSTEM_BLOCK_SIZE)) {
        return CARD_RESULT_FATAL_ERROR;
    }

    result = fn_80053214(chan, &card);
    if (result < 0) {
        return result;
    }

    dir = fn_80054DB0(card);
    ent = &dir[fileNo];
    result = fn_80057360(card, ent);
    if (result < 0) {
        return fn_800532CC(card, result);
    }

    ent->bannerFormat = stat->bannerFormat;
    ent->iconAddr = stat->iconAddr;
    ent->iconFormat = stat->iconFormat;
    ent->iconSpeed = stat->iconSpeed;
    ent->commentAddr = stat->commentAddr;
    fn_80058280(ent, stat);

    if (ent->iconAddr == 0xFFFFFFFF) {
        ent->iconSpeed = (ent->iconSpeed & ~CARD_STAT_SPEED_MASK) | CARD_STAT_SPEED_FAST;
    }

    ent->time = (u32)(OSGetTime() / OS_TIMER_CLOCK);
    result = fn_80054F50(chan, callback);
    if (result < 0) {
        fn_800532CC(card, result);
    }
    return result;
}
#pragma dont_inline reset

#pragma dont_inline reset

#pragma use_lmw_stmw reset
#pragma dont_inline reset

s32 fn_80058748(s32 chan, u64* serialNo) {
    CARDControl* card;
    CARDID* id;
    u64 code;
    s32 i;
    s32 result;

    if (!(0 <= chan && chan < 2)) {
        return CARD_RESULT_FATAL_ERROR;
    }

    result = fn_80053214(chan, &card);
    if (result < 0) {
        return result;
    }

    id = (CARDID*)card->workArea;
    for (code = 0, i = 0; i < sizeof(id->serial) / sizeof(u64); i++) {
        code ^= *(u64*)&id->serial[i * sizeof(u64)];
    }
    *serialNo = code;

    return fn_800532CC(card, CARD_RESULT_READY);
}

GXTexRegion* fn_8005880C(GXTexObj* obj, s32 id) {
    s32 format;
    u8 mipmap;

    format = fn_8005DAD8(obj);
    mipmap = fn_8005DAE0(obj);
    id = id % 8;

    switch (format) {
        case GX_TF_RGBA8:
            if (mipmap) {
                return &__GXData->TexRegions2[id];
            }
            return &__GXData->TexRegions1[id];
        case GX_TF_C4:
        case GX_TF_C8:
        case GX_TF_C14X2:
            return &__GXData->TexRegions0[id];
        default:
            if (mipmap) {
                return &__GXData->TexRegions1[id];
            }
            return &__GXData->TexRegions0[id];
    }
}

GXTlutRegion* fn_80058908(u32 idx) {
    GXTlutRegion* region;

    if (idx >= 20) {
        region = NULL;
    } else {
        region = &__GXData->TlutRegions[idx];
    }
    return region;
}

extern void (*fn_8005A194(void (*callback)(void)))(void);
extern void (*fn_8005BFC8(void (*callback)(u16 token)))(u16 token);
extern void (*fn_8005C094(void (*callback)(void)))(void);
extern void fn_8005BA68(void);
extern u32 lbl_8053A6B0;
extern s64 lbl_8053A6B8;
extern u32 lbl_8053A6C0;
BOOL fn_8005892C(BOOL final) {
    u32 peCountNew;
    s64 timeNew;

    if (!final) {
        if (!lbl_8053A6C0) {
            lbl_8053A6B0 = __GXReadMEMCounterU32(0x28, 0x27);
            lbl_8053A6B8 = OSGetTime();
            lbl_8053A6C0 = 1;
            return FALSE;
        }

        timeNew = OSGetTime();
        peCountNew = __GXReadMEMCounterU32(0x28, 0x27);

        if (timeNew - lbl_8053A6B8 < 10) {
            return FALSE;
        }

        if (peCountNew != lbl_8053A6B0) {
            lbl_8053A6B0 = peCountNew;
            lbl_8053A6B8 = timeNew;
            return FALSE;
        }
    } else {
        fn_8005A194(NULL);
        fn_8005BFC8(NULL);
        fn_8005C094(NULL);

        GXWGFifo.u32 = 0;
        GXWGFifo.u32 = 0;
        GXWGFifo.u32 = 0;
        GXWGFifo.u32 = 0;
        GXWGFifo.u32 = 0;
        GXWGFifo.u32 = 0;
        GXWGFifo.u32 = 0;
        GXWGFifo.u32 = 0;
        fn_8003F648();

        GX_SET_CP_REG(1, 0);
        GX_SET_CP_REG(2, 3);

        __GXData->abtWaitPECopy = 1;
        fn_8005BA68();
    }

    return TRUE;
}

#pragma dont_inline on
void fn_80059B8C(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;

    __GXData->cpStatus = GX_GET_CP_REG(0);

    if (GET_REG_FIELD(__GXData->cpEnable, 1, 3) && GET_REG_FIELD(__GXData->cpStatus, 1, 1)) {
        fn_80045D44(lbl_8053A6D0);
        lbl_8053A6D8 = FALSE;
        fn_8005A2D0(1, 1);
        fn_8005A2A0(1, 0);
    }

    if (GET_REG_FIELD(__GXData->cpEnable, 1, 2) && GET_REG_FIELD(__GXData->cpStatus, 1, 0)) {
        lbl_8053A6E0++;
        fn_8005A2A0(0, 1);
        fn_8005A2D0(1, 0);
        lbl_8053A6D8 = TRUE;
        fn_80045FCC(lbl_8053A6D0);
    }

    if (GET_REG_FIELD(__GXData->cpEnable, 1, 5) && GET_REG_FIELD(__GXData->cpStatus, 1, 4)) {
        SET_REG_FIELD(__GXData->cpEnable, 1, 5, 0);
        GX_SET_CP_REG(1, __GXData->cpEnable);
        if (lbl_8053A6DC != NULL) {
            OSClearContext(&exceptionContext);
            OSSetCurrentContext(&exceptionContext);
            lbl_8053A6DC();
            OSClearContext(&exceptionContext);
            OSSetCurrentContext(context);
        }
    }
}
#pragma dont_inline reset

void GXInitFifoBase(GXFifoObj* fifo, void* base, u32 size) {
    fifo->base = base;
    fifo->top = (u8*)base + size - 4;
    fifo->size = size;
    fifo->count = 0;
    fn_80059D9C(fifo, size - 0x4000, (size >> 1) & ~0x1F);
    fn_80059D2C(fifo, base, base);
}

void fn_80059D2C(GXFifoObj* fifo, void* readPtr, void* writePtr) {
    BOOL enabled = OSDisableInterrupts();

    fifo->rdPtr = readPtr;
    fifo->wrPtr = writePtr;
    fifo->count = (u8*)writePtr - (u8*)readPtr;
    if (fifo->count < 0) {
        fifo->count += fifo->size;
    }
    OSRestoreInterrupts(enabled);
}

void fn_80059D9C(GXFifoObj* fifo, u32 hiWatermark, u32 loWatermark) {
    fifo->hiWatermark = hiWatermark;
    fifo->loWatermark = loWatermark;
}

void GXSetCPUFifo(GXFifoObj* fifo) {
    BOOL enabled = OSDisableInterrupts();

    lbl_8053A6C8 = fifo;
    if (fifo == lbl_8053A6CC) {
        u32 reg = 0;

        GX_GET_PI_REG(3) = (u32)fifo->base & 0x3FFFFFFF;
        GX_GET_PI_REG(4) = (u32)fifo->top & 0x3FFFFFFF;
        reg = __rlwimi(reg, (u32)fifo->wrPtr, 0, 6, 26);
        SET_REG_FIELD(reg, 1, 26, 0);
        GX_GET_PI_REG(5) = reg;
        lbl_8053A6D4 = TRUE;
        fn_8005A2D0(1, 1);
        fn_8005A2A0(1, 0);
        fn_8005A26C(1);
    } else {
        u32 reg;

        if (lbl_8053A6D4) {
            fn_8005A26C(0);
            lbl_8053A6D4 = FALSE;
        }
        fn_8005A2A0(0, 0);
        reg = 0;
        GX_GET_PI_REG(3) = (u32)fifo->base & 0x3FFFFFFF;
        GX_GET_PI_REG(4) = (u32)fifo->top & 0x3FFFFFFF;
        reg = __rlwimi(reg, (u32)fifo->wrPtr, 0, 6, 26);
        SET_REG_FIELD(reg, 1, 26, 0);
        GX_GET_PI_REG(5) = reg;
    }
    fn_8003F648();
    OSRestoreInterrupts(enabled);
}

void GXSetGPFifo(GXFifoObj* fifo) {
    BOOL enabled = OSDisableInterrupts();

    fn_8005A248();
    fn_8005A2A0(0, 0);
    lbl_8053A6CC = fifo;

    GX_SET_CP_REG(16, (u32)fifo->base);
    GX_SET_CP_REG(18, (u32)fifo->top);
    GX_SET_CP_REG(24, fifo->count);
    GX_SET_CP_REG(26, (u32)fifo->wrPtr);
    GX_SET_CP_REG(28, (u32)fifo->rdPtr);
    GX_SET_CP_REG(20, fifo->hiWatermark);
    GX_SET_CP_REG(22, fifo->loWatermark);
    GX_SET_CP_REG(17, ((u32)fifo->base & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(19, ((u32)fifo->top & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(25, fifo->count >> 16);
    GX_SET_CP_REG(27, ((u32)fifo->wrPtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(29, ((u32)fifo->rdPtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(21, fifo->hiWatermark >> 16);
    GX_SET_CP_REG(23, fifo->loWatermark >> 16);
    fn_8003F648();

    if (lbl_8053A6C8 == lbl_8053A6CC) {
        lbl_8053A6D4 = TRUE;
        fn_8005A2A0(1, 0);
        fn_8005A26C(1);
    } else {
        lbl_8053A6D4 = FALSE;
        fn_8005A2A0(0, 0);
        fn_8005A26C(0);
    }
    fn_8005A2D0(1, 1);
    fn_8005A224();
    OSRestoreInterrupts(enabled);
}

void fn_8005A068(GXFifoObj* fifo) {
    BOOL enabled = OSDisableInterrupts();

    fn_8005BA0C();
    fifo->base = OSPhysicalToCached(GX_GET_PI_REG(3));
    fifo->top = OSPhysicalToCached(GX_GET_PI_REG(4));
    fifo->wrPtr = OSPhysicalToCached(GX_GET_PI_REG(5) & 0xFBFFFFFF);
    if (lbl_8053A6D4) {
        fifo->rdPtr = OSPhysicalToCached((GX_GET_CP_REG(29) << 16) | GX_GET_CP_REG(28));
        fifo->count = (GX_GET_CP_REG(25) << 16) | GX_GET_CP_REG(24);
    } else {
        fifo->count = (u8*)fifo->wrPtr - (u8*)fifo->rdPtr;
        if (fifo->count < 0) {
            fifo->count += fifo->size;
        }
    }
    OSRestoreInterrupts(enabled);
}

void fn_8005A144(u8* overhi, u8* underlow, u8* readIdle, u8* cmdIdle, u8* brkpt) {
    __GXData->cpStatus = GX_GET_CP_REG(0);
    *overhi = __GXData->cpStatus & 1;
    *underlow = (__GXData->cpStatus >> 1) & 1;
    *readIdle = (__GXData->cpStatus >> 2) & 1;
    *cmdIdle = (__GXData->cpStatus >> 3) & 1;
    *brkpt = (__GXData->cpStatus >> 4) & 1;
}

void __GXFifoInit(void) {
    __OSSetInterruptHandler(0x11, fn_80059B8C);
    __OSUnmaskInterrupts(0x4000);
    lbl_8053A6D0 = fn_80045214();
    lbl_8053A6D8 = FALSE;
    lbl_8053A6C8 = NULL;
    lbl_8053A6CC = NULL;
}

void fn_8005A224(void) {
    SET_REG_FIELD(__GXData->cpEnable, 1, 0, 1);
    GX_SET_CP_REG(1, __GXData->cpEnable);
}

void fn_8005A248(void) {
    SET_REG_FIELD(__GXData->cpEnable, 1, 0, 0);
    GX_SET_CP_REG(1, __GXData->cpEnable);
}

void fn_8005A26C(u8 link) {
    SET_REG_FIELD(__GXData->cpEnable, 1, 4, (link != 0) ? 1 : 0);
    GX_SET_CP_REG(1, __GXData->cpEnable);
}

void fn_8005A2A0(u32 hiWatermarkInt, u8 loWatermarkInt) {
    SET_REG_FIELD(__GXData->cpEnable, 1, 2, hiWatermarkInt);
    SET_REG_FIELD(__GXData->cpEnable, 1, 3, loWatermarkInt);
    GX_SET_CP_REG(1, __GXData->cpEnable);
}

void fn_8005A2D0(u32 hiWatermarkClr, u8 loWatermarkClr) {
    SET_REG_FIELD(__GXData->cpClr, 1, 0, hiWatermarkClr);
    SET_REG_FIELD(__GXData->cpClr, 1, 1, loWatermarkClr);
    GX_SET_CP_REG(2, __GXData->cpClr);
}

void fn_8005A300(void) {
    GXFifoObj dummyFifo;
    GXFifoObj* gpFifo = fn_8005A45C();
    GXFifoObj* cpuFifo;
    void* base;

    if (gpFifo == NULL) {
        return;
    }

    cpuFifo = fn_8005A454();
    base = gpFifo->base;
    dummyFifo = *gpFifo;

    fn_80059D2C(&dummyFifo, base, base);
    GXSetGPFifo(&dummyFifo);
    if (cpuFifo == gpFifo) {
        GXSetCPUFifo(&dummyFifo);
    }

    fn_80059D2C(gpFifo, base, base);
    GXSetGPFifo(gpFifo);
    if (cpuFifo == gpFifo) {
        GXSetCPUFifo(cpuFifo);
    }
}

OSThread* fn_8005A400(void) {
    BOOL enabled;
    OSThread* prev = lbl_8053A6D0;

    enabled = OSDisableInterrupts();
    lbl_8053A6D0 = fn_80045214();
    OSRestoreInterrupts(enabled);
    return prev;
}

// __GXXfVtxSpecs
static inline void GXXfVtxSpecs(void) {
    u32 nCols;
    u32 nTex;
    u32 nNrm;
    u32 reg;

    if (__GXData->hasBiNrms) {
        nNrm = 2;
    } else if (__GXData->hasNrms) {
        nNrm = 1;
    } else {
        nNrm = 0;
    }

    nCols = 33 - __cntlzw((__GXData->vcdLo >> 13) & 0xF);
    nCols /= 2;
    nTex = 33 - __cntlzw((u16)__GXData->vcdHi);
    nTex /= 2;

    reg = nCols | (nNrm << 2) | (nTex << 4);
    GX_WRITE_XF_REG(8, reg);
    __GXData->bpSent = 1;
}

OSThread* fn_8005A44C(void) {
    return lbl_8053A6D0;
}

GXFifoObj* fn_8005A454(void) {
    return lbl_8053A6C8;
}

GXFifoObj* fn_8005A45C(void) {
    return lbl_8053A6CC;
}

void fn_8005A464(s32 attr, s32 type) {
    SET_VCD_ATTR(attr, type);

    if (__GXData->hasNrms || __GXData->hasBiNrms) {
        SET_REG_FIELD(__GXData->vcdLo, 2, 11, __GXData->nrmType);
    } else {
        SET_REG_FIELD(__GXData->vcdLo, 2, 11, 0);
    }

    __GXData->dirtyState |= 8;
}

void fn_8005A6D0(GXVtxDescList* attrPtr) {
    s32 attr;
    s32 type;

    while (attrPtr->attr != GX_VA_NULL) {
        attr = attrPtr->attr;
        type = attrPtr->type;
        SET_VCD_ATTR(attr, type);
        attrPtr++;
    }

    if (__GXData->hasNrms || __GXData->hasBiNrms) {
        SET_REG_FIELD(__GXData->vcdLo, 2, 11, __GXData->nrmType);
    } else {
        SET_REG_FIELD(__GXData->vcdLo, 2, 11, 0);
    }

    __GXData->dirtyState |= 8;
}

void fn_8005A958(void) {
    GX_WRITE_CP_REG(0x50, __GXData->vcdLo);
    GX_WRITE_CP_REG(0x60, __GXData->vcdHi);
    GXXfVtxSpecs();
}

extern u8 lbl_80539CD8[4];
extern u8 lbl_80539CDC[4];
extern u8 lbl_80539CE0[4];
void fn_8005AA14(void) {
    s32 nc;
    u32 vlim;
    u32 vl;
    u32 vh;
    s32 b;

    if (__GXData->vNum != 0) {
        vl = __GXData->vcdLo;
        vh = __GXData->vcdHi;
        nc = GET_REG_FIELD(__GXData->vatA[0], 1, 9);

        vlim = GET_REG_FIELD(vl, 1, 0);
        vlim += GET_REG_FIELD(vl, 1, 1);
        vlim += GET_REG_FIELD(vl, 1, 2);
        vlim += GET_REG_FIELD(vl, 1, 3);
        vlim += GET_REG_FIELD(vl, 1, 4);
        vlim += GET_REG_FIELD(vl, 1, 5);
        vlim += GET_REG_FIELD(vl, 1, 6);
        vlim += GET_REG_FIELD(vl, 1, 7);
        vlim += GET_REG_FIELD(vl, 1, 8);
        vlim += lbl_80539CE0[GET_REG_FIELD(vl, 2, 9)];

        b = (nc == 1) ? 3 : 1;
        vlim += lbl_80539CE0[GET_REG_FIELD(vl, 2, 11)] * b;
        vlim += lbl_80539CD8[GET_REG_FIELD(vl, 2, 13)];
        vlim += lbl_80539CD8[GET_REG_FIELD(vl, 2, 15)];

        vlim += lbl_80539CDC[GET_REG_FIELD(vh, 2, 0)];
        vlim += lbl_80539CDC[GET_REG_FIELD(vh, 2, 2)];
        vlim += lbl_80539CDC[GET_REG_FIELD(vh, 2, 4)];
        vlim += lbl_80539CDC[GET_REG_FIELD(vh, 2, 6)];
        vlim += lbl_80539CDC[GET_REG_FIELD(vh, 2, 8)];
        vlim += lbl_80539CDC[GET_REG_FIELD(vh, 2, 10)];
        vlim += lbl_80539CDC[GET_REG_FIELD(vh, 2, 12)];
        vlim += lbl_80539CDC[GET_REG_FIELD(vh, 2, 14)];
        __GXData->vLim = vlim;
    }
}

void fn_8005AB38(s32 attr, s32* type) {
    u32 cpType;

    switch (attr) {
    case GX_VA_PNMTXIDX:
        cpType = GET_REG_FIELD(__GXData->vcdLo, 1, 0);
        break;
    case GX_VA_TEX0MTXIDX:
        cpType = GET_REG_FIELD(__GXData->vcdLo, 1, 1);
        break;
    case GX_VA_TEX1MTXIDX:
        cpType = GET_REG_FIELD(__GXData->vcdLo, 1, 2);
        break;
    case GX_VA_TEX2MTXIDX:
        cpType = GET_REG_FIELD(__GXData->vcdLo, 1, 3);
        break;
    case GX_VA_TEX3MTXIDX:
        cpType = GET_REG_FIELD(__GXData->vcdLo, 1, 4);
        break;
    case GX_VA_TEX4MTXIDX:
        cpType = GET_REG_FIELD(__GXData->vcdLo, 1, 5);
        break;
    case GX_VA_TEX5MTXIDX:
        cpType = GET_REG_FIELD(__GXData->vcdLo, 1, 6);
        break;
    case GX_VA_TEX6MTXIDX:
        cpType = GET_REG_FIELD(__GXData->vcdLo, 1, 7);
        break;
    case GX_VA_TEX7MTXIDX:
        cpType = GET_REG_FIELD(__GXData->vcdLo, 1, 8);
        break;
    case GX_VA_POS:
        cpType = GET_REG_FIELD(__GXData->vcdLo, 2, 9);
        break;
    case GX_VA_NRM:
        cpType = __GXData->hasNrms ? GET_REG_FIELD(__GXData->vcdLo, 2, 11) : 0;
        break;
    case GX_VA_NBT:
        cpType = __GXData->hasBiNrms ? GET_REG_FIELD(__GXData->vcdLo, 2, 11) : 0;
        break;
    case GX_VA_CLR0:
        cpType = GET_REG_FIELD(__GXData->vcdLo, 2, 13);
        break;
    case GX_VA_CLR1:
        cpType = GET_REG_FIELD(__GXData->vcdLo, 2, 15);
        break;
    case GX_VA_TEX0:
        cpType = GET_REG_FIELD(__GXData->vcdHi, 2, 0);
        break;
    case GX_VA_TEX1:
        cpType = GET_REG_FIELD(__GXData->vcdHi, 2, 2);
        break;
    case GX_VA_TEX2:
        cpType = GET_REG_FIELD(__GXData->vcdHi, 2, 4);
        break;
    case GX_VA_TEX3:
        cpType = GET_REG_FIELD(__GXData->vcdHi, 2, 6);
        break;
    case GX_VA_TEX4:
        cpType = GET_REG_FIELD(__GXData->vcdHi, 2, 8);
        break;
    case GX_VA_TEX5:
        cpType = GET_REG_FIELD(__GXData->vcdHi, 2, 10);
        break;
    case GX_VA_TEX6:
        cpType = GET_REG_FIELD(__GXData->vcdHi, 2, 12);
        break;
    case GX_VA_TEX7:
        cpType = GET_REG_FIELD(__GXData->vcdHi, 2, 14);
        break;
    default:
        cpType = 0;
        break;
    }

    *type = cpType;
}

void fn_8005ACEC(GXVtxDescList* attrPtr) {
    s32 attr;

    for (attr = 0; attr <= GX_VA_TEX7; attr++) {
        attrPtr[attr].attr = attr;
        fn_8005AB38(attr, &attrPtr[attr].type);
    }

    attrPtr[attr].attr = GX_VA_NBT;
    fn_8005AB38(GX_VA_NBT, &attrPtr[attr].type);
    attr++;
    attrPtr[attr].attr = GX_VA_NULL;
}

void fn_8005AD7C(void) {
    __GXData->vcdLo = 0;
    SET_REG_FIELD(__GXData->vcdLo, 2, 9, 1);
    __GXData->vcdHi = 0;
    __GXData->hasNrms = 0;
    __GXData->hasBiNrms = 0;
    __GXData->dirtyState |= 8;
}

#pragma push
#pragma always_inline on
// GXSetVtxAttrFmt
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac) {
    u32* va;
    u32* vb;
    u32* vc;

    va = &__GXData->vatA[fmt];
    vb = &__GXData->vatB[fmt];
    vc = &__GXData->vatC[fmt];

    switch (attr) {
    case GX_VA_POS:
        SET_REG_FIELD(*va, 1, 0, count);
        SET_REG_FIELD(*va, 3, 1, type);
        SET_REG_FIELD(*va, 5, 4, frac);
        break;
    case GX_VA_NRM:
    case GX_VA_NBT:
        SET_REG_FIELD(*va, 3, 10, type);
        if (count == 2) {
            SET_REG_FIELD(*va, 1, 9, 1);
            SET_REG_FIELD(*va, 1, 31, 1);
        } else {
            SET_REG_FIELD(*va, 1, 9, count);
            SET_REG_FIELD(*va, 1, 31, 0);
        }
        break;
    case GX_VA_CLR0:
        SET_REG_FIELD(*va, 1, 13, count);
        SET_REG_FIELD(*va, 3, 14, type);
        break;
    case GX_VA_CLR1:
        SET_REG_FIELD(*va, 1, 17, count);
        SET_REG_FIELD(*va, 3, 18, type);
        break;
    case GX_VA_TEX0:
        SET_REG_FIELD(*va, 1, 21, count);
        SET_REG_FIELD(*va, 3, 22, type);
        SET_REG_FIELD(*va, 5, 25, frac);
        break;
    case GX_VA_TEX1:
        SET_REG_FIELD(*vb, 1, 0, count);
        SET_REG_FIELD(*vb, 3, 1, type);
        SET_REG_FIELD(*vb, 5, 4, frac);
        break;
    case GX_VA_TEX2:
        SET_REG_FIELD(*vb, 1, 9, count);
        SET_REG_FIELD(*vb, 3, 10, type);
        SET_REG_FIELD(*vb, 5, 13, frac);
        break;
    case GX_VA_TEX3:
        SET_REG_FIELD(*vb, 1, 18, count);
        SET_REG_FIELD(*vb, 3, 19, type);
        SET_REG_FIELD(*vb, 5, 22, frac);
        break;
    case GX_VA_TEX4:
        SET_REG_FIELD(*vb, 1, 27, count);
        SET_REG_FIELD(*vb, 3, 28, type);
        SET_REG_FIELD(*vc, 5, 0, frac);
        break;
    case GX_VA_TEX5:
        SET_REG_FIELD(*vc, 1, 5, count);
        SET_REG_FIELD(*vc, 3, 6, type);
        SET_REG_FIELD(*vc, 5, 9, frac);
        break;
    case GX_VA_TEX6:
        SET_REG_FIELD(*vc, 1, 14, count);
        SET_REG_FIELD(*vc, 3, 15, type);
        SET_REG_FIELD(*vc, 5, 18, frac);
        break;
    case GX_VA_TEX7:
        SET_REG_FIELD(*vc, 1, 23, count);
        SET_REG_FIELD(*vc, 3, 24, type);
        SET_REG_FIELD(*vc, 5, 27, frac);
        break;
    }

    __GXData->dirtyState |= 0x10;
    __GXData->dirtyVAT |= (u8)(1 << (u8)fmt);
}

#pragma push
#pragma always_inline on
void fn_8005B010(s32 fmt, GXVtxAttrFmtList* list) {
    u32* va;
    u32* vb;
    u32* vc;

    va = &__GXData->vatA[fmt];
    vb = &__GXData->vatB[fmt];
    vc = &__GXData->vatC[fmt];

    while (list->attr != GX_VA_NULL) {
        SETVAT(va, vb, vc, list->attr, list->cnt, list->type, list->frac);
        list++;
    }

    __GXData->dirtyState |= 0x10;
    __GXData->dirtyVAT |= (u8)(1 << (u8)fmt);
}
#pragma pop

#pragma pop
void fn_8005B290(void) {
    s32 i;

    for (i = 0; (u8)i < 8; i++) {
        if (__GXData->dirtyVAT & (1 << (u8)i)) {
            GX_WRITE_CP_REG((u8)i | 0x70, __GXData->vatA[i]);
            GX_WRITE_CP_REG((u8)i | 0x80, __GXData->vatB[i]);
            GX_WRITE_CP_REG((u8)i | 0x90, __GXData->vatC[i]);
        }
    }
    __GXData->dirtyVAT = 0;
}

void fn_8005B32C(s32 fmt, s32 attr, s32* cnt, s32* type, u8* frac) {
    u32* va;
    u32* vb;
    u32* vc;

    va = &__GXData->vatA[fmt];
    vb = &__GXData->vatB[fmt];
    vc = &__GXData->vatC[fmt];

    switch (attr) {
    case GX_VA_POS:
        *cnt = GET_REG_FIELD(*va, 1, 0);
        *type = GET_REG_FIELD(*va, 3, 1);
        *frac = GET_REG_FIELD(*va, 5, 4);
        return;
    case GX_VA_NRM:
    case GX_VA_NBT:
        *cnt = GET_REG_FIELD(*va, 1, 9);
        if (*cnt == 1 && GET_REG_FIELD(*va, 1, 31)) {
            *cnt = 2;
        }
        *type = GET_REG_FIELD(*va, 3, 10);
        *frac = GetFracForNrm(*type);
        return;
    case GX_VA_CLR0:
        *cnt = GET_REG_FIELD(*va, 1, 13);
        *type = GET_REG_FIELD(*va, 3, 14);
        *frac = 0;
        return;
    case GX_VA_CLR1:
        *cnt = GET_REG_FIELD(*va, 1, 17);
        *type = GET_REG_FIELD(*va, 3, 18);
        *frac = 0;
        return;
    case GX_VA_TEX0:
        *cnt = GET_REG_FIELD(*va, 1, 21);
        *type = GET_REG_FIELD(*va, 3, 22);
        *frac = GET_REG_FIELD(*va, 5, 25);
        return;
    case GX_VA_TEX1:
        *cnt = GET_REG_FIELD(*vb, 1, 0);
        *type = GET_REG_FIELD(*vb, 3, 1);
        *frac = GET_REG_FIELD(*vb, 5, 4);
        return;
    case GX_VA_TEX2:
        *cnt = GET_REG_FIELD(*vb, 1, 9);
        *type = GET_REG_FIELD(*vb, 3, 10);
        *frac = GET_REG_FIELD(*vb, 5, 13);
        return;
    case GX_VA_TEX3:
        *cnt = GET_REG_FIELD(*vb, 1, 18);
        *type = GET_REG_FIELD(*vb, 3, 19);
        *frac = GET_REG_FIELD(*vb, 5, 22);
        return;
    case GX_VA_TEX4:
        *cnt = GET_REG_FIELD(*vb, 1, 27);
        *type = GET_REG_FIELD(*vb, 3, 28);
        *frac = GET_REG_FIELD(*vc, 5, 0);
        return;
    case GX_VA_TEX5:
        *cnt = GET_REG_FIELD(*vc, 1, 5);
        *type = GET_REG_FIELD(*vc, 3, 6);
        *frac = GET_REG_FIELD(*vc, 5, 9);
        return;
    case GX_VA_TEX6:
        *cnt = GET_REG_FIELD(*vc, 1, 14);
        *type = GET_REG_FIELD(*vc, 3, 15);
        *frac = GET_REG_FIELD(*vc, 5, 18);
        return;
    case GX_VA_TEX7:
        *cnt = GET_REG_FIELD(*vc, 1, 23);
        *type = GET_REG_FIELD(*vc, 3, 24);
        *frac = GET_REG_FIELD(*vc, 5, 27);
        return;
    default:
        *cnt = 1;
        *type = 0;
        *frac = 0;
        return;
    }
}

void fn_8005B5AC(s32 fmt, GXVtxAttrFmtList* vat) {
    s32 attr;

    for (attr = GX_VA_POS; attr <= GX_VA_TEX7; attr++, vat++) {
        vat->attr = attr;
        fn_8005B32C(fmt, attr, &vat->cnt, &vat->type, &vat->frac);
    }
    vat->attr = GX_VA_NULL;
}

void fn_8005B620(s32 attr, const void* base, u8 stride) {
    s32 idx;
    s32 cpAttr;
    u32 phyAddr;

    if (attr == GX_VA_NBT) {
        attr = GX_VA_NRM;
    }
    cpAttr = attr - GX_VA_POS;
    phyAddr = (u32)base & 0x3FFFFFFF;

    GX_WRITE_CP_REG(cpAttr | 0xA0, phyAddr);
    idx = cpAttr - 12;
    if (idx >= 0 && idx < 4) {
        __GXData->indexBase[idx] = phyAddr;
    }

    GX_WRITE_CP_REG(cpAttr | 0xB0, stride);
    idx = cpAttr - 12;
    if (idx >= 0 && idx < 4) {
        __GXData->indexStride[idx] = stride;
    }
}

void fn_8005B6AC(void) {
    GXWGFifo.u8 = 0x48;
}

void fn_8005B6BC(s32 dst, s32 func, s32 src, u32 mtx, u8 normalize, u32 postMtx) {
    u32 reg = 0;
    u32 row = 5;
    u32 form = 0;

    switch (src) {
    case 0: /* GX_TG_POS */
        row = 0;
        form = 1;
        break;
    case 1: /* GX_TG_NRM */
        row = 1;
        form = 1;
        break;
    case 2: /* GX_TG_BINRM */
        row = 3;
        form = 1;
        break;
    case 3: /* GX_TG_TANGENT */
        row = 4;
        form = 1;
        break;
    case 19: /* GX_TG_COLOR0 */
        row = 2;
        break;
    case 20: /* GX_TG_COLOR1 */
        row = 2;
        break;
    case 4: /* GX_TG_TEX0 */
        row = 5;
        break;
    case 5: /* GX_TG_TEX1 */
        row = 6;
        break;
    case 6: /* GX_TG_TEX2 */
        row = 7;
        break;
    case 7: /* GX_TG_TEX3 */
        row = 8;
        break;
    case 8: /* GX_TG_TEX4 */
        row = 9;
        break;
    case 9: /* GX_TG_TEX5 */
        row = 10;
        break;
    case 10: /* GX_TG_TEX6 */
        row = 11;
        break;
    case 11: /* GX_TG_TEX7 */
        row = 12;
        break;
    default:
        break;
    }

    switch (func) {
    case 1: /* GX_TG_MTX2x4 */
        SET_REG_FIELD(reg, 1, 1, 0);
        SET_REG_FIELD(reg, 1, 2, form);
        SET_REG_FIELD(reg, 3, 4, 0);
        SET_REG_FIELD(reg, 5, 7, row);
        break;
    case 0: /* GX_TG_MTX3x4 */
        SET_REG_FIELD(reg, 1, 1, 1);
        SET_REG_FIELD(reg, 1, 2, form);
        SET_REG_FIELD(reg, 3, 4, 0);
        SET_REG_FIELD(reg, 5, 7, row);
        break;
    case 2: /* GX_TG_BUMP0 to GX_TG_BUMP7 */
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        SET_REG_FIELD(reg, 1, 1, 0);
        SET_REG_FIELD(reg, 1, 2, form);
        SET_REG_FIELD(reg, 3, 4, 1);
        SET_REG_FIELD(reg, 5, 7, row);
        SET_REG_FIELD(reg, 3, 12, src - 12);
        SET_REG_FIELD(reg, 3, 15, func - 2);
        break;
    case 10: /* GX_TG_SRTG */
        SET_REG_FIELD(reg, 1, 1, 0);
        SET_REG_FIELD(reg, 1, 2, form);
        if (src == 19) {
            SET_REG_FIELD(reg, 3, 4, 2);
        } else {
            SET_REG_FIELD(reg, 3, 4, 3);
        }
        SET_REG_FIELD(reg, 5, 7, 2);
        break;
    default:
        break;
    }

    GX_WRITE_XF_REG(dst + 0x40, reg);

    reg = 0;
    SET_REG_FIELD(reg, 6, 0, postMtx - 64);
    SET_REG_FIELD(reg, 1, 8, normalize);
    GX_WRITE_XF_REG(dst + 0x50, reg);

    switch (dst) {
    case 0:
        SET_REG_FIELD(__GXData->matIdxA, 6, 6, mtx);
        break;
    case 1:
        SET_REG_FIELD(__GXData->matIdxA, 6, 12, mtx);
        break;
    case 2:
        SET_REG_FIELD(__GXData->matIdxA, 6, 18, mtx);
        break;
    case 3:
        SET_REG_FIELD(__GXData->matIdxA, 6, 24, mtx);
        break;
    case 4:
        SET_REG_FIELD(__GXData->matIdxB, 6, 0, mtx);
        break;
    case 5:
        SET_REG_FIELD(__GXData->matIdxB, 6, 6, mtx);
        break;
    case 6:
        SET_REG_FIELD(__GXData->matIdxB, 6, 12, mtx);
        break;
    default:
        SET_REG_FIELD(__GXData->matIdxB, 6, 18, mtx);
        break;
    }
    fn_800601E8(dst + 1);
}

void fn_8005B93C(u8 nTexGens) {
    SET_REG_FIELD(__GXData->genMode, 4, 0, nTexGens);
    GX_WRITE_XF_REG(0x3F, nTexGens);
    __GXData->dirtyState |= 4;
}

void GXSetMisc(s32 token, u32 val) {
    switch (token) {
    case GX_MT_XF_FLUSH:
        __GXData->vNum = val;
        __GXData->unk_0x000 = !__GXData->vNum;
        __GXData->bpSent = 1;
        if (__GXData->vNum) {
            __GXData->dirtyState |= 8;
        }
        break;
    case GX_MT_DL_SAVE_CONTEXT:
        __GXData->dlSaveContext = (val != 0);
        break;
    case GX_MT_ABORT_WAIT_COPYOUT:
        __GXData->abtWaitPECopy = (val != 0);
        break;
    case GX_MT_NULL:
        break;
    }
}

void fn_8005BA0C(void) {
    if (__GXData->dirtyState) {
        fn_8005C1CC();
    }
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    fn_8003F648();
}

void fn_8005BA68(void) {
    if (__GXData->abtWaitPECopy && fn_8005A45C() != NULL) {
        __GXAbortWaitPECopyDone();
    }

    __PIRegs[6] = 1;
    __GXAbortWait(50);
    __PIRegs[6] = 0;
    __GXAbortWait(5);
}

void fn_8005BBD4(void) {
    if (__GXData->abtWaitPECopy && fn_8005A45C() != NULL) {
        __GXAbortWaitPECopyDone();
    }

    __PIRegs[6] = 1;
    __GXAbortWait(50);
    __PIRegs[6] = 0;
    __GXAbortWait(5);

    fn_8005A300();
}

void fn_8005BD44(void) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    GX_WRITE_BP_REG(0x45000002);
    fn_8005BA0C();
    lbl_8053A6F0 = 0;
    OSRestoreInterrupts(enabled);
}

void fn_8005BDDC(void) {
    BOOL enabled;

    fn_8005BD44();
    enabled = OSDisableInterrupts();
    while (!lbl_8053A6F0) {
        fn_8004613C(&lbl_8053A6F4);
    }
    OSRestoreInterrupts(enabled);
}

void fn_8005BE5C(void) {
    GX_WRITE_BP_REG(__GXData->bpMask);
    __GXData->bpSent = 0;
}

void fn_8005BE80(s32 func, u8 threshold) {
    GX_SET_PE_REG(3, (func << 8) | threshold);
}

void fn_8005BE94(s32 mode) {
    u16 reg = 0;

    SET_REG_FIELD(reg, 2, 0, mode);
    SET_REG_FIELD(reg, 1, 2, 1);
    GX_SET_PE_REG(4, reg);
}

void fn_8005BEB4(u8 updateEnable) {
    SET_REG_FIELD(GX_GET_PE_REG(1), 1, 4, updateEnable);
}

void fn_8005BECC(s32 type, s32 srcFactor, s32 dstFactor, s32 op) {
    u32 reg = GX_GET_PE_REG(1);

    SET_REG_FIELD(reg, 1, 0, type == 1 || type == 3);
    SET_REG_FIELD(reg, 1, 11, type == 3);
    SET_REG_FIELD(reg, 1, 1, type == 2);
    SET_REG_FIELD(reg, 4, 12, op);
    SET_REG_FIELD(reg, 3, 8, srcFactor);
    SET_REG_FIELD(reg, 3, 5, dstFactor);
    SET_REG_FIELD(reg, 8, 24, 0x41);
    GX_SET_PE_REG(1, reg);
}

void fn_8005BF30(u8 updateEnable) {
    SET_REG_FIELD(GX_GET_PE_REG(1), 1, 3, updateEnable);
}

void fn_8005BF48(u8 enable, u8 alpha) {
    volatile u16* peReg = __peReg;
    u32 reg = 0;

    SET_REG_FIELD(reg, 8, 0, alpha);
    SET_REG_FIELD(reg, 1, 8, enable);
    peReg[2] = reg;
}

void fn_8005BF6C(u8 dither) {
    SET_REG_FIELD(GX_GET_PE_REG(1), 1, 2, dither);
}

void fn_8005BF84(u8 compareEnable, s32 func, u32 updateEnable) {
    volatile u16* peReg = __peReg;
    u32 reg = 0;

    SET_REG_FIELD(reg, 1, 0, compareEnable);
    SET_REG_FIELD(reg, 3, 1, func);
    SET_REG_FIELD(reg, 1, 4, updateEnable);
    peReg[0] = reg;
}

void fn_8005BFA4(u16 x, u16 y, u32* color) {
    u32 addr = 0xC8000000;

    SET_REG_FIELD(addr, 10, 2, x);
    SET_REG_FIELD(addr, 10, 12, y);
    SET_REG_FIELD(addr, 2, 22, 0);
    *color = *(u32*)addr;
}

#pragma dont_inline on
void fn_8005C00C(s16 interrupt, OSContext* context) {
    u16 token;
    OSContext exceptionContext;
    u32 reg;

    token = GX_GET_PE_REG(7);
    if (lbl_8053A6E8 != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        lbl_8053A6E8(token);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
    reg = GX_GET_PE_REG(5);
    SET_REG_FIELD(reg, 1, 2, 1);
    GX_SET_PE_REG(5, reg);
}

void fn_8005C0D8(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;
    u32 reg;

    reg = GX_GET_PE_REG(5);
    SET_REG_FIELD(reg, 1, 3, 1);
    GX_SET_PE_REG(5, reg);
    lbl_8053A6F0 = 1;
    if (lbl_8053A6EC != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        lbl_8053A6EC();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
    fn_80046228(&lbl_8053A6F4);
}

extern void fn_8005DFD4(void);
extern void fn_8005E988(void);
extern void fn_8005C4E4(void);
extern void fn_8005AA14(void);
#pragma dont_inline on
void __GXPEInit(void) {
    u32 reg;

    __OSSetInterruptHandler(0x12, fn_8005C00C);
    __OSSetInterruptHandler(0x13, fn_8005C0D8);
    OSInitThreadQueue(&lbl_8053A6F4);
    __OSUnmaskInterrupts(0x2000);
    __OSUnmaskInterrupts(0x1000);

    reg = GX_GET_PE_REG(5);
    SET_REG_FIELD(reg, 1, 2, 1);
    SET_REG_FIELD(reg, 1, 3, 1);
    SET_REG_FIELD(reg, 1, 0, 1);
    SET_REG_FIELD(reg, 1, 1, 1);
    GX_SET_PE_REG(5, reg);
}

#pragma dont_inline on
void fn_8005C1CC(void) {
    u32 dirtyState = __GXData->dirtyState;

    if (dirtyState & 1) {
        fn_8005DFD4();
    }
    if (dirtyState & 2) {
        fn_8005E988();
    }
    if (dirtyState & 4) {
        fn_8005C4E4();
    }
    if (dirtyState & 8) {
        fn_8005A958();
    }
    if (dirtyState & 0x10) {
        fn_8005B290();
    }
    if (dirtyState & 0x18) {
        fn_8005AA14();
    }
    __GXData->dirtyState = 0;
}

#pragma dont_inline on
void fn_8005C24C(s32 type, s32 fmt, u16 count) {
    u32 dirtyState = __GXData->dirtyState;

    if (dirtyState != 0) {
        if (dirtyState & 1) {
            fn_8005DFD4();
        }
        if (dirtyState & 2) {
            fn_8005E988();
        }
        if (dirtyState & 4) {
            fn_8005C4E4();
        }
        if (dirtyState & 8) {
            fn_8005A958();
        }
        if (dirtyState & 0x10) {
            fn_8005B290();
        }
        if (dirtyState & 0x18) {
            fn_8005AA14();
        }
        __GXData->dirtyState = 0;
    }
    if (*(u32*)__GXData == 0) {
        fn_8005C31C();
    }
    GXWGFifo.u8 = fmt | type;
    GXWGFifo.u16 = count;
}
#pragma dont_inline reset

#pragma dont_inline reset

#pragma dont_inline reset

void fn_8005C31C(void) {
    u32 i;
    u32 vNum = __GXData->vNum;
    u32 vLim = __GXData->vLim;
    u32 numD = vNum * vLim;

    GXWGFifo.u8 = 0x98;
    GXWGFifo.u16 = vNum;
    for (i = 0; i < numD; i += 4) {
        GXWGFifo.u32 = 0;
    }
    __GXData->bpSent = 1;
}

void fn_8005C3A4(u8 width, s32 texOffsets) {
    SET_REG_FIELD(__GXData->lpSize, 8, 0, width);
    SET_REG_FIELD(__GXData->lpSize, 3, 16, texOffsets);
    GX_WRITE_BP_REG(__GXData->lpSize);
    __GXData->bpSent = 0;
}

void fn_8005C3E4(u8 pointSize, s32 texOffsets) {
    SET_REG_FIELD(__GXData->lpSize, 8, 8, pointSize);
    SET_REG_FIELD(__GXData->lpSize, 3, 19, texOffsets);
    GX_WRITE_BP_REG(__GXData->lpSize);
    __GXData->bpSent = 0;
}

void fn_8005C424(s32 coord, u32 lineEnable, u8 pointEnable) {
    SET_REG_FIELD(__GXData->suTs0[coord], 1, 18, lineEnable);
    SET_REG_FIELD(__GXData->suTs0[coord], 1, 19, pointEnable);
    GX_WRITE_BP_REG(__GXData->suTs0[coord]);
    __GXData->bpSent = 0;
}

#pragma dont_inline reset

void fn_8005C46C(s32 mode) {
    switch (mode) {
        case 1:
            mode = 2;
            break;
        case 2:
            mode = 1;
            break;
    }

    SET_REG_FIELD(__GXData->genMode, 2, 14, mode);
    __GXData->dirtyState |= 4;
}

void fn_8005C4B0(u32 enable) {
    SET_REG_FIELD(__GXData->genMode, 1, 19, enable);
    GX_WRITE_BP_REG(0xFE080000);
    GX_WRITE_BP_REG(__GXData->genMode);
}

void fn_8005C4E4(void) {
    GX_WRITE_BP_REG(__GXData->genMode);
    __GXData->bpSent = 0;
}

void fn_8005C508(u16 left, u16 top, u16 wd, u16 ht) {
    __GXData->cpDispSrc = 0;
    SET_REG_FIELD(__GXData->cpDispSrc, 10, 0, left);
    SET_REG_FIELD(__GXData->cpDispSrc, 10, 10, top);
    SET_REG_FIELD(__GXData->cpDispSrc, 8, 24, 0x49);

    __GXData->cpDispSize = 0;
    SET_REG_FIELD(__GXData->cpDispSize, 10, 0, wd - 1);
    SET_REG_FIELD(__GXData->cpDispSize, 10, 10, ht - 1);
    SET_REG_FIELD(__GXData->cpDispSize, 8, 24, 0x4A);
}

void fn_8005C584(u16 left, u16 top, u16 width, u16 height) {
    __GXData->cpTexSrc = 0;
    SET_REG_FIELD(__GXData->cpTexSrc, 10, 0, left);
    SET_REG_FIELD(__GXData->cpTexSrc, 10, 10, top);
    SET_REG_FIELD(__GXData->cpTexSrc, 8, 24, 0x49);
    __GXData->cpTexSize = 0;
    SET_REG_FIELD(__GXData->cpTexSize, 10, 0, width - 1);
    SET_REG_FIELD(__GXData->cpTexSize, 10, 10, height - 1);
    SET_REG_FIELD(__GXData->cpTexSize, 8, 24, 0x4A);
}

void fn_8005C600(u16 width, u16 height) {
    __GXData->cpDispStride = 0;
    SET_REG_FIELD(__GXData->cpDispStride, 10, 0, (u16)(width * 2) >> 5);
    SET_REG_FIELD(__GXData->cpDispStride, 8, 24, 0x4D);
}

extern void fn_8005D618(s32 format, u16 width, u16 height, u32* rowTiles, u32* colTiles, u32* cmpTiles);
void fn_8005C634(u16 width, u16 height, s32 format, u8 mipmap) {
    u32 rowTiles;
    u32 colTiles;
    u32 cmpTiles;
    u32 peTexFmt;

    __GXData->cpTexZ = 0;
    peTexFmt = format & 0xF;
    if (format == GX_TF_Z16) {
        peTexFmt = 0xB;
    }

    switch (format) {
        case 0: // GX_TF_I4
        case 1: // GX_TF_I8
        case 2: // GX_TF_IA4
        case 3: // GX_TF_IA8
        case 0x26: // GX_CTF_YUVA8
            SET_REG_FIELD(__GXData->cpTex, 2, 15, 3);
            break;
        default:
            SET_REG_FIELD(__GXData->cpTex, 2, 15, 2);
            break;
    }

    __GXData->cpTexZ = (format & 0x10) == 0x10;
    __GXData->cpTex = (__GXData->cpTex & ~8) | (peTexFmt & 8);
    peTexFmt &= 7;
    fn_8005D618(format, width, height, &rowTiles, &colTiles, &cmpTiles);

    __GXData->cpTexStride = 0;
    SET_REG_FIELD(__GXData->cpTexStride, 10, 0, rowTiles * cmpTiles);
    SET_REG_FIELD(__GXData->cpTexStride, 8, 24, 0x4D);
    SET_REG_FIELD(__GXData->cpTex, 1, 9, mipmap);
    SET_REG_FIELD(__GXData->cpTex, 3, 4, peTexFmt);
}

void fn_8005C764(s32 mode) {
    SET_REG_FIELD(__GXData->cpDisp, 2, 12, mode);
    SET_REG_FIELD(__GXData->cpTex, 2, 12, 0);
}

void fn_8005C788(u32 clamp) {
    u8 clampBottom;
    u8 clampTop;

    clampTop = (clamp & 1) == 1;
    clampBottom = (clamp & 2) == 2;
    SET_REG_FIELD(__GXData->cpDisp, 1, 0, clampTop);
    SET_REG_FIELD(__GXData->cpDisp, 1, 1, clampBottom);
    SET_REG_FIELD(__GXData->cpTex, 1, 0, clampTop);
    SET_REG_FIELD(__GXData->cpTex, 1, 1, clampBottom);
}

u16 fn_8005C7E0(u16 efbHeight, f32 yScale) {
    u32 scale = fn_80067334(256.0f / yScale) & 0x1FF;

    return __GXGetNumXfbLines(efbHeight, scale);
}

#pragma use_lmw_stmw on
f32 fn_8005C870(u16 efbHeight, u16 xfbHeight) {
    f32 fScale;
    f32 yScale;
    u32 iScale;
    u32 tgtHt;
    u32 realHt;

    tgtHt = xfbHeight;
    yScale = (f32)tgtHt / (f32)efbHeight;
    iScale = fn_80067334(256.0f / yScale) & 0x1FF;
    realHt = __GXGetNumXfbLines(efbHeight, iScale);

    while (realHt > xfbHeight) {
        tgtHt--;
        yScale = (f32)tgtHt / (f32)efbHeight;
        iScale = fn_80067334(256.0f / yScale) & 0x1FF;
        realHt = __GXGetNumXfbLines(efbHeight, iScale);
    }

    fScale = yScale;
    while (realHt < xfbHeight) {
        fScale = yScale;
        tgtHt++;
        yScale = (f32)tgtHt / (f32)efbHeight;
        iScale = fn_80067334(256.0f / yScale) & 0x1FF;
        realHt = __GXGetNumXfbLines(efbHeight, iScale);
    }

    return fScale;
}
#pragma use_lmw_stmw reset

u32 fn_8005CAA8(f32 vscale) {
    u32 scale;
    u32 check;
    u32 reg;
    u32 height;

    scale = fn_80067334(256.0f / vscale) & 0x1FF;
    check = scale != 0x100;

    reg = 0;
    SET_REG_FIELD(reg, 9, 0, scale);
    SET_REG_FIELD(reg, 8, 24, 0x4E);
    GX_WRITE_BP_REG(reg);
    __GXData->bpSent = 0;

    SET_REG_FIELD(__GXData->cpDisp, 1, 10, check);
    height = GET_REG_FIELD(__GXData->cpDispSize, 10, 10) + 1;
    return __GXGetNumXfbLines(height, scale);
}

void fn_8005CB74(GXColor color, u32 z) {
    u32 reg;

    reg = 0;
    SET_REG_FIELD(reg, 8, 0, color.r);
    SET_REG_FIELD(reg, 8, 8, color.a);
    SET_REG_FIELD(reg, 8, 24, 0x4F);
    GX_WRITE_BP_REG(reg);

    reg = 0;
    SET_REG_FIELD(reg, 8, 0, color.b);
    SET_REG_FIELD(reg, 8, 8, color.g);
    SET_REG_FIELD(reg, 8, 24, 0x50);
    GX_WRITE_BP_REG(reg);

    reg = 0;
    SET_REG_FIELD(reg, 24, 0, z);
    SET_REG_FIELD(reg, 8, 24, 0x51);
    GX_WRITE_BP_REG(reg);
    __GXData->bpSent = 0;
}

#pragma use_lmw_stmw on
void fn_8005CBEC(u8 aa, const u8 sample_pattern[12][2], u8 vf, const u8 vfilter[7]) {
    u32 msLoc0;
    u32 msLoc1;
    u32 msLoc2;
    u32 msLoc3;
    u32 coeff0;
    u32 coeff1;

    if (aa) {
        msLoc0 = 0;
        msLoc1 = 0;
        msLoc2 = 0;
        msLoc3 = 0;
        SET_REG_FIELD(msLoc0, 4, 0, sample_pattern[0][0]);
        SET_REG_FIELD(msLoc0, 4, 4, sample_pattern[0][1]);
        SET_REG_FIELD(msLoc0, 4, 8, sample_pattern[1][0]);
        SET_REG_FIELD(msLoc0, 4, 12, sample_pattern[1][1]);
        SET_REG_FIELD(msLoc0, 4, 16, sample_pattern[2][0]);
        SET_REG_FIELD(msLoc0, 4, 20, sample_pattern[2][1]);
        SET_REG_FIELD(msLoc0, 8, 24, 1);
        SET_REG_FIELD(msLoc1, 4, 0, sample_pattern[3][0]);
        SET_REG_FIELD(msLoc1, 4, 4, sample_pattern[3][1]);
        SET_REG_FIELD(msLoc1, 4, 8, sample_pattern[4][0]);
        SET_REG_FIELD(msLoc1, 4, 12, sample_pattern[4][1]);
        SET_REG_FIELD(msLoc1, 4, 16, sample_pattern[5][0]);
        SET_REG_FIELD(msLoc1, 4, 20, sample_pattern[5][1]);
        SET_REG_FIELD(msLoc1, 8, 24, 2);
        SET_REG_FIELD(msLoc2, 4, 0, sample_pattern[6][0]);
        SET_REG_FIELD(msLoc2, 4, 4, sample_pattern[6][1]);
        SET_REG_FIELD(msLoc2, 4, 8, sample_pattern[7][0]);
        SET_REG_FIELD(msLoc2, 4, 12, sample_pattern[7][1]);
        SET_REG_FIELD(msLoc2, 4, 16, sample_pattern[8][0]);
        SET_REG_FIELD(msLoc2, 4, 20, sample_pattern[8][1]);
        SET_REG_FIELD(msLoc2, 8, 24, 3);
        SET_REG_FIELD(msLoc3, 4, 0, sample_pattern[9][0]);
        SET_REG_FIELD(msLoc3, 4, 4, sample_pattern[9][1]);
        SET_REG_FIELD(msLoc3, 4, 8, sample_pattern[10][0]);
        SET_REG_FIELD(msLoc3, 4, 12, sample_pattern[10][1]);
        SET_REG_FIELD(msLoc3, 4, 16, sample_pattern[11][0]);
        SET_REG_FIELD(msLoc3, 4, 20, sample_pattern[11][1]);
        SET_REG_FIELD(msLoc3, 8, 24, 4);
    } else {
        msLoc0 = 0x01666666;
        msLoc1 = 0x02666666;
        msLoc2 = 0x03666666;
        msLoc3 = 0x04666666;
    }

    GX_WRITE_BP_REG(msLoc0);
    GX_WRITE_BP_REG(msLoc1);
    GX_WRITE_BP_REG(msLoc2);
    GX_WRITE_BP_REG(msLoc3);

    coeff0 = 0;
    SET_REG_FIELD(coeff0, 8, 24, 0x53);
    coeff1 = 0;
    SET_REG_FIELD(coeff1, 8, 24, 0x54);

    if (vf) {
        SET_REG_FIELD(coeff0, 6, 0, vfilter[0]);
        SET_REG_FIELD(coeff0, 6, 6, vfilter[1]);
        SET_REG_FIELD(coeff0, 6, 12, vfilter[2]);
        SET_REG_FIELD(coeff0, 6, 18, vfilter[3]);
        SET_REG_FIELD(coeff1, 6, 0, vfilter[4]);
        SET_REG_FIELD(coeff1, 6, 6, vfilter[5]);
        SET_REG_FIELD(coeff1, 6, 12, vfilter[6]);
    } else {
        SET_REG_FIELD(coeff0, 6, 0, 0);
        SET_REG_FIELD(coeff0, 6, 6, 0);
        SET_REG_FIELD(coeff0, 6, 12, 21);
        SET_REG_FIELD(coeff0, 6, 18, 22);
        SET_REG_FIELD(coeff1, 6, 0, 21);
        SET_REG_FIELD(coeff1, 6, 6, 0);
        SET_REG_FIELD(coeff1, 6, 12, 0);
    }

    GX_WRITE_BP_REG(coeff0);
    GX_WRITE_BP_REG(coeff1);
    __GXData->bpSent = 0;
}
#pragma use_lmw_stmw reset

void fn_8005CDF4(s32 gamma) {
    SET_REG_FIELD(__GXData->cpDisp, 2, 7, gamma);
}

void fn_8005CE08(void* dest, u8 clear) {
    u32 reg;
    u32 tempPeCtrl;
    u32 phyAddr;
    u8 changePeCtrl;

    if (clear) {
        reg = __GXData->zmode;
        SET_REG_FIELD(reg, 1, 0, 1);
        SET_REG_FIELD(reg, 3, 1, 7);
        GX_WRITE_BP_REG(reg);

        reg = __GXData->cmode0;
        SET_REG_FIELD(reg, 1, 0, 0);
        SET_REG_FIELD(reg, 1, 1, 0);
        GX_WRITE_BP_REG(reg);
    }

    changePeCtrl = FALSE;
    if ((clear || GET_REG_FIELD(__GXData->bpMask, 3, 0) == 3) && GET_REG_FIELD(__GXData->bpMask, 1, 6) == 1) {
        changePeCtrl = TRUE;
        tempPeCtrl = __GXData->bpMask;
        SET_REG_FIELD(tempPeCtrl, 1, 6, 0);
        GX_WRITE_BP_REG(tempPeCtrl);
    }

    GX_WRITE_BP_REG(__GXData->cpDispSrc);
    GX_WRITE_BP_REG(__GXData->cpDispSize);
    GX_WRITE_BP_REG(__GXData->cpDispStride);

    phyAddr = (u32)dest & 0x3FFFFFFF;
    reg = 0;
    SET_REG_FIELD(reg, 21, 0, phyAddr >> 5);
    SET_REG_FIELD(reg, 8, 24, 0x4B);
    GX_WRITE_BP_REG(reg);

    SET_REG_FIELD(__GXData->cpDisp, 1, 11, clear);
    SET_REG_FIELD(__GXData->cpDisp, 1, 14, 1);
    SET_REG_FIELD(__GXData->cpDisp, 8, 24, 0x52);
    GX_WRITE_BP_REG(__GXData->cpDisp);

    if (clear) {
        GX_WRITE_BP_REG(__GXData->zmode);
        GX_WRITE_BP_REG(__GXData->cmode0);
    }

    if (changePeCtrl) {
        GX_WRITE_BP_REG(__GXData->bpMask);
    }
    __GXData->bpSent = 0;
}

void fn_8005CF70(void* dest, u8 clear) {
    u32 reg;
    u32 tempPeCtrl;
    u8 changePeCtrl;

    if (clear) {
        reg = __GXData->zmode;
        SET_REG_FIELD(reg, 1, 0, 1);
        SET_REG_FIELD(reg, 3, 1, 7);
        GX_WRITE_BP_REG(reg);

        reg = __GXData->cmode0;
        SET_REG_FIELD(reg, 1, 0, 0);
        SET_REG_FIELD(reg, 1, 1, 0);
        GX_WRITE_BP_REG(reg);
    }

    changePeCtrl = FALSE;
    tempPeCtrl = __GXData->bpMask;
    if (__GXData->cpTexZ && GET_REG_FIELD(tempPeCtrl, 3, 0) != 3) {
        changePeCtrl = TRUE;
        SET_REG_FIELD(tempPeCtrl, 3, 0, 3);
    }
    if ((clear || GET_REG_FIELD(tempPeCtrl, 3, 0) == 3) && GET_REG_FIELD(tempPeCtrl, 1, 6) == 1) {
        changePeCtrl = TRUE;
        SET_REG_FIELD(tempPeCtrl, 1, 6, 0);
    }
    if (changePeCtrl) {
        GX_WRITE_BP_REG(tempPeCtrl);
    }

    GX_WRITE_BP_REG(__GXData->cpTexSrc);
    GX_WRITE_BP_REG(__GXData->cpTexSize);
    GX_WRITE_BP_REG(__GXData->cpTexStride);

    reg = 0;
    reg = __rlwimi(reg, (u32)dest, 27, 11, 31);
    SET_REG_FIELD(reg, 8, 24, 0x4B);
    GX_WRITE_BP_REG(reg);

    SET_REG_FIELD(__GXData->cpTex, 1, 11, clear);
    SET_REG_FIELD(__GXData->cpTex, 1, 14, 0);
    SET_REG_FIELD(__GXData->cpTex, 8, 24, 0x52);
    GX_WRITE_BP_REG(__GXData->cpTex);

    if (clear) {
        GX_WRITE_BP_REG(__GXData->zmode);
        GX_WRITE_BP_REG(__GXData->cmode0);
    }

    if (changePeCtrl) {
        GX_WRITE_BP_REG(__GXData->bpMask);
    }
    __GXData->bpSent = 0;
}

void fn_8005D0FC(void) {
    u32 reg;

    reg = 0x550003FF;
    GX_WRITE_BP_REG(reg);
    reg = 0x560003FF;
    GX_WRITE_BP_REG(reg);
    __GXData->bpSent = 0;
}

void fn_8005D134(GXLightObj* obj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    obj->a[0] = a0;
    obj->a[1] = a1;
    obj->a[2] = a2;
    obj->k[0] = k0;
    obj->k[1] = k1;
    obj->k[2] = k2;
}

void fn_8005D150(GXLightObj* obj, f32 x, f32 y, f32 z) {
    obj->lpos[0] = x;
    obj->lpos[1] = y;
    obj->lpos[2] = z;
}

void fn_8005D160(void *arg0, s32 *arg1) {
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) *arg1;
}

void fn_8005D16C(GXLightObj* obj, u32 light) {
    u32 addr;
    u32 idx;

    idx = (31 - __cntlzw(light)) & 7;
    addr = idx * 0x10 + 0x600;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = addr | 0xF0000;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = obj->color;
    GXWGFifo.f32 = obj->a[0];
    GXWGFifo.f32 = obj->a[1];
    GXWGFifo.f32 = obj->a[2];
    GXWGFifo.f32 = obj->k[0];
    GXWGFifo.f32 = obj->k[1];
    GXWGFifo.f32 = obj->k[2];
    GXWGFifo.f32 = obj->lpos[0];
    GXWGFifo.f32 = obj->lpos[1];
    GXWGFifo.f32 = obj->lpos[2];
    GXWGFifo.f32 = obj->ldir[0];
    GXWGFifo.f32 = obj->ldir[1];
    GXWGFifo.f32 = obj->ldir[2];
    __GXData->bpSent = 1;
}

void fn_8005D1E8(s32 chan, GXColor color) {
    u32 reg;
    u32 colIdx;

    switch (chan) {
    case GX_COLOR0:
        reg = GXCOLOR_AS_U32(color) & ~0xFF;
        SET_REG_FIELD(reg, 8, 0, __GXData->ambColor[0]);
        colIdx = 0;
        break;
    case GX_COLOR1:
        reg = GXCOLOR_AS_U32(color) & ~0xFF;
        SET_REG_FIELD(reg, 8, 0, __GXData->ambColor[1]);
        colIdx = 1;
        break;
    case GX_ALPHA0:
        reg = __GXData->ambColor[0];
        SET_REG_FIELD(reg, 8, 0, color.a);
        colIdx = 0;
        break;
    case GX_ALPHA1:
        reg = __GXData->ambColor[1];
        SET_REG_FIELD(reg, 8, 0, color.a);
        colIdx = 1;
        break;
    case GX_COLOR0A0:
        reg = GXCOLOR_AS_U32(color);
        colIdx = 0;
        break;
    case GX_COLOR1A1:
        reg = GXCOLOR_AS_U32(color);
        colIdx = 1;
        break;
    default:
        return;
    }

    GX_WRITE_XF_REG(colIdx + 10, reg);
    __GXData->bpSent = 1;
    __GXData->ambColor[colIdx] = reg;
}

void fn_8005D2D8(s32 chan, GXColor color) {
    u32 reg;
    u32 colIdx;

    switch (chan) {
    case GX_COLOR0:
        reg = (GXCOLOR_AS_U32(color) & ~0xFF) | (__GXData->matColor[0] & 0xFF);
        colIdx = 0;
        break;
    case GX_COLOR1:
        reg = (GXCOLOR_AS_U32(color) & ~0xFF) | (__GXData->matColor[1] & 0xFF);
        colIdx = 1;
        break;
    case GX_ALPHA0:
        reg = (__GXData->matColor[0] & ~0xFF) | color.a;
        colIdx = 0;
        break;
    case GX_ALPHA1:
        reg = (__GXData->matColor[1] & ~0xFF) | color.a;
        colIdx = 1;
        break;
    case GX_COLOR0A0:
        reg = GXCOLOR_AS_U32(color);
        colIdx = 0;
        break;
    case GX_COLOR1A1:
        reg = GXCOLOR_AS_U32(color);
        colIdx = 1;
        break;
    default:
        return;
    }

    GX_WRITE_XF_REG(colIdx + 12, reg);
    __GXData->bpSent = 1;
    __GXData->matColor[colIdx] = reg;
}

void fn_8005D3C8(u8 nChans) {
    SET_REG_FIELD(__GXData->genMode, 3, 4, nChans);
    GX_WRITE_XF_REG(9, nChans);
    __GXData->dirtyState |= 4;
}

void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffFn, s32 attnFn) {
    u32 reg;
    u32 idx;

    idx = chan & 3;
    reg = 0;
    SET_REG_FIELD(reg, 1, 1, enable);
    SET_REG_FIELD(reg, 1, 0, matSrc);
    SET_REG_FIELD(reg, 1, 6, ambSrc);
    if (attnFn == 0) {
        diffFn = 0;
    }
    SET_REG_FIELD(reg, 2, 7, diffFn);
    SET_REG_FIELD(reg, 1, 9, attnFn != 2);
    SET_REG_FIELD(reg, 1, 10, attnFn != 0);
    reg = (reg & ~0x3C) | ((lightMask & 0xF) << 2);
    reg = (reg & ~0x7800) | (((lightMask >> 4) & 0xF) << 11);

    GX_WRITE_XF_REG(idx + 14, reg);
    if (chan == GX_COLOR0A0) {
        GX_WRITE_XF_REG(16, reg);
    } else if (chan == GX_COLOR1A1) {
        GX_WRITE_XF_REG(17, reg);
    }
    __GXData->bpSent = 1;
}

u32 fn_8005D4BC(u16 width, u16 height, u32 format, u8 mipmap, u8 maxLOD) {
    u32 tileShiftX;
    u32 tileShiftY;
    u32 tileBytes;
    u32 bufferSize;
    u32 nx;
    u32 ny;
    u32 level;

    switch (format) {
    case 0x0:
    case GX_TF_C4:
    case 0xE:
    case 0x20:
    case 0x30:
        tileShiftX = 3;
        tileShiftY = 3;
        break;
    case 0x1:
    case 0x2:
    case GX_TF_C8:
    case GX_TF_Z8:
    case 0x22:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x39:
    case 0x3A:
        tileShiftX = 3;
        tileShiftY = 2;
        break;
    case 0x3:
    case 0x4:
    case 0x5:
    case GX_TF_RGBA8:
    case GX_TF_C14X2:
    case GX_TF_Z16:
    case GX_TF_Z24X8:
    case 0x23:
    case 0x2B:
    case 0x2C:
    case 0x3C:
        tileShiftX = 2;
        tileShiftY = 2;
        break;
    default:
        tileShiftX = tileShiftY = 0;
        break;
    }

    if (format == GX_TF_RGBA8 || format == GX_TF_Z24X8) {
        tileBytes = 64;
    } else {
        tileBytes = 32;
    }

    if (mipmap == 1) {
        bufferSize = 0;
        for (level = 0; level < maxLOD; level++) {
            nx = (width + (1 << tileShiftX) - 1) >> tileShiftX;
            ny = (height + (1 << tileShiftY) - 1) >> tileShiftY;
            bufferSize += tileBytes * (nx * ny);
            if (width == 1 && height == 1) {
                break;
            }
            width = (width > 1) ? width >> 1 : 1;
            height = (height > 1) ? height >> 1 : 1;
        }
    } else {
        nx = (width + (1 << tileShiftX) - 1) >> tileShiftX;
        ny = (height + (1 << tileShiftY) - 1) >> tileShiftY;
        bufferSize = tileBytes * (nx * ny);
    }

    return bufferSize;
}

void fn_8005D618(s32 format, u16 width, u16 height, u32* rowTiles, u32* colTiles, u32* cmpTiles) {
    u32 texRowShift;
    u32 texColShift;

    switch (format) {
    case 0x0:
    case 0x8:
    case 0xE:
    case 0x20:
    case 0x30:
        texRowShift = 3;
        texColShift = 3;
        break;
    case 0x1:
    case 0x2:
    case 0x9:
    case 0x11:
    case 0x22:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x39:
    case 0x3A:
        texRowShift = 3;
        texColShift = 2;
        break;
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0xA:
    case 0x13:
    case 0x16:
    case 0x23:
    case 0x2B:
    case 0x2C:
    case 0x3C:
        texRowShift = 2;
        texColShift = 2;
        break;
    default:
        texRowShift = texColShift = 0;
        break;
    }

    if (width == 0) {
        width = 1;
    }
    if (height == 0) {
        height = 1;
    }
    *rowTiles = (width + (1 << texRowShift) - 1) >> texRowShift;
    *colTiles = (height + (1 << texColShift) - 1) >> texColShift;
    *cmpTiles = (format == 0x6 || format == 0x16) ? 2 : 1;
}

#pragma use_lmw_stmw on
void fn_8005D6E0(GXTexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap) {
    u32 maxLOD;
    u16 rowT;
    u16 colT;
    u32 rowC;
    u32 colC;
    u8 lmax;

    memset(obj, 0, sizeof(GXTexObj));
    SET_REG_FIELD(obj->mode0, 2, 0, wrapS);
    SET_REG_FIELD(obj->mode0, 2, 2, wrapT);
    SET_REG_FIELD(obj->mode0, 1, 4, 1);

    if (mipmap) {
        obj->flags |= 1;
        if ((u32)(format - 8) <= 2) {
            SET_REG_FIELD(obj->mode0, 3, 5, 5);
        } else {
            SET_REG_FIELD(obj->mode0, 3, 5, 6);
        }
        if (width > height) {
            maxLOD = 31 - __cntlzw(width);
        } else {
            maxLOD = 31 - __cntlzw(height);
        }
        lmax = 16.0f * maxLOD;
        SET_REG_FIELD(obj->mode1, 8, 8, lmax);
    } else {
        SET_REG_FIELD(obj->mode0, 3, 5, 4);
    }

    obj->fmt = format;
    SET_REG_FIELD(obj->image0, 10, 0, width - 1);
    SET_REG_FIELD(obj->image0, 10, 10, height - 1);
    SET_REG_FIELD(obj->image0, 4, 20, format & 0xF);
    SET_REG_FIELD(obj->image3, 21, 0, (u32)image >> 5);

    switch (format & 0xF) {
    case 0x0:
    case 0x8:
        obj->loadFmt = 1;
        rowT = 3;
        colT = 3;
        break;
    case 0x1:
    case 0x2:
    case 0x9:
        obj->loadFmt = 2;
        rowT = 3;
        colT = 2;
        break;
    case 0x3:
    case 0x4:
    case 0x5:
    case 0xA:
        obj->loadFmt = 2;
        rowT = 2;
        colT = 2;
        break;
    case 0x6:
        obj->loadFmt = 3;
        rowT = 2;
        colT = 2;
        break;
    case 0xE:
        obj->loadFmt = 0;
        rowT = 3;
        colT = 3;
        break;
    default:
        obj->loadFmt = 2;
        rowT = 2;
        colT = 2;
        break;
    }

    rowC = (width + (1 << rowT) - 1) >> rowT;
    colC = (height + (1 << colT) - 1) >> colT;
    obj->loadCnt = (rowC * colC) & 0x7FFF;
    obj->flags |= 2;
}
#pragma use_lmw_stmw reset
void fn_8005D92C(GXTexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap,
                 u32 tlutName) {
    fn_8005D6E0(obj, image, width, height, format, wrapS, wrapT, mipmap);
    obj->flags &= ~2;
    obj->tlutName = tlutName;
}

void fn_8005D974(GXTexObj* obj, s32 minFilter, s32 magFilter, f32 minLod, f32 maxLod, f32 lodBias, u8 biasClamp,
                 u8 doEdgeLod, s32 maxAniso) {
    u8 lbias;
    u8 lmin;
    u8 lmax;

    if (lodBias < -4.0f) {
        lodBias = -4.0f;
    } else if (lodBias >= 4.0f) {
        lodBias = 3.99f;
    }
    lbias = 32.0f * lodBias;
    SET_REG_FIELD(obj->mode0, 8, 9, lbias);
    SET_REG_FIELD(obj->mode0, 1, 4, (magFilter == 1) ? 1 : 0);
    SET_REG_FIELD(obj->mode0, 3, 5, lbl_80539D20[minFilter]);
    SET_REG_FIELD(obj->mode0, 1, 8, doEdgeLod ? 0 : 1);
    SET_REG_FIELD(obj->mode0, 1, 17, 0);
    SET_REG_FIELD(obj->mode0, 1, 18, 0);
    SET_REG_FIELD(obj->mode0, 2, 19, maxAniso);
    SET_REG_FIELD(obj->mode0, 1, 21, biasClamp);

    if (minLod < 0.0f) {
        minLod = 0.0f;
    } else if (minLod > 10.0f) {
        minLod = 10.0f;
    }
    lmin = 16.0f * minLod;
    if (maxLod < 0.0f) {
        maxLod = 0.0f;
    } else if (maxLod > 10.0f) {
        maxLod = 10.0f;
    }
    lmax = 16.0f * maxLod;
    SET_REG_FIELD(obj->mode1, 8, 0, lmin);
    SET_REG_FIELD(obj->mode1, 8, 8, lmax);
}

s32 fn_8005DAD8(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x14);
}

u8 fn_8005DAE0(GXTexObj* obj) {
    return (obj->flags & 1) == 1;
}

void fn_8005DAF8(GXTexObj* obj, GXTexRegion* region, s32 id) {
    GXTlutRegion* tlutRegion;

    SET_REG_FIELD(obj->mode0, 8, 24, lbl_80539CE8[id]);
    SET_REG_FIELD(obj->mode1, 8, 24, lbl_80539CF0[id]);
    SET_REG_FIELD(obj->image0, 8, 24, lbl_80539CF8[id]);
    SET_REG_FIELD(region->image1, 8, 24, lbl_80539D00[id]);
    SET_REG_FIELD(region->image2, 8, 24, lbl_80539D08[id]);
    SET_REG_FIELD(obj->image3, 8, 24, lbl_80539D10[id]);

    GX_WRITE_BP_REG(obj->mode0);
    GX_WRITE_BP_REG(obj->mode1);
    GX_WRITE_BP_REG(obj->image0);
    GX_WRITE_BP_REG(region->image1);
    GX_WRITE_BP_REG(region->image2);
    GX_WRITE_BP_REG(obj->image3);

    if (!(obj->flags & 2)) {
        tlutRegion = __GXData->tlutRegionCallback(obj->tlutName);
        SET_REG_FIELD(tlutRegion->tlutObj.tlut, 8, 24, lbl_80539D18[id]);
        GX_WRITE_BP_REG(tlutRegion->tlutObj.tlut);
    }

    __GXData->tImage0[id] = obj->image0;
    __GXData->tMode0[id] = obj->mode0;
    __GXData->dirtyState |= 1;
    __GXData->bpSent = 0;
}

void fn_8005DC74(GXTexObj* obj, s32 id) {
    GXTexRegion* region = __GXData->texRegionCallback(obj, id);

    fn_8005DAF8(obj, region, id);
}

void fn_8005DCC8(GXTlutObj* obj, void* lut, s32 format, u16 numEntries) {
    obj->tlut = 0;
    SET_REG_FIELD(obj->tlut, 2, 10, format);
    SET_REG_FIELD(obj->loadTlut0, 21, 0, (u32)lut >> 5);
    SET_REG_FIELD(obj->loadTlut0, 8, 24, 0x64);
    obj->numEntries = numEntries;
}

void fn_8005DD00(GXTlutObj* obj, u32 idx) {
    GXTlutRegion* region = __GXData->tlutRegionCallback(idx);

    __GXFlushTextureState();
    GX_WRITE_BP_REG(obj->loadTlut0);
    GX_WRITE_BP_REG(region->loadTlut1);
    __GXFlushTextureState();
    SET_REG_FIELD(obj->tlut, 10, 0, region->loadTlut1);
    region->tlutObj = *obj;
}

void GXInitTexCacheRegion(GXTexRegion* region, u8 is32bMipmap, u32 tmemEven, s32 sizeEven, u32 tmemOdd, s32 sizeOdd) {
    u32 widthExp2;

    switch (sizeEven) {
        case 0:
            widthExp2 = 3;
            break;
        case 1:
            widthExp2 = 4;
            break;
        case 2:
            widthExp2 = 5;
            break;
    }

    region->image1 = 0;
    SET_REG_FIELD(region->image1, 15, 0, tmemEven >> 5);
    SET_REG_FIELD(region->image1, 3, 15, widthExp2);
    SET_REG_FIELD(region->image1, 3, 18, widthExp2);
    SET_REG_FIELD(region->image1, 1, 21, 0);

    switch (sizeOdd) {
        case 0:
            widthExp2 = 3;
            break;
        case 1:
            widthExp2 = 4;
            break;
        case 2:
            widthExp2 = 5;
            break;
        case 3:
            widthExp2 = 0;
            break;
    }

    region->image2 = 0;
    SET_REG_FIELD(region->image2, 15, 0, tmemOdd >> 5);
    SET_REG_FIELD(region->image2, 3, 15, widthExp2);
    SET_REG_FIELD(region->image2, 3, 18, widthExp2);
    region->is32bMipmap = is32bMipmap;
    region->isCached = 1;
}

void GXInitTlutRegion(GXTlutRegion* region, u32 tmemAddr, u32 tlutSize) {
    region->loadTlut1 = 0;
    region->loadTlut1 = (region->loadTlut1 & ~0x3FF) | (((tmemAddr - 0x80000) >> 9) & 0x3FF);
    SET_REG_FIELD(region->loadTlut1, 11, 10, tlutSize);
    SET_REG_FIELD(region->loadTlut1, 8, 24, 0x65);
}

void fn_8005DEC4(void) {
    __GXFlushTextureState();
    GX_WRITE_BP_REG(0x66001000);
    GX_WRITE_BP_REG(0x66001100);
    __GXFlushTextureState();
}

GXTexRegionCallback fn_8005DF0C(GXTexRegionCallback callback) {
    GXTexRegionCallback previous = __GXData->texRegionCallback;

    __GXData->texRegionCallback = callback;
    return previous;
}

GXTlutRegionCallback fn_8005DF20(GXTlutRegionCallback callback) {
    GXTlutRegionCallback previous = __GXData->tlutRegionCallback;

    __GXData->tlutRegionCallback = callback;
    return previous;
}

void fn_8005DF34(u32 tmap, u32 tcoord) {
    u32 w;
    u32 h;
    u8 s_bias;
    u8 t_bias;

    w = __GXData->tImage0[tmap] & 0x3FF;
    h = (__GXData->tImage0[tmap] >> 10) & 0x3FF;
    SET_REG_FIELD(__GXData->suTs0[tcoord], 16, 0, w);
    SET_REG_FIELD(__GXData->suTs1[tcoord], 16, 0, h);
    s_bias = (__GXData->tMode0[tmap] & 3) == 1;
    t_bias = ((__GXData->tMode0[tmap] >> 2) & 3) == 1;
    SET_REG_FIELD(__GXData->suTs0[tcoord], 1, 16, s_bias);
    SET_REG_FIELD(__GXData->suTs1[tcoord], 1, 16, t_bias);
    GX_WRITE_BP_REG(__GXData->suTs0[tcoord]);
    GX_WRITE_BP_REG(__GXData->suTs1[tcoord]);
    __GXData->bpSent = 0;
}

#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw on
void fn_8005DFD4(void) {
    u32 i;
    u32 nStages;
    u32 map;
    u32 coord;
    u32 nIndStages;
    u32* ptref;

    if (__GXData->tcsManEnab != 0xFF) {
        nStages = GET_REG_FIELD(__GXData->genMode, 4, 10) + 1;
        nIndStages = GET_REG_FIELD(__GXData->genMode, 3, 16);

        for (i = 0; i < nIndStages; i++) {
            switch (i) {
            case 0:
                map = GET_REG_FIELD(__GXData->indTexOrder, 3, 0);
                coord = GET_REG_FIELD(__GXData->indTexOrder, 3, 3);
                break;
            case 1:
                map = GET_REG_FIELD(__GXData->indTexOrder, 3, 6);
                coord = GET_REG_FIELD(__GXData->indTexOrder, 3, 9);
                break;
            case 2:
                map = GET_REG_FIELD(__GXData->indTexOrder, 3, 12);
                coord = GET_REG_FIELD(__GXData->indTexOrder, 3, 15);
                break;
            case 3:
                map = GET_REG_FIELD(__GXData->indTexOrder, 3, 18);
                coord = GET_REG_FIELD(__GXData->indTexOrder, 3, 21);
                break;
            }

            if (!(__GXData->tcsManEnab & (1 << coord))) {
                fn_8005DF34(map, coord);
            }
        }

        for (i = 0; i < nStages; i++) {
            ptref = &__GXData->tref[i / 2];
            map = __GXData->texmapId[i] & ~0x100;

            if (i & 1) {
                coord = GET_REG_FIELD(*ptref, 3, 15);
            } else {
                coord = GET_REG_FIELD(*ptref, 3, 3);
            }

            if (map != 0xFF && !(__GXData->tcsManEnab & (1 << coord)) && (__GXData->tevTcEnab & (1 << i))) {
                fn_8005DF34(map, coord);
            }
        }
    }
}

void __GXSetTmemConfig(u32 config) {
    switch (config) {
        case 2:
            GX_WRITE_BP_REG(0x8C0D8000);
            GX_WRITE_BP_REG(0x900DC000);
            GX_WRITE_BP_REG(0x8D0D8800);
            GX_WRITE_BP_REG(0x910DC800);
            GX_WRITE_BP_REG(0x8E0D9000);
            GX_WRITE_BP_REG(0x920DD000);
            GX_WRITE_BP_REG(0x8F0D9800);
            GX_WRITE_BP_REG(0x930DD800);
            GX_WRITE_BP_REG(0xAC0DA000);
            GX_WRITE_BP_REG(0xB00DC400);
            GX_WRITE_BP_REG(0xAD0DA800);
            GX_WRITE_BP_REG(0xB10DCC00);
            GX_WRITE_BP_REG(0xAE0DB000);
            GX_WRITE_BP_REG(0xB20DD400);
            GX_WRITE_BP_REG(0xAF0DB800);
            GX_WRITE_BP_REG(0xB30DDC00);
            break;
        case 1:
            GX_WRITE_BP_REG(0x8C0D8000);
            GX_WRITE_BP_REG(0x900DC000);
            GX_WRITE_BP_REG(0x8D0D8800);
            GX_WRITE_BP_REG(0x910DC800);
            GX_WRITE_BP_REG(0x8E0D9000);
            GX_WRITE_BP_REG(0x920DD000);
            GX_WRITE_BP_REG(0x8F0D9800);
            GX_WRITE_BP_REG(0x930DD800);
            GX_WRITE_BP_REG(0xAC0DA000);
            GX_WRITE_BP_REG(0xB00DE000);
            GX_WRITE_BP_REG(0xAD0DA800);
            GX_WRITE_BP_REG(0xB10DE800);
            GX_WRITE_BP_REG(0xAE0DB000);
            GX_WRITE_BP_REG(0xB20DF000);
            GX_WRITE_BP_REG(0xAF0DB800);
            GX_WRITE_BP_REG(0xB30DF800);
            break;
        case 0:
        default:
            GX_WRITE_BP_REG(0x8C0D8000);
            GX_WRITE_BP_REG(0x900DC000);
            GX_WRITE_BP_REG(0x8D0D8400);
            GX_WRITE_BP_REG(0x910DC400);
            GX_WRITE_BP_REG(0x8E0D8800);
            GX_WRITE_BP_REG(0x920DC800);
            GX_WRITE_BP_REG(0x8F0D8C00);
            GX_WRITE_BP_REG(0x930DCC00);
            GX_WRITE_BP_REG(0xAC0D9000);
            GX_WRITE_BP_REG(0xB00DD000);
            GX_WRITE_BP_REG(0xAD0D9400);
            GX_WRITE_BP_REG(0xB10DD400);
            GX_WRITE_BP_REG(0xAE0D9800);
            GX_WRITE_BP_REG(0xB20DD800);
            GX_WRITE_BP_REG(0xAF0D9C00);
            GX_WRITE_BP_REG(0xB30DDC00);
            break;
    }
}

#pragma pop

void fn_8005E4A4(s32 tevStage, s32 indStage, s32 format, s32 biasSel, s32 mtxSel, s32 wrapS, s32 wrapT, u8 addPrev,
                 u8 utcLod, s32 alphaSel) {
    u32 reg = 0;

    SET_REG_FIELD(reg, 2, 0, indStage);
    SET_REG_FIELD(reg, 2, 2, format);
    SET_REG_FIELD(reg, 3, 4, biasSel);
    SET_REG_FIELD(reg, 2, 7, alphaSel);
    SET_REG_FIELD(reg, 4, 9, mtxSel);
    SET_REG_FIELD(reg, 3, 13, wrapS);
    SET_REG_FIELD(reg, 3, 16, wrapT);
    SET_REG_FIELD(reg, 1, 19, utcLod);
    SET_REG_FIELD(reg, 1, 20, addPrev);
    SET_REG_FIELD(reg, 8, 24, tevStage + 0x10);
    GX_WRITE_BP_REG(reg);
    __GXData->bpSent = 0;
}

void fn_8005E510(s32 mtxID, const f32 offset[2][3], s8 scaleExp) {
    s32 mtx[6];
    u32 reg;
    u32 id;

    switch (mtxID) {
        case 1: // GX_ITM_0
        case 2:
        case 3:
            id = mtxID - 1;
            break;
        case 5: // GX_ITM_S0
        case 6:
        case 7:
            id = mtxID - 5;
            break;
        case 9: // GX_ITM_T0
        case 10:
        case 11:
            id = mtxID - 9;
            break;
        case 4:
        case 8:
        default:
            id = 0;
            break;
    }

    scaleExp += 17;

    mtx[0] = 1024.0f * offset[0][0];
    mtx[1] = 1024.0f * offset[1][0];
    reg = 0;
    SET_REG_FIELD(reg, 11, 0, mtx[0]);
    SET_REG_FIELD(reg, 11, 11, mtx[1]);
    SET_REG_FIELD(reg, 2, 22, scaleExp & 3);
    SET_REG_FIELD(reg, 8, 24, id * 3 + 6);
    GX_WRITE_BP_REG(reg);

    mtx[2] = 1024.0f * offset[0][1];
    mtx[3] = 1024.0f * offset[1][1];
    reg = 0;
    SET_REG_FIELD(reg, 11, 0, mtx[2]);
    SET_REG_FIELD(reg, 11, 11, mtx[3]);
    SET_REG_FIELD(reg, 2, 22, (scaleExp >> 2) & 3);
    SET_REG_FIELD(reg, 8, 24, id * 3 + 7);
    GX_WRITE_BP_REG(reg);

    mtx[4] = 1024.0f * offset[0][2];
    mtx[5] = 1024.0f * offset[1][2];
    reg = 0;
    SET_REG_FIELD(reg, 11, 0, mtx[4]);
    SET_REG_FIELD(reg, 11, 11, mtx[5]);
    SET_REG_FIELD(reg, 2, 22, (scaleExp >> 4) & 3);
    SET_REG_FIELD(reg, 8, 24, id * 3 + 8);
    GX_WRITE_BP_REG(reg);

    __GXData->bpSent = 0;
}

void fn_8005E688(s32 indStage, s32 scaleS, s32 scaleT) {
    switch (indStage) {
    case 0:
        SET_REG_FIELD(__GXData->IndTexScale0, 4, 0, scaleS);
        SET_REG_FIELD(__GXData->IndTexScale0, 4, 4, scaleT);
        SET_REG_FIELD(__GXData->IndTexScale0, 8, 24, 0x25);
        GX_WRITE_BP_REG(__GXData->IndTexScale0);
        break;
    case 1:
        SET_REG_FIELD(__GXData->IndTexScale0, 4, 8, scaleS);
        SET_REG_FIELD(__GXData->IndTexScale0, 4, 12, scaleT);
        SET_REG_FIELD(__GXData->IndTexScale0, 8, 24, 0x25);
        GX_WRITE_BP_REG(__GXData->IndTexScale0);
        break;
    case 2:
        SET_REG_FIELD(__GXData->IndTexScale1, 4, 0, scaleS);
        SET_REG_FIELD(__GXData->IndTexScale1, 4, 4, scaleT);
        SET_REG_FIELD(__GXData->IndTexScale1, 8, 24, 0x26);
        GX_WRITE_BP_REG(__GXData->IndTexScale1);
        break;
    case 3:
        SET_REG_FIELD(__GXData->IndTexScale1, 4, 8, scaleS);
        SET_REG_FIELD(__GXData->IndTexScale1, 4, 12, scaleT);
        SET_REG_FIELD(__GXData->IndTexScale1, 8, 24, 0x26);
        GX_WRITE_BP_REG(__GXData->IndTexScale1);
        break;
    }
    __GXData->bpSent = 0;
}

void fn_8005E7CC(s32 indStage, s32 texCoord, s32 texMap) {
    if (texMap == 0xFF) {
        texMap = 0;
    }
    if (texCoord == 0xFF) {
        texCoord = 0;
    }

    switch (indStage) {
    case 0:
        SET_REG_FIELD(__GXData->indTexOrder, 3, 0, texMap);
        SET_REG_FIELD(__GXData->indTexOrder, 3, 3, texCoord);
        break;
    case 1:
        SET_REG_FIELD(__GXData->indTexOrder, 3, 6, texMap);
        SET_REG_FIELD(__GXData->indTexOrder, 3, 9, texCoord);
        break;
    case 2:
        SET_REG_FIELD(__GXData->indTexOrder, 3, 12, texMap);
        SET_REG_FIELD(__GXData->indTexOrder, 3, 15, texCoord);
        break;
    case 3:
        SET_REG_FIELD(__GXData->indTexOrder, 3, 18, texMap);
        SET_REG_FIELD(__GXData->indTexOrder, 3, 21, texCoord);
        break;
    }

    GX_WRITE_BP_REG(__GXData->indTexOrder);
    __GXData->dirtyState |= 3;
    __GXData->bpSent = 0;
}

void fn_8005E8B8(u8 nIndStages) {
    SET_REG_FIELD(__GXData->genMode, 3, 16, nIndStages);
    __GXData->dirtyState |= 6;
}

void fn_8005E8DC(s32 tevStage) {
    fn_8005E4A4(tevStage, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void fn_8005E924(s32 tevStage, s32 indStage, u8 signedOffset, u8 replaceMode, s32 mtxSel) {
    s32 wrap;
    s32 biasSel;

    if (replaceMode) {
        wrap = 6; // GX_ITW_0
    } else {
        wrap = 0; // GX_ITW_OFF
    }
    if (signedOffset) {
        biasSel = 7; // GX_ITB_STU
    } else {
        biasSel = 0; // GX_ITB_NONE
    }
    fn_8005E4A4(tevStage, indStage, 0, biasSel, mtxSel, wrap, wrap, 0, 0, 0);
}

void fn_8005E988(void) {

}

void __GXSetIndirectMask(u32 mask) {
    SET_REG_FIELD(__GXData->iref, 8, 0, mask);
    GX_WRITE_BP_REG(__GXData->iref);
    __GXData->bpSent = 0;
}

void __GXFlushTextureState(void) {
    GX_WRITE_BP_REG(__GXData->iref);
    __GXData->bpSent = 0;
}

void fn_8005E9E0(s32 id, s32 mode) {
    u32* ctmp;
    u32* atmp;
    u32 tevReg;

    if (id == 0) {
        ctmp = &lbl_804974B0[0][mode];
        atmp = &lbl_804974B0[2][mode];
    } else {
        ctmp = &lbl_804974B0[1][mode];
        atmp = &lbl_804974B0[3][mode];
    }

    tevReg = __GXData->tevc[id];
    tevReg = (*ctmp & ~0xFF000000) | (tevReg & 0xFF000000);
    GX_WRITE_BP_REG(tevReg);
    __GXData->tevc[id] = tevReg;

    tevReg = __GXData->teva[id];
    tevReg = (*atmp & ~0xFF00000F) | (tevReg & 0xFF00000F);
    GX_WRITE_BP_REG(tevReg);
    __GXData->teva[id] = tevReg;

    __GXData->bpSent = 0;
}

void fn_8005EA6C(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    u32 tevReg = __GXData->tevc[stage];

    SET_REG_FIELD(tevReg, 4, 12, a);
    SET_REG_FIELD(tevReg, 4, 8, b);
    SET_REG_FIELD(tevReg, 4, 4, c);
    SET_REG_FIELD(tevReg, 4, 0, d);
    GX_WRITE_BP_REG(tevReg);
    __GXData->tevc[stage] = tevReg;
    __GXData->bpSent = 0;
}

void fn_8005EAB0(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    u32 tevReg = __GXData->teva[stage];

    SET_REG_FIELD(tevReg, 3, 13, a);
    SET_REG_FIELD(tevReg, 3, 10, b);
    SET_REG_FIELD(tevReg, 3, 7, c);
    SET_REG_FIELD(tevReg, 3, 4, d);
    GX_WRITE_BP_REG(tevReg);
    __GXData->teva[stage] = tevReg;
    __GXData->bpSent = 0;
}

void fn_8005EAF4(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg) {
    u32 tevReg = __GXData->tevc[stage];

    SET_REG_FIELD(tevReg, 1, 18, op);
    if (op <= 1) {
        SET_REG_FIELD(tevReg, 2, 20, scale);
        SET_REG_FIELD(tevReg, 2, 16, bias);
    } else {
        tevReg = (tevReg & ~0x300000) | ((op << 19) & 0x300000);
        SET_REG_FIELD(tevReg, 2, 16, 3);
    }
    SET_REG_FIELD(tevReg, 1, 19, clamp);
    SET_REG_FIELD(tevReg, 2, 22, outReg);

    GX_WRITE_BP_REG(tevReg);
    __GXData->tevc[stage] = tevReg;
    __GXData->bpSent = 0;
}

void fn_8005EB5C(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg) {
    u32 tevReg = __GXData->teva[stage];

    SET_REG_FIELD(tevReg, 1, 18, op);
    if (op <= 1) {
        SET_REG_FIELD(tevReg, 2, 20, scale);
        SET_REG_FIELD(tevReg, 2, 16, bias);
    } else {
        tevReg = (tevReg & ~0x300000) | ((op << 19) & 0x300000);
        SET_REG_FIELD(tevReg, 2, 16, 3);
    }
    SET_REG_FIELD(tevReg, 1, 19, clamp);
    SET_REG_FIELD(tevReg, 2, 22, outReg);

    GX_WRITE_BP_REG(tevReg);
    __GXData->teva[stage] = tevReg;
    __GXData->bpSent = 0;
}

void fn_8005EBC4(s32 id, GXColor color) {
    u32 regRA;
    u32 regBG;

    regRA = 0;
    SET_REG_FIELD(regRA, 11, 0, color.r);
    SET_REG_FIELD(regRA, 11, 12, color.a);
    SET_REG_FIELD(regRA, 8, 24, id * 2 + 0xE0);

    regBG = 0;
    SET_REG_FIELD(regBG, 11, 0, color.b);
    SET_REG_FIELD(regBG, 11, 12, color.g);
    SET_REG_FIELD(regBG, 8, 24, id * 2 + 0xE1);

    GX_WRITE_BP_REG(regRA);
    GX_WRITE_BP_REG(regBG);
    GX_WRITE_BP_REG(regBG);
    GX_WRITE_BP_REG(regBG);
    __GXData->bpSent = 0;
}

void fn_8005EC40(s32 id, GXColorS10 color) {
    u32 regRA;
    u32 regBG;

    regRA = 0;
    SET_REG_FIELD(regRA, 11, 0, color.r);
    SET_REG_FIELD(regRA, 11, 12, color.a);
    SET_REG_FIELD(regRA, 8, 24, id * 2 + 0xE0);

    regBG = 0;
    SET_REG_FIELD(regBG, 11, 0, color.b);
    SET_REG_FIELD(regBG, 11, 12, color.g);
    SET_REG_FIELD(regBG, 8, 24, id * 2 + 0xE1);

    GX_WRITE_BP_REG(regRA);
    GX_WRITE_BP_REG(regBG);
    GX_WRITE_BP_REG(regBG);
    GX_WRITE_BP_REG(regBG);
    __GXData->bpSent = 0;
}

void fn_8005ECBC(s32 id, GXColor color) {
    u32 regRA;
    u32 regBG;

    regRA = 0;
    regBG = 0;
    SET_REG_FIELD(regRA, 8, 0, color.r);
    SET_REG_FIELD(regRA, 8, 12, color.a);
    SET_REG_FIELD(regBG, 8, 0, color.b);
    SET_REG_FIELD(regBG, 8, 12, color.g);
    SET_REG_FIELD(regRA, 4, 20, 8);
    SET_REG_FIELD(regBG, 4, 20, 8);
    SET_REG_FIELD(regRA, 8, 24, id * 2 + 0xE0);
    SET_REG_FIELD(regBG, 8, 24, id * 2 + 0xE1);
    GX_WRITE_BP_REG(regRA);
    GX_WRITE_BP_REG(regBG);
    __GXData->bpSent = 0;
}

void fn_8005ED30(s32 stage, s32 sel) {
    u32* Kreg = &__GXData->tevKsel[stage >> 1];

    if (stage & 1) {
        SET_REG_FIELD(*Kreg, 5, 14, sel);
    } else {
        SET_REG_FIELD(*Kreg, 5, 4, sel);
    }
    GX_WRITE_BP_REG(*Kreg);
    __GXData->bpSent = 0;
}

void fn_8005ED8C(s32 stage, s32 sel) {
    u32* Kreg = (u32*)((u8*)__GXData + ((stage >> 1) * 4 + 0x1B0));

    if (stage & 1) {
        SET_REG_FIELD(*Kreg, 5, 19, sel);
    } else {
        SET_REG_FIELD(*Kreg, 5, 9, sel);
    }
    GX_WRITE_BP_REG(*Kreg);
    __GXData->bpSent = 0;
}

void fn_8005EDE8(s32 stage, s32 rasSel, s32 texSel) {
    u32* pTevReg = &__GXData->teva[stage];

    SET_REG_FIELD(*pTevReg, 2, 0, rasSel);
    SET_REG_FIELD(*pTevReg, 2, 2, texSel);
    GX_WRITE_BP_REG(*pTevReg);
    __GXData->bpSent = 0;
}

void fn_8005EE30(s32 table, s32 red, s32 green, s32 blue, s32 alpha) {
    u32* Kreg;

    Kreg = &__GXData->tevKsel[table * 2];
    SET_REG_FIELD(*Kreg, 2, 0, red);
    SET_REG_FIELD(*Kreg, 2, 2, green);
    GX_WRITE_BP_REG(*Kreg);

    Kreg = &__GXData->tevKsel[table * 2 + 1];
    SET_REG_FIELD(*Kreg, 2, 0, blue);
    SET_REG_FIELD(*Kreg, 2, 2, alpha);
    GX_WRITE_BP_REG(*Kreg);

    __GXData->bpSent = 0;
}

void fn_8005EEB0(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1) {
    GXData* gx = __GXData;
    u32 reg;

    reg = 0xF3000000;
    reg = (reg & ~0x000000FF) | ref0;
    reg = (reg & ~0x0000FF00) | (ref1 << 8);
    reg = (reg & ~0x00070000) | ((comp0 << 16) & 0x00070000);
    reg = (reg & ~0x00380000) | ((comp1 << 19) & 0x00380000);
    reg = (reg & ~0x00C00000) | ((op << 22) & 0x00C00000);
    GX_WRITE_BP_REG(reg);
    gx->bpSent = 0;
}

void fn_8005EEF4(s32 op, s32 fmt, u32 bias) {
    GXData* gx;
    u32 type;
    u32 zenv1;
    u32 zenv0;

    zenv0 = 0;
    SET_REG_FIELD(zenv0, 24, 0, bias);
    SET_REG_FIELD(zenv0, 8, 24, 0xF4);

    zenv1 = 0;
    switch (fmt) {
    case GX_TF_Z8:
        type = 0;
        break;
    case GX_TF_Z16:
        type = 1;
        break;
    case GX_TF_Z24X8:
        type = 2;
        break;
    default:
        type = 2;
        break;
    }
    SET_REG_FIELD(zenv1, 2, 0, type);
    SET_REG_FIELD(zenv1, 2, 2, op);
    SET_REG_FIELD(zenv1, 8, 24, 0xF5);

    gx = __GXData;
    GX_WRITE_BP_REG(zenv0);
    GX_WRITE_BP_REG(zenv1);
    gx->bpSent = 0;
}

void fn_8005EF80(s32 stage, s32 coord, u32 map, s32 color) {
    u32* ptref;
    u32 tmap;
    u32 tcoord;
    u32 chan;
    u32 enable;

    ptref = &__GXData->tref[stage / 2];
    __GXData->texmapId[stage] = map;

    tmap = map & ~0x100;
    if (tmap >= 8) {
        tmap = 0;
    }

    if (coord >= 8) {
        tcoord = 0;
        __GXData->tevTcEnab &= ~(1 << stage);
    } else {
        tcoord = coord;
        __GXData->tevTcEnab |= 1 << stage;
    }

    if (stage & 1) {
        SET_REG_FIELD(*ptref, 3, 12, tmap);
        SET_REG_FIELD(*ptref, 3, 15, tcoord);
        chan = color == 0xFF ? 7 : lbl_80497500[color];
        SET_REG_FIELD(*ptref, 3, 19, chan);
        enable = map != 0xFF && !(map & 0x100);
        SET_REG_FIELD(*ptref, 1, 18, enable);
    } else {
        SET_REG_FIELD(*ptref, 3, 0, tmap);
        SET_REG_FIELD(*ptref, 3, 3, tcoord);
        chan = color == 0xFF ? 7 : lbl_80497500[color];
        SET_REG_FIELD(*ptref, 3, 7, chan);
        enable = map != 0xFF && !(map & 0x100);
        SET_REG_FIELD(*ptref, 1, 6, enable);
    }

    GX_WRITE_BP_REG(*ptref);
    __GXData->bpSent = 0;
    __GXData->dirtyState |= 1;
}

void fn_8005F11C(u8 nStages) {
    SET_REG_FIELD(__GXData->genMode, 4, 10, nStages - 1);
    __GXData->dirtyState |= 4;
}

#pragma use_lmw_stmw on
void fn_8005F144(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color) {
    u32 fogclr = 0;
    u32 fog0 = 0;
    u32 fog1 = 0;
    u32 fog2 = 0;
    u32 fog3 = 0;
    f32 A;
    f32 B;
    f32 B_mant;
    f32 C;
    f32 a;
    f32 c;
    u32 B_expn;
    u32 b_m;
    u32 b_s;
    u32 a_hex;
    u32 c_hex;
    u32 fsel = type & 7;
    u32 proj = (type >> 3) & 1;

    if (proj) {
        if (farz == nearz || endz == startz) {
            a = 0.0f;
            c = 0.0f;
        } else {
            A = 1.0f / (endz - startz);
            a = A * (farz - nearz);
            c = A * (startz - nearz);
        }
    } else {
        if (farz == nearz || endz == startz) {
            A = 0.0f;
            B = 0.5f;
            C = 0.0f;
        } else {
            A = (farz * nearz) / ((farz - nearz) * (endz - startz));
            B = farz / (farz - nearz);
            C = startz / (endz - startz);
        }

        B_mant = B;
        B_expn = 0;
        while (B_mant > 1.0) {
            B_mant *= 0.5f;
            B_expn++;
        }
        while (B_mant > 0.0f && B_mant < 0.5) {
            B_mant *= 2.0f;
            B_expn--;
        }

        b_s = B_expn + 1;
        a = A / (f32)(1 << b_s);
        b_m = 8388638.0f * B_mant;
        c = C;

        SET_REG_FIELD(fog1, 24, 0, b_m);
        SET_REG_FIELD(fog2, 5, 0, b_s);
        SET_REG_FIELD(fog1, 8, 24, 0xEF);
        SET_REG_FIELD(fog2, 8, 24, 0xF0);
    }

    a_hex = *(u32*)&a;
    c_hex = *(u32*)&c;

    SET_REG_FIELD(fog0, 11, 0, a_hex >> 12);
    SET_REG_FIELD(fog0, 8, 11, a_hex >> 23);
    SET_REG_FIELD(fog0, 1, 19, a_hex >> 31);
    SET_REG_FIELD(fog0, 8, 24, 0xEE);

    SET_REG_FIELD(fog3, 11, 0, c_hex >> 12);
    SET_REG_FIELD(fog3, 8, 11, c_hex >> 23);
    SET_REG_FIELD(fog3, 1, 19, c_hex >> 31);
    SET_REG_FIELD(fog3, 1, 20, proj);
    SET_REG_FIELD(fog3, 3, 21, fsel);
    SET_REG_FIELD(fog3, 8, 24, 0xF1);

    SET_REG_FIELD(fogclr, 8, 0, color.b);
    SET_REG_FIELD(fogclr, 8, 8, color.g);
    SET_REG_FIELD(fogclr, 8, 16, color.r);
    SET_REG_FIELD(fogclr, 8, 24, 0xF2);

    GX_WRITE_BP_REG(fog0);
    GX_WRITE_BP_REG(fog1);
    GX_WRITE_BP_REG(fog2);
    GX_WRITE_BP_REG(fog3);
    GX_WRITE_BP_REG(fogclr);
    __GXData->bpSent = 0;
}
#pragma use_lmw_stmw reset
void fn_8005F368(u8 enable, u16 center, GXFogAdjTable* table) {
    u32 i;
    u32 range_adj;
    u32 range_c;

    if (enable) {
        for (i = 0; i < 10; i += 2) {
            range_adj = 0;
            SET_REG_FIELD(range_adj, 12, 0, table->r[i]);
            SET_REG_FIELD(range_adj, 12, 12, table->r[i + 1]);
            SET_REG_FIELD(range_adj, 8, 24, (i >> 1) + 0xE9);
            GX_WRITE_BP_REG(range_adj);
        }
    }
    range_c = 0;
    SET_REG_FIELD(range_c, 10, 0, center + 0x156);
    SET_REG_FIELD(range_c, 1, 10, enable);
    SET_REG_FIELD(range_c, 8, 24, 0xE8);
    GX_WRITE_BP_REG(range_c);
    __GXData->bpSent = 0;
}

void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op) {
    u32 reg = __GXData->cmode0;

    SET_REG_FIELD(reg, 1, 11, type == 3);
    SET_REG_FIELD(reg, 1, 0, type);
    SET_REG_FIELD(reg, 1, 1, type == 2);
    SET_REG_FIELD(reg, 4, 12, op);
    SET_REG_FIELD(reg, 3, 8, srcFactor);
    SET_REG_FIELD(reg, 3, 5, dstFactor);
    GX_WRITE_BP_REG(reg);
    __GXData->cmode0 = reg;
    __GXData->bpSent = 0;
}

void fn_8005F4E0(u32 updateEnable) {
    u32 reg = __GXData->cmode0;

    SET_REG_FIELD(reg, 1, 3, updateEnable);
    GX_WRITE_BP_REG(reg);
    __GXData->cmode0 = reg;
    __GXData->bpSent = 0;
}

void fn_8005F50C(u8 updateEnable) {
    u32 reg = __GXData->cmode0;

    reg = (reg & ~0x10) | ((updateEnable << 4) & 0x10);
    GX_WRITE_BP_REG(reg);
    __GXData->cmode0 = reg;
    __GXData->bpSent = 0;
}

void fn_8005F538(u32 compareEnable, s32 func, u32 updateEnable) {
    u32 reg = __GXData->zmode;

    SET_REG_FIELD(reg, 1, 0, compareEnable);
    SET_REG_FIELD(reg, 3, 1, func);
    SET_REG_FIELD(reg, 1, 4, updateEnable);
    GX_WRITE_BP_REG(reg);
    __GXData->zmode = reg;
    __GXData->bpSent = 0;
}

void fn_8005F56C(u8 beforeTex) {
    SET_REG_FIELD(__GXData->bpMask, 1, 6, beforeTex);
    GX_WRITE_BP_REG(__GXData->bpMask);
    __GXData->bpSent = 0;
}

void fn_8005F5A0(s32 pixFmt, s32 zFmt) {
    u32 oldPeCtrl = __GXData->bpMask;
    u8 aa;

    SET_REG_FIELD(__GXData->bpMask, 3, 0, lbl_80497528[pixFmt]);
    SET_REG_FIELD(__GXData->bpMask, 3, 3, zFmt);

    if (oldPeCtrl != __GXData->bpMask) {
        GX_WRITE_BP_REG(__GXData->bpMask);
        if (pixFmt == 2) {
            aa = 1;
        } else {
            aa = 0;
        }
        SET_REG_FIELD(__GXData->genMode, 1, 9, aa);
        __GXData->dirtyState |= 4;
    }

    if (lbl_80497528[pixFmt] == 4) {
        SET_REG_FIELD(__GXData->cmode1, 2, 9, pixFmt - 4);
        SET_REG_FIELD(__GXData->cmode1, 8, 24, 0x42);
        GX_WRITE_BP_REG(__GXData->cmode1);
    }
    __GXData->bpSent = 0;
}

void fn_8005F674(u8 dither) {
    u32 reg = __GXData->cmode0;

    SET_REG_FIELD(reg, 1, 2, dither);
    GX_WRITE_BP_REG(reg);
    __GXData->cmode0 = reg;
    __GXData->bpSent = 0;
}

void fn_8005F6A0(u8 enable, u8 alpha) {
    u32 reg = __GXData->cmode1;

    SET_REG_FIELD(reg, 8, 0, alpha);
    SET_REG_FIELD(reg, 1, 8, enable);
    GX_WRITE_BP_REG(reg);
    __GXData->cmode1 = reg;
    __GXData->bpSent = 0;
}

void fn_8005F6DC(u32 oddMask, u8 evenMask) {
    u32 reg = 0;

    SET_REG_FIELD(reg, 1, 0, evenMask);
    SET_REG_FIELD(reg, 1, 1, oddMask);
    SET_REG_FIELD(reg, 8, 24, 0x44);
    GX_WRITE_BP_REG(reg);
    __GXData->bpSent = 0;
}

/* GXDraw.c static data: the vertex state saved around each shape, and the shapes' tables */
typedef struct GXDrawVertState {
    /* 0x00 */ GXVtxDescList vcd[27];
    /* 0xD8 */ GXVtxAttrFmtList vat[27];
} GXDrawVertState;

typedef struct GXDrawTables {
    /* 0x000 */ u8 unk_0x000[0x240];
    /* 0x240 */ f32 odata[12][3]; /* icosahedron vertices */
    /* 0x2D0 */ u8 ondex[20][3];  /* icosahedron faces */
} GXDrawTables;

extern GXDrawVertState lbl_804B6410;
extern GXDrawTables lbl_80497548;

extern void fn_8005A464(s32 attr, s32 type);                              /* GXSetVtxDesc */
extern void fn_8005A6D0(GXVtxDescList* attrPtr);                          /* GXSetVtxDescv */
extern void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac); /* GXSetVtxAttrFmt */
extern void fn_8005B010(s32 fmt, GXVtxAttrFmtList* list);                 /* GXSetVtxAttrFmtv */
extern void fn_8005F78C(u8 depth, f32* v0, f32* v1, f32* v2);

static inline void GetVertState(void) {
    fn_8005ACEC(lbl_804B6410.vcd);
    fn_8005B5AC(3, lbl_804B6410.vat);
}

static inline void RestoreVertState(void) {
    fn_8005A6D0(lbl_804B6410.vcd);
    fn_8005B010(3, lbl_804B6410.vat);
}

static inline void SubdivideFace(u8 i, u8 depth) {
    fn_8005F78C(depth, lbl_80497548.odata[lbl_80497548.ondex[i][0]], lbl_80497548.odata[lbl_80497548.ondex[i][1]],
                lbl_80497548.odata[lbl_80497548.ondex[i][2]]);
}

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXNormal3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void normalize(f32* v) {
    f32 d = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);

    v[0] /= d;
    v[1] /= d;
    v[2] /= d;
}

void fn_8005F714(u8 fieldMode, u8 halfAspectRatio) {
    SET_REG_FIELD(__GXData->lpSize, 1, 22, halfAspectRatio);
    GX_WRITE_BP_REG(__GXData->lpSize);
    __GXFlushTextureState();
    GX_WRITE_BP_REG(0x68000000 | fieldMode);
    __GXFlushTextureState();
}

void fn_8005F78C(u8 depth, f32* v0, f32* v1, f32* v2) {
    f32 v01[3];
    f32 v12[3];
    f32 v20[3];
    u32 i;

    if (depth == 0) {
        fn_8005C24C(0x90, 3, 3);
        GXPosition3f32(v0[0], v0[1], v0[2]);
        GXNormal3f32(v0[0], v0[1], v0[2]);
        GXPosition3f32(v1[0], v1[1], v1[2]);
        GXNormal3f32(v1[0], v1[1], v1[2]);
        GXPosition3f32(v2[0], v2[1], v2[2]);
        GXNormal3f32(v2[0], v2[1], v2[2]);
        return;
    }

    for (i = 0; i < 3; i++) {
        v01[i] = v0[i] + v1[i];
        v12[i] = v1[i] + v2[i];
        v20[i] = v2[i] + v0[i];
    }

    normalize(v01);
    normalize(v12);
    normalize(v20);

    fn_8005F78C(depth - 1, v0, v01, v20);
    fn_8005F78C(depth - 1, v1, v12, v01);
    fn_8005F78C(depth - 1, v2, v20, v12);
    fn_8005F78C(depth - 1, v01, v12, v20);
}

void fn_8005FB40(u8 depth) {
    s32 i;

    GetVertState();
    fn_8005AD7C();
    fn_8005A464(9, 1);
    fn_8005A464(10, 1);
    fn_8005ADB4(3, 9, 1, 4, 0);
    fn_8005ADB4(3, 10, 0, 4, 0);
    for (i = 19; i >= 0; i--) {
        SubdivideFace(i, depth);
    }
    RestoreVertState();
}

void fn_8005FC54(void* list, u32 size) {
    if (__GXData->dirtyState != 0) {
        fn_8005C1CC();
    }
    if (*(u32*)__GXData == 0) {
        fn_8005C31C();
    }
    GXWGFifo.u8 = 0x40;
    GXWGFifo.u32 = (u32)list;
    GXWGFifo.u32 = size;
}

void fn_8005FCC4(f32 mtx[4][4], s32 type) {
    __GXData->projType = type;
    __GXData->projMtx[0] = mtx[0][0];
    __GXData->projMtx[2] = mtx[1][1];
    __GXData->projMtx[4] = mtx[2][2];
    __GXData->projMtx[5] = mtx[2][3];
    if (type == 1) {
        __GXData->projMtx[1] = mtx[0][3];
        __GXData->projMtx[3] = mtx[1][3];
    } else {
        __GXData->projMtx[1] = mtx[0][2];
        __GXData->projMtx[3] = mtx[1][2];
    }

    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x61020;
    GXWGFifo.f32 = __GXData->projMtx[0];
    GXWGFifo.f32 = __GXData->projMtx[1];
    GXWGFifo.f32 = __GXData->projMtx[2];
    GXWGFifo.f32 = __GXData->projMtx[3];
    GXWGFifo.f32 = __GXData->projMtx[4];
    GXWGFifo.f32 = __GXData->projMtx[5];
    GXWGFifo.u32 = __GXData->projType;
    __GXData->bpSent = 1;
}

f32 fn_8005FD68(f32 *arg0) {
    extern f32 lbl_8053B400;
    s32 var_r0;

    if (lbl_8053B400 == *arg0) {
        var_r0 = 0;
    } else {
        var_r0 = 1;
    }
    M2C_FIELD(__GXData, s32 *, 0x4D8) = var_r0;
    *(s8 *)0xCC008000 = 0x10;
    *(s8 *)0xCC008000 = 0x61020;
    *(s8 *)0xCC008000 = (s32) M2C_FIELD(__GXData, s32 *, 0x4D8);
    M2C_FIELD(__GXData, s16 *, 2) = 1;
    return M2C_ERROR(/* psq_l unimplemented */);
}

void fn_8005FDF4(const f32* mtx, u32 id) {
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = (id * 4) | 0xB0000;
    WriteMTXPS4x3(mtx);
}

void fn_8005FE44(const f32* mtx, u32 id) {
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = (id * 3 + 0x400) | 0x80000;
    WriteMTXPS3x3from3x4(mtx);
}

void fn_8005FE94(u32 id) {
    SET_REG_FIELD(__GXData->matIdxA, 6, 0, id);
    fn_800601E8(0);
}

void fn_8005FEC8(const f32* mtx, u32 id, s32 type) {
    u32 addr;
    u32 count;

    if (id >= 0x40) {
        addr = (id - 0x40) * 4 + 0x500;
    } else {
        addr = id * 4;
    }
    count = (type == 1) ? 8 : 12;

    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = addr | ((count - 1) << 16);
    if (type == 0) {
        WriteMTXPS4x3(mtx);
    } else {
        WriteMTXPS4x2(mtx);
    }
}

#pragma fp_contract off
void fn_8005FF7C(void) {
    f32 sx;
    f32 sy;
    f32 sz;
    f32 ox;
    f32 oy;
    f32 oz;
    f32 zmin;
    f32 zmax;

    sx = __GXData->vpWd * 0.5f;
    sy = -__GXData->vpHt * 0.5f;
    ox = 342.0f + (__GXData->vpLeft + __GXData->vpWd * 0.5f);
    oy = 342.0f + (__GXData->vpTop + __GXData->vpHt * 0.5f);
    zmin = __GXData->vpNearz * __GXData->zScale;
    zmax = __GXData->vpFarz * __GXData->zScale;
    sz = zmax - zmin;
    oz = zmax + __GXData->zOffset;

    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x5101A;
    GXWGFifo.f32 = sx;
    GXWGFifo.f32 = sy;
    GXWGFifo.f32 = sz;
    GXWGFifo.f32 = ox;
    GXWGFifo.f32 = oy;
    GXWGFifo.f32 = oz;
}
#pragma fp_contract reset
#pragma fp_contract off
void fn_8006000C(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz) {
    __GXData->vpLeft = left;
    __GXData->vpTop = top;
    __GXData->vpWd = wd;
    __GXData->vpHt = ht;
    __GXData->vpNearz = nearz;
    __GXData->vpFarz = farz;
    fn_8005FF7C();
    __GXData->bpSent = 1;
}

#pragma fp_contract off
void fn_80060054(f32 scale, f32 offset) {
    f32 zOffset;
    f32 zScale;
    f32 zmin;
    f32 zmax;

    zOffset = 16777215.0f * offset;
    zScale = 1.0f + 16777215.0f * scale;
    __GXData->zOffset = zOffset;
    __GXData->zScale = zScale;
    zmax = __GXData->vpFarz * zScale;
    zmin = __GXData->vpNearz * zScale;

    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x101C;
    GXWGFifo.f32 = zmax - zmin;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x101F;
    GXWGFifo.f32 = zOffset + zmax;
    __GXData->bpSent = 1;
}
#pragma fp_contract off
void fn_800600C0(u32 left, u32 top, u32 wd, u32 ht) {
    u32 tp;
    u32 lf;
    u32 bm;
    u32 rt;

    tp = top + 342;
    lf = left + 342;
    bm = tp + ht - 1;
    rt = lf + wd - 1;

    SET_REG_FIELD(__GXData->suScis0, 11, 0, tp);
    SET_REG_FIELD(__GXData->suScis0, 11, 12, lf);
    SET_REG_FIELD(__GXData->suScis1, 11, 0, bm);
    SET_REG_FIELD(__GXData->suScis1, 11, 12, rt);
    GX_WRITE_BP_REG(__GXData->suScis0);
    GX_WRITE_BP_REG(__GXData->suScis1);
    __GXData->bpSent = 0;
}
void fn_80060138(u32* left, u32* top, u32* width, u32* height) {
    u32 scis0 = __GXData->suScis0;
    u32 scis1 = __GXData->suScis1;
    u32 lf = GET_REG_FIELD(scis0, 11, 12);
    u32 tp = GET_REG_FIELD(scis0, 11, 0);

    *left = lf - 342;
    *top = tp - 342;
    *width = GET_REG_FIELD(scis1, 11, 12) - lf + 1;
    *height = GET_REG_FIELD(scis1, 11, 0) - tp + 1;
}

void fn_80060180(s32 xOffset, s32 yOffset) {
    u32 reg = 0;

    reg = (reg & ~0x3FF) | (((u32)(xOffset + 342) >> 1) & 0x3FF);
    reg = (reg & ~0xFFC00) | ((((u32)(yOffset + 342) >> 1) << 10) & 0xFFC00);
    SET_REG_FIELD(reg, 8, 24, 0x59);
    GX_WRITE_BP_REG(reg);
    __GXData->bpSent = 0;
}

void fn_800601C0(s32 mode) {
    GX_WRITE_XF_REG(5, mode);
    __GXData->bpSent = 1;
}

void fn_800601E8(s32 matIdxAttr) {
    if (matIdxAttr < 5) {
        GX_WRITE_CP_REG(0x30, __GXData->matIdxA);
        GX_WRITE_XF_REG(0x18, __GXData->matIdxA);
    } else {
        GX_WRITE_CP_REG(0x40, __GXData->matIdxB);
        GX_WRITE_XF_REG(0x19, __GXData->matIdxB);
    }
    __GXData->bpSent = 1;
}

void fn_80060AB4(void) {
    GX_SET_CP_REG(2, 4);
}

void fn_80060AC4(u32* xfWaitIn, u32* xfWaitOut, u32* rasBusy, u32* clocks) {
    *rasBusy = __GXReadCPCounterU32(32, 33);
    *clocks = __GXReadCPCounterU32(34, 35);
    *xfWaitIn = __GXReadCPCounterU32(36, 37);
    *xfWaitOut = __GXReadCPCounterU32(38, 39);
}

void TRKNubMainLoop(void) {
    TRKEvent event;
    BOOL isShutdownRequested = FALSE;
    BOOL isNewInput = FALSE;

    while (!isShutdownRequested) {
        if (TRKGetNextEvent(&event)) {
            isNewInput = FALSE;

            switch (event.eventType) {
            case NUBEVENT_Null:
                break;
            case NUBEVENT_Request:
                TRKDispatchMessage(TRKGetBuffer(event.msgBufID));
                break;
            case NUBEVENT_Shutdown:
                isShutdownRequested = TRUE;
                break;
            case NUBEVENT_Breakpoint:
            case NUBEVENT_Exception:
                TRKTargetInterrupt(&event);
                break;
            case NUBEVENT_Support:
                TRKTargetSupportRequest();
                break;
            }

            TRKDestructEvent(&event);
        } else if (!isNewInput || *gTRKInputPendingPtr[0] != 0) {
            isNewInput = TRUE;
            TRKGetInput();
        } else {
            if (!TRKTargetStopped()) {
                TRKTargetContinue();
            }
            isNewInput = FALSE;
        }
    }
}

void TRKDestructEvent(TRKEvent* event) {
    fn_800616F4(event->msgBufID);
}

void fn_80060CA4(TRKEvent* event, s32 eventType) {
    event->eventType = eventType;
    event->eventID = 0;
    event->msgBufID = -1;
}

s32 fn_80060CBC(TRKEvent* event) {
    s32 nextEventID;
    s32 ret;

    ret = 0;
    fn_80063508(&lbl_804B6698);
    if (lbl_804B6698.count == 2) {
        ret = 0x100;
    } else {
        nextEventID = (lbl_804B6698.first + lbl_804B6698.count) % 2;
        fn_80003488(&lbl_804B6698.events[nextEventID], event, sizeof(TRKEvent));
        lbl_804B6698.events[nextEventID].eventID = lbl_804B6698.eventID;
        lbl_804B6698.eventID++;
        if (lbl_804B6698.eventID < 0x100) {
            lbl_804B6698.eventID = 0x100;
        }
        lbl_804B6698.count++;
    }
    fn_80063500(&lbl_804B6698);
    return ret;
}

BOOL TRKGetNextEvent(TRKEvent* event) {
    BOOL ret = FALSE;

    fn_80063508(&lbl_804B6698);
    if (lbl_804B6698.count > 0) {
        fn_80003488(event, &lbl_804B6698.events[lbl_804B6698.first], sizeof(TRKEvent));
        lbl_804B6698.count--;
        lbl_804B6698.first++;
        if (lbl_804B6698.first == 2) {
            lbl_804B6698.first = 0;
        }
        ret = TRUE;
    }
    fn_80063500(&lbl_804B6698);
    return ret;
}

s32 TRKInitializeEventQueue(void) {
    fn_80063510(&lbl_804B6698);
    fn_80063508(&lbl_804B6698);
    lbl_804B6698.count = 0;
    lbl_804B6698.first = 0;
    lbl_804B6698.eventID = 0x100;
    fn_80063500(&lbl_804B6698);
    return 0;
}

static char lbl_804B2650[0x100];
void TRK_board_display(char* str);
void TRKNubWelcome(void) {
    TRK_board_display(lbl_804B2650);
}

s32 TRKTerminateNub(void) {
    fn_800618C0();
    return 0;
}

s32 TRKInitializeNub(void) {
    s32 result;
    s32 uartResult;

    result = TRKInitializeEndian();
    MWTRACE(1, "Initialize NUB\n");

    if (result == 0) {
        usr_put_initialize();
    }
    if (result == 0) {
        result = TRKInitializeEventQueue();
    }
    if (result == 0) {
        result = TRKInitializeMessageBuffers();
    }
    if (result == 0) {
        result = TRKInitializeDispatcher();
    }
    InitializeProgramEndTrap();
    if (result == 0) {
        result = TRKInitializeSerialHandler();
    }
    if (result == 0) {
        result = TRKInitializeTarget();
    }
    if (result == 0) {
        uartResult = TRKInitializeIntDrivenUART(57600, 1, 0, gTRKInputPendingPtr);
        TRKTargetSetInputPendingPtr((void*)gTRKInputPendingPtr[0]);
        if (uartResult != 0) {
            result = uartResult;
        }
    }
    return result;
}

s32 fn_80061040(TRKBuffer* buffer) {
    s32 result = fn_80065DC8(buffer->data, buffer->length);

    MWTRACE(1, "MessageSend : cc_write returned %ld\n", result);
    return 0;
}

#pragma use_lmw_stmw on
s32 fn_80061084(TRKBuffer* buffer, u32* data, s32 count) {
    s32 error;
    s32 i;

    for (i = 0, error = 0; error == 0 && i < count; i++) {
        error = TRKReadBuffer1_ui32(buffer, &data[i]);
    }
    return error;
}

s32 fn_80061174(TRKBuffer* buffer, u8* data, s32 count) {
    s32 error;
    s32 i;

    for (i = 0, error = 0; error == 0 && i < count; i++) {
        error = TRKReadBuffer1_ui8(buffer, &data[i]);
    }
    return error;
}

s32 fn_8006120C(TRKBuffer* buffer, u64* data) {
    s32 error;
    u8* bigEndianData;
    u8* byteData;
    u8 swapBuffer[sizeof(u64)];

    if (gTRKBigEndian[0]) {
        bigEndianData = (u8*)data;
    } else {
        bigEndianData = swapBuffer;
    }

    error = TRKReadBuffer(buffer, bigEndianData, sizeof(u64));

    if (!gTRKBigEndian[0] && error == 0) {
        byteData = (u8*)data;
        byteData[0] = bigEndianData[7];
        byteData[1] = bigEndianData[6];
        byteData[2] = bigEndianData[5];
        byteData[3] = bigEndianData[4];
        byteData[4] = bigEndianData[3];
        byteData[5] = bigEndianData[2];
        byteData[6] = bigEndianData[1];
        byteData[7] = bigEndianData[0];
    }
    return error;
}

s32 fn_800612F4(TRKBuffer* buffer, const u32* data, s32 count) {
    s32 error;
    s32 i;

    for (i = 0, error = 0; error == 0 && i < count; i++) {
        error = TRKAppendBuffer1_ui32(buffer, data[i]);
    }
    return error;
}

s32 fn_800613F0(TRKBuffer* buffer, const void* data, s32 length) {
    const u8* bytes = data;
    s32 error;
    s32 i;

    for (i = 0, error = 0; error == 0 && i < length; i++) {
        error = TRKAppendBuffer1_ui8(buffer, bytes[i]);
    }
    return error;
}

s32 fn_80061458(TRKBuffer* buffer, u64 data) {
    u8* bigEndianData;
    u8* byteData;
    u8 swapBuffer[sizeof(data)];

    if (gTRKBigEndian[0]) {
        bigEndianData = (u8*)&data;
    } else {
        byteData = (u8*)&data;
        bigEndianData = swapBuffer;
        bigEndianData[0] = byteData[7];
        bigEndianData[1] = byteData[6];
        bigEndianData[2] = byteData[5];
        bigEndianData[3] = byteData[4];
        bigEndianData[4] = byteData[3];
        bigEndianData[5] = byteData[2];
        bigEndianData[6] = byteData[1];
        bigEndianData[7] = byteData[0];
    }

    return TRKAppendBuffer(buffer, bigEndianData, sizeof(data));
}

s32 fn_80061554(TRKBuffer* buffer, void* data, u32 length) {
    s32 error = 0;
    u32 bytesLeft;

    if (length == 0) {
        return 0;
    }

    bytesLeft = buffer->length - buffer->position;
    if (length > bytesLeft) {
        error = DSERR_MessageBufferReadError;
        length = bytesLeft;
    }

    fn_80003488(data, &buffer->data[buffer->position], length);
    buffer->position += length;
    return error;
}

s32 fn_800615E0(TRKBuffer* buffer, const void* data, u32 length) {
    s32 error = 0;
    u32 bytesLeft;

    if (length == 0) {
        return 0;
    }

    bytesLeft = sizeof(buffer->data) - buffer->position;
    if (bytesLeft < length) {
        error = 0x301;
        length = bytesLeft;
    }

    if (length == 1) {
        buffer->data[buffer->position] = *(const u8*)data;
    } else {
        fn_80003488(&buffer->data[buffer->position], data, length);
    }

    buffer->position += length;
    buffer->length = buffer->position;
    return error;
}

s32 fn_80061684(TRKBuffer* buffer, u32 position) {
    s32 error = 0;

    if (position > sizeof(buffer->data)) {
        error = 0x301;
    } else {
        buffer->position = position;
        if (position > buffer->length) {
            buffer->length = position;
        }
    }
    return error;
}

// Body of fn_800616B4 (TRKResetBuffer), which fn_80061784 inlines but the message handlers call
static inline void TRKResetBufferInline(TRKBuffer* buffer, BOOL keepData) {
    buffer->length = 0;
    buffer->position = 0;

    if (!keepData) {
        fn_80003458(buffer->data, 0, sizeof(buffer->data));
    }
}

// auto_inline is still off here (OSSetGbsMode's region), as msghndlr.c, a separate file, calls this
void fn_800616B4(TRKBuffer* buffer, BOOL keepData) {
    TRKResetBufferInline(buffer, keepData);
}

void fn_800616F4(s32 bufferId) {
    TRKBuffer* buffer;

    if (bufferId != -1 && bufferId >= 0 && bufferId < TRK_NUM_BUFFERS) {
        buffer = &lbl_804B66C8[bufferId];
        fn_80063508(buffer);
        buffer->isInUse = FALSE;
        fn_80063500(buffer);
    }
}

#pragma auto_inline on
TRKBuffer* TRKGetBuffer(s32 bufferId) {
    TRKBuffer* buffer = NULL;

    if (bufferId >= 0 && bufferId < TRK_NUM_BUFFERS) {
        buffer = &lbl_804B66C8[bufferId];
    }
    return buffer;
}
#pragma auto_inline reset

#pragma use_lmw_stmw on
s32 fn_80061784(s32* bufferId, TRKBuffer** outBuffer) {
    TRKBuffer* buffer;
    s32 error = DSERR_NoMessageBufferAvailable;
    s32 i;

    *outBuffer = NULL;

    for (i = 0; i < TRK_NUM_BUFFERS; i++) {
        buffer = TRKGetBuffer(i);
        fn_80063508(buffer);
        if (!buffer->isInUse) {
            TRKResetBufferInline(buffer, TRUE);
            buffer->isInUse = TRUE;
            error = 0;
            *outBuffer = buffer;
            *bufferId = i;
            i = TRK_NUM_BUFFERS;
        }
        fn_80063500(buffer);
    }

    if (error == DSERR_NoMessageBufferAvailable) {
        fn_80061B7C(lbl_8045D4A8);
    }
    return error;
}

s32 TRKInitializeMessageBuffers(void) {
    s32 i;

    for (i = 0; i < TRK_NUM_BUFFERS; i++) {
        fn_80063510(&lbl_804B66C8[i]);
        fn_80063508(&lbl_804B66C8[i]);
        lbl_804B66C8[i].isInUse = FALSE;
        fn_80063500(&lbl_804B66C8[i]);
    }
    return 0;
}

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

s32 fn_800618C0(void) {
    return 0;
}

s32 TRKInitializeSerialHandler(void) {
    lbl_804B8078.msgBufID = -1;
    lbl_804B8078.receiveState = 0;
    lbl_804B8078.isEscape = FALSE;

    MWTRACE(1, "TRK_Packet_Header \t    %ld bytes\n", 0x40);
    MWTRACE(1, "TRK_CMD_ReadMemory     %ld bytes\n", 0x40);
    MWTRACE(1, "TRK_CMD_WriteMemory    %ld bytes\n", 0x40);
    MWTRACE(1, "TRK_CMD_Connect \t    %ld bytes\n", 0x40);
    MWTRACE(1, "TRK_CMD_ReplyAck\t    %ld bytes\n", 0x40);
    MWTRACE(1, "TRK_CMD_ReadRegisters\t%ld bytes\n", 0x40);
    return 0;
}

void fn_8006198C(s32 msgBufID) {
    TRKEvent event;

    fn_80060CA4(&event, NUBEVENT_Request);
    event.msgBufID = msgBufID;
    lbl_804B8078.msgBufID = -1;
    fn_80060CBC(&event);
}

#pragma dont_inline on
void TRKGetInput(void) {
    TRKEvent event;
    s32 msgBufID;

    msgBufID = fn_80061A3C();
    if (msgBufID != -1) {
        TRKGetBuffer(msgBufID);
        fn_80060CA4(&event, NUBEVENT_Request);
        event.msgBufID = msgBufID;
        lbl_804B8078.msgBufID = -1;
        fn_80060CBC(&event);
    }
}

s32 fn_80061A3C(void) {
    u8 payload[0x880];
    TRKPacketHeader header;
    s32 bufferId;
    TRKBuffer* buffer;
    s32 result;
    s32 payloadLength;

    if (fn_80065E40() <= 0) {
        return -1;
    }

    result = fn_80061784(&bufferId, &buffer);
    MWTRACE(4, "TestForPacket : FreeBuffer is  %ld\n", result);
    fn_80061684(buffer, 0);

    if (fn_80065E04(&header, sizeof(TRKPacketHeader)) == 0) {
        fn_800613F0(buffer, &header, sizeof(TRKPacketHeader));
        result = bufferId;
        payloadLength = header.length - sizeof(TRKPacketHeader);
        if (payloadLength > 0) {
            MWTRACE(1, "Reading payload %ld bytes\n", payloadLength);
            if (fn_80065E04(payload, header.length - sizeof(TRKPacketHeader)) == 0) {
                fn_800613F0(buffer, payload, header.length);
            } else {
                MWTRACE(8, "TestForPacket : Invalid size of packet hdr.size\n");
                fn_800616F4(result);
                result = -1;
            }
        }
    } else {
        MWTRACE(8, "TestForPacket : Invalid size of packet\n");
        fn_800616F4(result);
        result = -1;
    }

    MWTRACE(1, "TestForPacket returning %ld\n", result);
    return result;
}

#pragma dont_inline reset
void usr_put_initialize(void) {

}

UARTError fn_80061B7C(const char* msg) {
    extern void OSReport(); // MetroTRK's own declaration has no varargs
    UARTError error = 0;
    char c;

    while (error == 0 && (c = *msg++) != '\0') {
        BOOL isConnected = fn_80062D34();
        char buffer[2];

        buffer[0] = c;
        buffer[1] = '\0';
        fn_80062D28(FALSE);
        OSReport(buffer);
        fn_80062D28(isConnected);
        error = 0;
    }
    return error;
}

#pragma dont_inline on
s32 TRKDispatchMessage(TRKBuffer* buffer) {
    s32 result = TRK_DISPATCH_ERROR;

    fn_80061684(buffer, 0);
    MWTRACE(1, "Dispatch command 0x%08x\n", buffer->data[0x4]);

    switch (buffer->data[0x4]) {
    case DSMSG_Connect:
        result = fn_80062CC4(buffer);
        break;
    case DSMSG_Disconnect:
        result = fn_80062C4C(buffer);
        break;
    case DSMSG_Reset:
        result = fn_80062BF4(buffer);
        break;
    case DSMSG_Override:
        result = fn_80062B9C(buffer);
        break;
    case DSMSG_Versions:
        result = fn_80062B94(buffer);
        break;
    case DSMSG_SupportMask:
        result = fn_80062B8C(buffer);
        break;
    case DSMSG_ReadMemory:
        result = fn_80062948(buffer);
        break;
    case DSMSG_WriteMemory:
        result = fn_8006270C(buffer);
        break;
    case DSMSG_ReadRegisters:
        result = fn_8006242C(buffer);
        break;
    case DSMSG_WriteRegisters:
        result = fn_8006219C(buffer);
        break;
    case DSMSG_Continue:
        result = fn_800620EC(buffer);
        break;
    case DSMSG_Step:
        result = fn_80061ECC(buffer);
        break;
    case DSMSG_Stop:
        result = fn_80061E24(buffer);
        break;
    case DSMSG_SetOption:
        result = fn_80061D7C(buffer);
        break;
    }

    MWTRACE(1, "Dispatch complete err = %ld\n", result);
    return result;
}
#pragma dont_inline reset

s32 TRKInitializeDispatcher(void) {
    return 0;
}

#pragma readonly_strings on // MetroTRK msghndlr.c: its strings are in .rodata, from lbl_8045D698
s32 fn_80061D7C(TRKBuffer* buffer) {
    CommandReply reply;
    u8 option = buffer->data[0x8];
    u8 isEnabled = buffer->data[0xC];

    if (option == 1) {
        fn_80061B7C("\nMetroTRK Option : SerialIO - ");
        if (isEnabled) {
            fn_80061B7C("Enable\n");
        } else {
            fn_80061B7C("Disable\n");
        }
        fn_800661F0(isEnabled);
    }

    memset(&reply, 0, sizeof(CommandReply));
    reply.commandID = DSMSG_ReplyACK;
    reply.length = sizeof(CommandReply);
    reply.replyError = 0;
    fn_80065DC8(&reply, sizeof(CommandReply));
    return 0;
}

s32 fn_80061E24(TRKBuffer* buffer) {
    CommandReply reply;
    s32 replyError;

    switch (fn_80063B50()) {
    case 0:
        replyError = DSREPLY_NoError;
        break;
    case DS_InvalidProcessID:
        replyError = DSREPLY_InvalidProcessID;
        break;
    case DS_InvalidThreadID:
        replyError = DSREPLY_InvalidThreadID;
        break;
    case DS_OsError:
        replyError = DSREPLY_OsError;
        break;
    default:
        replyError = DSREPLY_Error;
        break;
    }

    memset(&reply, 0, sizeof(CommandReply));
    reply.commandID = DSMSG_ReplyACK;
    reply.length = sizeof(CommandReply);
    reply.replyError = replyError;
    fn_80065DC8(&reply, sizeof(CommandReply));
    return 0;
}

#pragma dont_inline on
#pragma use_lmw_stmw on
s32 fn_80061ECC(TRKBuffer* buffer) {
    s32 error;
    u8 options;
    u8 count;
    u32 rangeStart;
    u32 rangeEnd;
    u32 pc;

    fn_80061684(buffer, 0);

    options = buffer->data[0x8];
    rangeStart = *(u32*)&buffer->data[0x10];
    rangeEnd = *(u32*)&buffer->data[0x14];

    switch (options) {
    case DSSTEP_IntoCount:
    case DSSTEP_OverCount:
        count = buffer->data[0xC];
        if (count < 1) {
            CommandReply reply;

            memset(&reply, 0, sizeof(CommandReply));
            reply.commandID = DSMSG_ReplyACK;
            reply.length = sizeof(CommandReply);
            reply.replyError = DSREPLY_ParameterError;
            fn_80065DC8(&reply, sizeof(CommandReply));
            return 0;
        }
        break;
    case DSSTEP_IntoRange:
    case DSSTEP_OverRange:
        pc = fn_80063D88();
        if (pc < rangeStart || pc > rangeEnd) {
            CommandReply reply;

            memset(&reply, 0, sizeof(CommandReply));
            reply.commandID = DSMSG_ReplyACK;
            reply.length = sizeof(CommandReply);
            reply.replyError = DSREPLY_ParameterError;
            fn_80065DC8(&reply, sizeof(CommandReply));
            return 0;
        }
        break;
    default: {
        CommandReply reply;

        memset(&reply, 0, sizeof(CommandReply));
        reply.commandID = DSMSG_ReplyACK;
        reply.length = sizeof(CommandReply);
        reply.replyError = DSREPLY_UnsupportedOptionError;
        fn_80065DC8(&reply, sizeof(CommandReply));
        return 0;
    }
    }

    if (!TRKTargetStopped()) {
        CommandReply reply;

        memset(&reply, 0, sizeof(CommandReply));
        reply.commandID = DSMSG_ReplyACK;
        reply.length = sizeof(CommandReply);
        reply.replyError = DSREPLY_NotStopped;
        fn_80065DC8(&reply, sizeof(CommandReply));
        return 0;
    } else {
        CommandReply reply;

        memset(&reply, 0, sizeof(CommandReply));
        reply.commandID = DSMSG_ReplyACK;
        reply.length = sizeof(CommandReply);
        reply.replyError = DSREPLY_NoError;
        fn_80065DC8(&reply, sizeof(CommandReply));
    }

    error = 0;
    switch (options) {
    case DSSTEP_IntoCount:
    case DSSTEP_OverCount:
        error = fn_80063E50(count, options == DSSTEP_OverCount);
        break;
    case DSSTEP_IntoRange:
    case DSSTEP_OverRange:
        error = fn_80063D98(rangeStart, rangeEnd, options == DSSTEP_OverRange);
        break;
    }

    return error;
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

s32 fn_800620EC(TRKBuffer* buffer) {
    MWTRACE(1, "DoContinue\n");

    if (!TRKTargetStopped()) {
        CommandReply reply;

        memset(&reply, 0, sizeof(CommandReply));
        reply.commandID = DSMSG_ReplyACK;
        reply.length = sizeof(CommandReply);
        reply.replyError = DSREPLY_NotStopped;
        fn_80065DC8(&reply, sizeof(CommandReply));
        return 0;
    } else {
        CommandReply reply;

        memset(&reply, 0, sizeof(CommandReply));
        reply.commandID = DSMSG_ReplyACK;
        reply.length = sizeof(CommandReply);
        reply.replyError = 0;
        fn_80065DC8(&reply, sizeof(CommandReply));
        return TRKTargetContinue();
    }
}

#pragma dont_inline on
s32 fn_8006219C(TRKBuffer* buffer) {
    CommandReply reply;
    s32 error;
    s32 replyError;
    u32 length;
    u8 options = buffer->data[0x8];
    u16 firstRegister = *(u16*)&buffer->data[0xC];
    u16 lastRegister = *(u16*)&buffer->data[0x10];

    fn_80061684(buffer, 0);

    if (firstRegister > lastRegister) {
        CommandReply errorReply;

        memset(&errorReply, 0, sizeof(CommandReply));
        errorReply.commandID = DSMSG_ReplyACK;
        errorReply.length = sizeof(CommandReply);
        errorReply.replyError = DSREPLY_InvalidRegisterRange;
        fn_80065DC8(&errorReply, sizeof(CommandReply));
        return 0;
    }

    fn_80061684(buffer, sizeof(CommandReply));

    switch (options) {
    case DSREG_Default:
        error = fn_80064CFC(firstRegister, lastRegister, buffer, &length, FALSE);
        break;
    case DSREG_FP:
        error = fn_800647F0(firstRegister, lastRegister, buffer, &length, FALSE);
        break;
    case DSREG_Extended1:
        error = fn_80064680(firstRegister, lastRegister, buffer, &length, FALSE);
        break;
    case DSREG_Extended2:
        error = fn_80064248(firstRegister, lastRegister, buffer, &length, FALSE);
        break;
    default:
        error = DS_UnsupportedError;
        break;
    }

    fn_800616B4(buffer, FALSE);

    if (error == 0) {
        memset(&reply, 0, sizeof(CommandReply));
        reply.length = sizeof(CommandReply);
        reply.commandID = DSMSG_ReplyACK;
        reply.replyError = error;
        error = fn_800615E0(buffer, &reply, sizeof(CommandReply));
    }

    if (error != 0) {
        CommandReply errorReply;

        switch (error) {
        case DS_UnsupportedError:
            replyError = DSREPLY_UnsupportedOptionError;
            break;
        case DS_InvalidRegister:
            replyError = DSREPLY_InvalidRegisterRange;
            break;
        case DSERR_MessageBufferReadError:
            replyError = DSREPLY_PacketSizeError;
            break;
        case DS_CWDSException:
            replyError = DSREPLY_CWDSException;
            break;
        case DS_InvalidProcessID:
            replyError = DSREPLY_InvalidProcessID;
            break;
        case DS_InvalidThreadID:
            replyError = DSREPLY_InvalidThreadID;
            break;
        case DS_OsError:
            replyError = DSREPLY_OsError;
            break;
        default:
            replyError = DSREPLY_CWDSError;
            break;
        }

        memset(&errorReply, 0, sizeof(CommandReply));
        errorReply.commandID = DSMSG_ReplyACK;
        errorReply.length = sizeof(CommandReply);
        errorReply.replyError = replyError;
        fn_80065DC8(&errorReply, sizeof(CommandReply));
        return 0;
    }

    MWTRACE(1, "SendACK : Calling MessageSend\n");
    error = fn_80061040(buffer);
    MWTRACE(1, "MessageSend err : %ld\n", error);
    return error;
}

s32 fn_8006242C(TRKBuffer* buffer) {
    CommandReply reply;
    s32 error;
    s32 replyError;
    u32 length;
    u16 firstRegister = *(u16*)&buffer->data[0xC];
    u16 lastRegister = *(u16*)&buffer->data[0x10];

    if (firstRegister > lastRegister) {
        CommandReply errorReply;

        memset(&errorReply, 0, sizeof(CommandReply));
        errorReply.commandID = DSMSG_ReplyACK;
        errorReply.length = sizeof(CommandReply);
        errorReply.replyError = DSREPLY_InvalidRegisterRange;
        fn_80065DC8(&errorReply, sizeof(CommandReply));
        return 0;
    }

    reply.commandID = DSMSG_ReplyACK;
    reply.length = sizeof(CommandReply) + 0x428; /* 37 default, 34 FP, 97 extended1 and 32 extended2 registers */
    fn_800616B4(buffer, FALSE);

    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", buffer->length);
    fn_800613F0(buffer, &reply, sizeof(CommandReply));

    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", buffer->length);
    error = fn_80064CFC(0, 36, buffer, &length, TRUE);
    MWTRACE(4, "DoReadRegisters : Error reading  default regs 0x%08x\n", error);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", buffer->length);

    if (error == 0) {
        error = fn_800647F0(0, 33, buffer, &length, TRUE);
    }
    MWTRACE(4, "DoReadRegisters : Error FP regs 0x%08x\n", error);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", buffer->length);

    if (error == 0) {
        error = fn_80064680(0, 96, buffer, &length, TRUE);
    }
    MWTRACE(4, "DoReadRegisters : Error extended1 regs 0x%08x\n", error);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", buffer->length);

    if (error == 0) {
        error = fn_80064248(0, 31, buffer, &length, TRUE);
    }
    MWTRACE(4, "DoReadRegisters : Error extended2 regs 0x%08x\n", error);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", buffer->length);

    if (error != 0) {
        CommandReply errorReply;

        switch (error) {
        case DS_UnsupportedError:
            replyError = DSREPLY_UnsupportedOptionError;
            break;
        case DS_InvalidRegister:
            replyError = DSREPLY_InvalidRegisterRange;
            break;
        case DS_CWDSException:
            replyError = DSREPLY_CWDSException;
            break;
        case DS_InvalidProcessID:
            replyError = DSREPLY_InvalidProcessID;
            break;
        case DS_InvalidThreadID:
            replyError = DSREPLY_InvalidThreadID;
            break;
        case DS_OsError:
            replyError = DSREPLY_OsError;
            break;
        default:
            replyError = DSREPLY_CWDSError;
            break;
        }

        memset(&errorReply, 0, sizeof(CommandReply));
        errorReply.commandID = DSMSG_ReplyACK;
        errorReply.length = sizeof(CommandReply);
        errorReply.replyError = replyError;
        fn_80065DC8(&errorReply, sizeof(CommandReply));
        return 0;
    }

    MWTRACE(1, "SendACK : Calling MessageSend\n");
    error = fn_80061040(buffer);
    MWTRACE(1, "MessageSend err : %ld\n", error);
    return error;
}

#pragma push
#pragma dont_inline off
#pragma auto_inline off
#pragma use_lmw_stmw on
s32 fn_8006270C(TRKBuffer* buffer) {
    u8 tempBuffer[0x820] __attribute__((aligned(32)));
    CommandReply reply;
    s32 result;
    s32 error;
    s32 replyError;
    u32 length;
    u8 options;
    u16 dataLength;
    u32 start;

    start = *(u32*)&buffer->data[0x10];
    dataLength = *(u16*)&buffer->data[0xC];
    options = buffer->data[0x8];

    MWTRACE(1, "WriteMemory (0x%02x) : 0x%08x 0x%08x 0x%08x\n", buffer->data[0x4], start, dataLength, options);

    if (options & DSMEM_Invalid) {
        CommandReply errorReply;

        memset(&errorReply, 0, sizeof(CommandReply));
        errorReply.commandID = DSMSG_ReplyACK;
        errorReply.length = sizeof(CommandReply);
        errorReply.replyError = DSREPLY_UnsupportedOptionError;
        fn_80065DC8(&errorReply, sizeof(CommandReply));
        return 0;
    }

    length = dataLength;
    fn_80061684(buffer, sizeof(CommandReply));

    if (options & DSMEM_ARAM) {
        fn_80061554(buffer, tempBuffer + (start & 0x1F), length);
        error = fn_80063A7C((u32)tempBuffer, start, &length, FALSE);
    } else {
        fn_80061554(buffer, tempBuffer, length);
        error = fn_80064E3C(tempBuffer, start, &length, (options & DSMEM_UserView) ? 0 : 1, FALSE);
    }

    fn_800616B4(buffer, FALSE);

    if (error == 0) {
        memset(&reply, 0, sizeof(CommandReply));
        reply.length = sizeof(CommandReply);
        reply.commandID = DSMSG_ReplyACK;
        reply.replyError = error;
        error = fn_800615E0(buffer, &reply, sizeof(CommandReply));
    }

    if (error != 0) {
        CommandReply errorReply;

        switch (error) {
        case DS_CWDSException:
            replyError = DSREPLY_CWDSException;
            break;
        case DS_InvalidMemory:
            replyError = DSREPLY_InvalidMemoryRange;
            break;
        case DS_InvalidProcessID:
            replyError = DSREPLY_InvalidProcessID;
            break;
        case DS_InvalidThreadID:
            replyError = DSREPLY_InvalidThreadID;
            break;
        case DS_OsError:
            replyError = DSREPLY_OsError;
            break;
        default:
            replyError = DSREPLY_CWDSError;
            break;
        }

        memset(&errorReply, 0, sizeof(CommandReply));
        errorReply.commandID = DSMSG_ReplyACK;
        errorReply.length = sizeof(CommandReply);
        errorReply.replyError = replyError;
        fn_80065DC8(&errorReply, sizeof(CommandReply));
        return 0;
    }

    MWTRACE(1, "SendACK : Calling MessageSend\n");
    result = fn_80061040(buffer);
    MWTRACE(1, "MessageSend err : %ld\n", result);
    return result;
}
#pragma push
#pragma dont_inline off
#pragma auto_inline off
#pragma use_lmw_stmw on
s32 fn_80062948(TRKBuffer* buffer) {
    u8 tempBuffer[0x820] __attribute__((aligned(32)));
    CommandReply reply;
    s32 error;
    s32 replyError;
    u32 length;
    u8 options;
    u16 dataLength;
    u32 start;

    start = *(u32*)&buffer->data[0x10];
    dataLength = *(u16*)&buffer->data[0xC];
    options = buffer->data[0x8];

    MWTRACE(1, "ReadMemory (0x%02x) : 0x%08x 0x%08x 0x%08x\n", buffer->data[0x4], start, dataLength, options);

    if (options & DSMEM_Invalid) {
        CommandReply errorReply;

        memset(&errorReply, 0, sizeof(CommandReply));
        errorReply.commandID = DSMSG_ReplyACK;
        errorReply.length = sizeof(CommandReply);
        errorReply.replyError = DSREPLY_UnsupportedOptionError;
        fn_80065DC8(&errorReply, sizeof(CommandReply));
        return 0;
    }

    length = dataLength;

    if (options & DSMEM_ARAM) {
        error = fn_80063A7C((u32)tempBuffer, start, &length, TRUE);
    } else {
        error = fn_80064E3C(tempBuffer, start, &length, (options & DSMEM_UserView) ? 0 : 1, TRUE);
    }

    fn_800616B4(buffer, FALSE);

    if (error == 0) {
        memset(&reply, 0, sizeof(CommandReply));
        reply.length = length + sizeof(CommandReply);
        reply.replyError = error;
        reply.commandID = DSMSG_ReplyACK;
        error = fn_800615E0(buffer, &reply, sizeof(CommandReply));

        if (options & DSMEM_ARAM) {
            error = fn_800615E0(buffer, tempBuffer + (start & 0x1F), length);
        } else {
            error = fn_800615E0(buffer, tempBuffer, length);
        }
    }

    if (error != 0) {
        CommandReply errorReply;

        switch (error) {
        case DS_CWDSException:
            replyError = DSREPLY_CWDSException;
            break;
        case DS_InvalidMemory:
            replyError = DSREPLY_InvalidMemoryRange;
            break;
        case DS_InvalidProcessID:
            replyError = DSREPLY_InvalidProcessID;
            break;
        case DS_InvalidThreadID:
            replyError = DSREPLY_InvalidThreadID;
            break;
        case DS_OsError:
            replyError = DSREPLY_OsError;
            break;
        default:
            replyError = DSREPLY_CWDSError;
            break;
        }

        memset(&errorReply, 0, sizeof(CommandReply));
        errorReply.commandID = DSMSG_ReplyACK;
        errorReply.length = sizeof(CommandReply);
        errorReply.replyError = replyError;
        fn_80065DC8(&errorReply, sizeof(CommandReply));
        return 0;
    }

    return TRKSendACK(buffer);
}
#pragma pop

#pragma use_lmw_stmw reset

#pragma dont_inline reset

s32 fn_80062B8C(TRKBuffer* buffer) {
    return 0;
}

s32 fn_80062B94(TRKBuffer* buffer) {
    return 0;
}

s32 fn_80062B9C(TRKBuffer* buffer) {
    CommandReply reply;

    memset(&reply, 0, sizeof(CommandReply));
    reply.commandID = DSMSG_ReplyACK;
    reply.length = sizeof(CommandReply);
    reply.replyError = 0;
    fn_80065DC8(&reply, sizeof(CommandReply));
    fn_80065A58();
    return 0;
}

s32 fn_80062BF4(TRKBuffer* buffer) {
    CommandReply reply;

    memset(&reply, 0, sizeof(CommandReply));
    reply.commandID = DSMSG_ReplyACK;
    reply.length = sizeof(CommandReply);
    reply.replyError = 0;
    fn_80065DC8(&reply, sizeof(CommandReply));
    fn_800053E0();
    return 0;
}

s32 fn_80062C4C(TRKBuffer* buffer) {
    CommandReply reply;
    TRKEvent event;

    lbl_804B8090[0] = FALSE;
    memset(&reply, 0, sizeof(CommandReply));
    reply.commandID = DSMSG_ReplyACK;
    reply.length = sizeof(CommandReply);
    reply.replyError = 0;
    fn_80065DC8(&reply, sizeof(CommandReply));
    fn_80060CA4(&event, NUBEVENT_Shutdown);
    fn_80060CBC(&event);
    return 0;
}

s32 fn_80062CC4(TRKBuffer* buffer) {
    CommandReply reply;

    lbl_804B8090[0] = TRUE;
    memset(&reply, 0, sizeof(CommandReply));
    reply.commandID = DSMSG_ReplyACK;
    reply.length = sizeof(CommandReply);
    reply.replyError = 0;
    fn_80065DC8(&reply, sizeof(CommandReply));
    return 0;
}

void fn_80062D28(BOOL isConnected) {
    lbl_804B8090[0] = isConnected;
}

BOOL fn_80062D34(void) {
    return lbl_804B8090[0];
}

#pragma use_lmw_stmw on
void fn_80062D44(const u8* data, s32 length) {
    s32 i;

    for (i = 0; i < length; i++) {
        MWTRACE(8, lbl_8045D874, data[i]);
        if (i % 16 == 15) {
            MWTRACE(8, lbl_8045D87C);
        }
    }
    MWTRACE(8, lbl_8045D87C);
}

#pragma dont_inline on
s32 fn_80062DEC(u32 handle, u32* position, u8 origin, s32* ioResult) {
    CommandFileRequest request;
    s32 error;
    s32 replyBufferId;
    s32 bufferId;
    TRKBuffer* buffer;
    TRKBuffer* replyBuffer;

    memset(&request, 0, sizeof(CommandFileRequest));
    request.commandID = DSMSG_PositionFile;
    request.length = sizeof(CommandFileRequest);
    request.handle = handle;
    request.position = *position;
    request.origin = origin;

    error = fn_80061784(&bufferId, &buffer);
    if (error == 0) {
        error = fn_800613F0(buffer, &request, sizeof(CommandFileRequest));
    }

    if (error == 0) {
        *ioResult = 0;
        *position = -1;
        error = fn_80063100(buffer, &replyBufferId, 3, 3, FALSE);
        if (error == 0) {
            replyBuffer = TRKGetBuffer(replyBufferId);
            if (replyBuffer != NULL) {
                *ioResult = ((FileRequestReply*)replyBuffer->data)->ioResult;
                *position = ((FileRequestReply*)replyBuffer->data)->position;
            }
        }
        fn_800616F4(replyBufferId);
    }

    fn_800616F4(bufferId);
    return error;
}
#pragma dont_inline reset

// TRKGetBuffer is in another original file: keep the call
#pragma dont_inline on
s32 fn_80062EFC(u32 handle, s32* ioResult) {
    CommandFileRequest request;
    s32 error;
    s32 replyBufferId;
    s32 bufferId;
    TRKBuffer* buffer;
    TRKBuffer* replyBuffer;

    memset(&request, 0, sizeof(CommandFileRequest));
    request.commandID = DSMSG_CloseFile;
    request.length = sizeof(CommandFileRequest);
    request.handle = handle;

    error = fn_80061784(&bufferId, &buffer);
    if (error == 0) {
        error = fn_800613F0(buffer, &request, sizeof(CommandFileRequest));
    }

    if (error == 0) {
        *ioResult = 0;
        error = fn_80063100(buffer, &replyBufferId, 3, 3, FALSE);
        if (error == 0) {
            replyBuffer = TRKGetBuffer(replyBufferId);
        }
        if (error == 0) {
            *ioResult = ((FileRequestReply*)replyBuffer->data)->ioResult;
        }
        fn_800616F4(replyBufferId);
    }

    fn_800616F4(bufferId);
    return error;
}

#pragma dont_inline on
s32 fn_80062FE4(const char* path, u8 mode, u32* handle, s32* ioResult) {
    CommandOpenFileRequest request;
    s32 error;
    s32 replyBufferId;
    s32 bufferId;
    TRKBuffer* buffer;
    TRKBuffer* replyBuffer;

    memset(&request, 0, sizeof(CommandOpenFileRequest));
    *handle = 0;
    request.commandID = DSMSG_OpenFile;
    request.length = sizeof(CommandOpenFileRequest) + strlen(path) + 1;
    request.mode = mode;
    request.pathLength = strlen(path) + 1;

    fn_80061784(&bufferId, &buffer);
    error = fn_800613F0(buffer, &request, sizeof(CommandOpenFileRequest));
    if (error == 0) {
        error = fn_800613F0(buffer, path, strlen(path) + 1);
    }

    if (error == 0) {
        *ioResult = 0;
        error = fn_80063100(buffer, &replyBufferId, 7, 3, FALSE);
        if (error == 0) {
            replyBuffer = TRKGetBuffer(replyBufferId);
        }
        *ioResult = ((FileRequestReply*)replyBuffer->data)->ioResult;
        *handle = ((FileRequestReply*)replyBuffer->data)->handle;
        fn_800616F4(replyBufferId);
    }

    fn_800616F4(bufferId);
    return error;
}

#pragma dont_inline on
s32 fn_80063100(TRKBuffer* buffer, s32* replyBufferId, u32 timeout, s32 retries, BOOL readErr) {
    s32 error = 0;
    TRKBuffer* replyBuffer;
    u32 counter;
    s32 count;
    s32 bufferId;
    u8 msgCommand;
    u8 msgError;
    BOOL badReply = TRUE;

    *replyBufferId = -1;

    for (count = retries + 1; count != 0 && *replyBufferId == -1 && error == 0; count--) {
        MWTRACE(1, "Calling MessageSend\n");
        error = fn_80061040(buffer);
        if (error == 0) {
            if (readErr) {
                counter = 0;
            }

            while (TRUE) {
                do {
                    *replyBufferId = fn_80061A3C();
                    bufferId = *replyBufferId;
                } while (bufferId == -1 && (!readErr || ++counter < 79999980));

                if (bufferId == -1) {
                    break;
                }

                badReply = FALSE;
                replyBuffer = TRKGetBuffer(bufferId);
                fn_80061684(replyBuffer, 0);
                fn_80062D44(replyBuffer->data, replyBuffer->length);
                msgCommand = replyBuffer->data[4];
                MWTRACE(1, "msg_command : 0x%02x hdr->cmdID 0x%02x\n", msgCommand, msgCommand);

                if (msgCommand >= DSMSG_ReplyACK) {
                    break;
                }
                fn_8006198C(*replyBufferId);
                *replyBufferId = -1;
            }

            if (*replyBufferId != -1) {
                if (replyBuffer->length < sizeof(CommandReply)) {
                    badReply = TRUE;
                }
                if (error == 0 && !badReply) {
                    msgError = replyBuffer->data[8];
                    MWTRACE(1, "msg_error : 0x%02x\n", msgError);
                }
                if (error == 0 && !badReply) {
                    if ((s32)msgCommand != DSMSG_ReplyACK || (s32)msgError != 0) {
                        MWTRACE(8, "RequestSend : Bad ack or non ack received msg_command : 0x%02x msg_error 0x%02x\n",
                                msgCommand, msgError);
                        badReply = TRUE;
                    }
                }
                if (error != 0 || badReply) {
                    fn_800616F4(*replyBufferId);
                    *replyBufferId = -1;
                }
            }
        }
    }

    if (*replyBufferId == -1) {
        error = 0x800;
    }
    return error;
}

#pragma dont_inline on
s32 fn_800632E0(u32 handle, u8* data, u32* count, s32* ioResult, BOOL needReply, BOOL read) {
    CommandAccessFileRequest request;
    s32 error;
    s32 replyBufferId;
    TRKBuffer* replyBuffer;
    s32 bufferId;
    TRKBuffer* buffer;
    s32 length;
    u32 position;
    u8 replyIOResult;
    u32 replyLength;
    u8 commandID;
    BOOL done;

    if (data == NULL || *count == 0) {
        return DS_ParameterError;
    }

    done = FALSE;
    *ioResult = 0;
    position = 0;
    error = 0;

    while (!done && position < *count && error == 0 && *ioResult == 0) {
        memset(&request, 0, sizeof(CommandAccessFileRequest));

        length = *count - position > TRK_FILE_CHUNK_SIZE ? TRK_FILE_CHUNK_SIZE : *count - position;

        commandID = DSMSG_WriteFile;
        if (read) {
            commandID = DSMSG_ReadFile;
        }
        request.commandID = commandID;
        request.length = read ? sizeof(CommandAccessFileRequest) : length + sizeof(CommandAccessFileRequest);
        request.handle = handle;
        request.dataLength = length;

        fn_80061784(&bufferId, &buffer);
        error = fn_800613F0(buffer, &request, sizeof(CommandAccessFileRequest));
        if (!read && error == 0) {
            error = fn_800613F0(buffer, data + position, length);
        }

        if (error == 0) {
            if (needReply) {
                error = fn_80063100(buffer, &replyBufferId, read ? 5 : 5, 3, !(read && handle == 0));
                if (error == 0) {
                    replyBuffer = TRKGetBuffer(replyBufferId);
                }

                replyIOResult = ((FileRequestReply*)replyBuffer->data)->ioResult;
                replyLength = ((FileRequestReply*)replyBuffer->data)->dataLength;

                if (read && error == 0 && replyLength <= length) {
                    fn_80061684(replyBuffer, 0x40);
                    error = fn_80061174(replyBuffer, data + position, replyLength);
                    if (error == DSERR_MessageBufferReadError) {
                        error = 0;
                    }
                }

                if (replyLength != length) {
                    length = replyLength;
                    done = TRUE;
                }

                *ioResult = replyIOResult;
                fn_800616F4(replyBufferId);
            } else {
                error = fn_80061040(buffer);
            }
        }

        fn_800616F4(bufferId);
        position += length;
    }

    *count = position;
    return error;
}
#pragma dont_inline reset

#pragma dont_inline reset

#pragma dont_inline reset

#pragma dont_inline reset

s32 fn_80063500(void* mutex) {
    return 0;
}

s32 fn_80063508(void* mutex) {
    return 0;
}

s32 fn_80063510(void* mutex) {
    return 0;
}

s32 fn_80063518(s32 command) {
    s32 error;
    s32 replyBufferId;
    s32 bufferId;
    TRKBuffer* buffer;

    error = fn_80061784(&bufferId, &buffer);
    if (error == 0) {
        if (error == 0) {
            if (command == 0x90) {
                fn_80063F80(buffer);
            } else {
                fn_80063EFC(buffer);
            }
        }

        error = fn_80063100(buffer, &replyBufferId, 2, 3, TRUE);
        if (error == 0) {
            fn_800616F4(replyBufferId);
        }
        fn_800616F4(bufferId);
    }

    return error;
}

static inline s32 TRKTargetDoStep(void) {
    lbl_80497A0C.active = TRUE;
    MWTRACE(1, "TargetDoStep()\n");
    gTRKCPUState.msr |= MSR_SE;

    if (lbl_80497A0C.type == DSSTEP_IntoCount || lbl_80497A0C.type == DSSTEP_OverCount) {
        lbl_80497A0C.count--;
    }

    gTRKState.stopped = FALSE;
    return 0;
}

static inline BOOL TRKTargetStepDone(void) {
    BOOL result = TRUE;

    if (lbl_80497A0C.active && (u16)gTRKCPUState.exceptionID == PPC_EXCEPTION_TRACE) {
        switch (lbl_80497A0C.type) {
        case DSSTEP_IntoCount:
            if (lbl_80497A0C.count > 0) {
                result = FALSE;
            }
            break;
        case DSSTEP_IntoRange:
            if (gTRKCPUState.pc >= lbl_80497A0C.rangeStart && gTRKCPUState.pc <= lbl_80497A0C.rangeEnd) {
                result = FALSE;
            }
            break;
        }
    }

    return result;
}

static inline BOOL TRKTargetCheckStep(void) {
    if (lbl_80497A0C.active) {
        gTRKCPUState.msr &= ~MSR_SE;

        if (TRKTargetStepDone()) {
            lbl_80497A0C.active = FALSE;
        } else {
            TRKTargetDoStep();
        }
    }

    return lbl_80497A0C.active;
}

void fn_800635E8(void* dst, int val, u32 n) {
    u32 v = (u8)val;
    u32 i;

    dst = (u8*)dst - 1;

    if (n >= 32) {
        i = ~(u32)dst & 3;
        if (i) {
            n -= i;
            do {
                *++((u8*)dst) = v;
            } while (--i);
        }

        if (v) {
            v |= v << 24 | v << 16 | v << 8;
        }

        dst = (u32*)((u8*)dst + 1) - 1;

        i = n >> 5;
        if (i) {
            do {
                *++((u32*)dst) = v;
                *++((u32*)dst) = v;
                *++((u32*)dst) = v;
                *++((u32*)dst) = v;
                *++((u32*)dst) = v;
                *++((u32*)dst) = v;
                *++((u32*)dst) = v;
                *++((u32*)dst) = v;
            } while (--i);
        }

        i = (n & 31) >> 2;
        if (i) {
            do {
                *++((u32*)dst) = v;
            } while (--i);
        }

        dst = (u8*)((u32*)dst + 1) - 1;
        n &= 3;
    }

    if (n) {
        do {
            *++((u8*)dst) = v;
        } while (--n);
    }
}

s32 fn_80063A7C(u32 data, u32 start, u32* length, BOOL read) {
    s32 error = 0;
    TRKExceptionStatus savedStatus = gTRKExceptionStatus_804979FC;

    gTRKExceptionStatus_804979FC.exceptionDetected = FALSE;

    if (read) {
        fn_800658D8(data, start, length);
    } else {
        fn_800656EC(data, start, length);
    }

    if (gTRKExceptionStatus_804979FC.exceptionDetected) {
        error = DS_CWDSException;
        *length = 0;
    }

    gTRKExceptionStatus_804979FC = savedStatus;
    return error;
}

void TRKTargetSetInputPendingPtr(void* ptr) {
    gTRKState.inputPendingPtr = ptr;
}

s32 fn_80063B50(void) {
    gTRKState.stopped = TRUE;
    return 0;
}

void TRKTargetSetStopped(BOOL stopped) {
    gTRKState.stopped = stopped;
}

BOOL TRKTargetStopped(void) {
    return gTRKState.stopped;
}

#pragma dont_inline on
s32 TRKTargetSupportRequest(void) {
    TRKEvent event;
    s32 ioResult;
    u32 position;
    u32* length;
    s32 error;
    s32 commandID;

    commandID = gTRKCPUState.gpr[3];
    if (commandID != DSMSG_ReadFile && commandID != DSMSG_WriteFile && commandID != DSMSG_OpenFile &&
        commandID != DSMSG_CloseFile && commandID != DSMSG_PositionFile) {
        fn_80060CA4(&event, NUBEVENT_Exception);
        fn_80060CBC(&event);
        return 0;
    }

    if (commandID == DSMSG_OpenFile) {
        error = fn_80062FE4((const char*)gTRKCPUState.gpr[4], gTRKCPUState.gpr[5], (u32*)gTRKCPUState.gpr[6], &ioResult);
        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }
        gTRKCPUState.gpr[3] = ioResult;
    } else if (commandID == DSMSG_CloseFile) {
        error = fn_80062EFC(gTRKCPUState.gpr[4], &ioResult);
        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }
        gTRKCPUState.gpr[3] = ioResult;
    } else if (commandID == DSMSG_PositionFile) {
        position = *(u32*)gTRKCPUState.gpr[5];
        error = fn_80062DEC(gTRKCPUState.gpr[4], &position, gTRKCPUState.gpr[6], &ioResult);
        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }
        gTRKCPUState.gpr[3] = ioResult;
        *(u32*)gTRKCPUState.gpr[5] = position;
    } else {
        length = (u32*)gTRKCPUState.gpr[5];
        error = fn_800632E0(gTRKCPUState.gpr[4], (void*)gTRKCPUState.gpr[6], length, (void*)&ioResult, TRUE,
                            commandID == DSMSG_ReadFile);
        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }
        gTRKCPUState.gpr[3] = ioResult;
        if (commandID == DSMSG_ReadFile) {
            fn_800635B0((void*)gTRKCPUState.gpr[6], *length);
        }
    }

    gTRKCPUState.pc += 4;
    return error;
}
#pragma dont_inline reset

u32 fn_80063D88(void) {
    return gTRKCPUState.pc;
}

s32 fn_80063D98(u32 rangeStart, u32 rangeEnd, BOOL stepOver) {
    s32 error;

    if (stepOver) {
        error = DS_UnsupportedError;
    } else {
        lbl_80497A0C.type = DSSTEP_IntoRange;
        lbl_80497A0C.rangeStart = rangeStart;
        lbl_80497A0C.rangeEnd = rangeEnd;
        error = TRKTargetDoStep();
    }

    return error;
}

s32 fn_80063E50(s32 count, BOOL stepOver) {
    s32 error;

    if (stepOver) {
        error = DS_UnsupportedError;
    } else {
        lbl_80497A0C.type = DSSTEP_IntoCount;
        lbl_80497A0C.count = count;
        error = TRKTargetDoStep();
    }

    return error;
}

void fn_80063EFC(TRKBuffer* buffer) {
    ExceptionNotify notify;
    u32 instruction;

    memset(&notify, 0, sizeof(ExceptionNotify));
    notify.length = sizeof(ExceptionNotify);
    notify.commandID = DSMSG_NotifyException;
    notify.pc = gTRKExceptionStatus_804979FC.pc;
    fn_80064DF0(&instruction, gTRKExceptionStatus_804979FC.pc);
    notify.instruction = instruction;
    notify.exceptionID = gTRKExceptionStatus_804979FC.exceptionID;
    fn_800613F0(buffer, &notify, sizeof(ExceptionNotify));
}

void fn_80063F80(TRKBuffer* buffer) {
    ExceptionNotify notify;
    u32 instruction;

    memset(&notify, 0, sizeof(ExceptionNotify));
    notify.length = sizeof(ExceptionNotify);
    notify.commandID = DSMSG_NotifyStopped;
    notify.pc = gTRKCPUState.pc;
    fn_80064DF0(&instruction, gTRKCPUState.pc);
    notify.instruction = instruction;
    notify.exceptionID = (u16)gTRKCPUState.exceptionID;
    fn_800613F0(buffer, &notify, sizeof(ExceptionNotify));
}

s32 TRKTargetInterrupt(TRKEvent* event) {
    s32 error = 0;

    switch (event->eventType) {
    case NUBEVENT_Breakpoint:
    case NUBEVENT_Exception:
        if (!TRKTargetCheckStep()) {
            gTRKState.stopped = TRUE;
            error = fn_80063518(DSMSG_NotifyStopped);
        }
        break;
    }

    return error;
}

void TRKPostInterruptEvent(void) {
    s32 eventType;
    u32 instruction;
    TRKEvent event;

    if (gTRKState.inputActivated) {
        gTRKState.inputActivated = FALSE;
        return;
    }

    switch ((u16)gTRKCPUState.exceptionID) {
    case PPC_EXCEPTION_PROGRAM:
    case PPC_EXCEPTION_TRACE:
        fn_80064DF0(&instruction, gTRKCPUState.pc);
        if (instruction == TRK_SUPPORT_TRAP) {
            eventType = NUBEVENT_Support;
        } else {
            eventType = NUBEVENT_Breakpoint;
        }
        break;
    default:
        eventType = NUBEVENT_Exception;
        break;
    }

    fn_80060CA4(&event, eventType);
    fn_80060CBC(&event);
}

#pragma use_lmw_stmw on
s32 fn_80064248(u32 firstRegister, u32 lastRegister, TRKBuffer* buffer, u32* length, BOOL read) {
    TRKExceptionStatus savedStatus;
    u32 value[2];
    u32 spr;
    u32 i;
    s32 error;

    if (lastRegister > 0x1F) {
        return DS_InvalidRegister;
    }

    savedStatus = gTRKExceptionStatus_804979FC;
    gTRKExceptionStatus_804979FC.exceptionDetected = FALSE;

    // Enable paired singles and the quantised load / store instructions, without conversion
    TRKPPCAccessSPR(&spr, SPR_HID2, TRUE);
    spr |= 0xA0000000;
    TRKPPCAccessSPR(&spr, SPR_HID2, FALSE);
    spr = 0;
    TRKPPCAccessSPR(&spr, SPR_GQR0, FALSE);

    *length = 0;
    error = DSREPLY_NoError;

    for (i = firstRegister; i <= lastRegister && error == DSREPLY_NoError; i++) {
        if (read) {
            TRKPPCAccessPairedSingleRegister(value, i, read);
            error = fn_80061458(buffer, *(u64*)value);
        } else {
            fn_8006120C(buffer, (u64*)value);
            error = TRKPPCAccessPairedSingleRegister(value, i, read);
        }
        *length += sizeof(u64);
    }

    if (gTRKExceptionStatus_804979FC.exceptionDetected) {
        *length = 0;
        error = DS_CWDSException;
    }

    gTRKExceptionStatus_804979FC = savedStatus;
    return error;
}
#pragma use_lmw_stmw reset

s32 fn_80064680(u32 firstRegister, u32 lastRegister, TRKBuffer* buffer, u32* length, BOOL read) {
    s32 error;
    s32 count;
    u32* data;
    TRKExceptionStatus savedStatus;

    if (lastRegister > 0x60) {
        return DS_InvalidRegister;
    }

    savedStatus = gTRKExceptionStatus_804979FC;
    gTRKExceptionStatus_804979FC.exceptionDetected = FALSE;

    *length = 0;

    if (firstRegister <= lastRegister) {
        data = (u32*)&gTRKCPUState.sr + firstRegister;
        count = lastRegister - firstRegister + 1;
        *length += count * sizeof(u32);

        if (read) {
            error = fn_800612F4(buffer, data, count);
        } else {
            if (data <= &gTRKCPUState.tbu && data + count - 1 >= &gTRKCPUState.tbl) {
                gTRKRestoreFlags.tbr = 1;
            }

            if (data <= &gTRKCPUState.dec && data + count - 1 >= &gTRKCPUState.dec) {
                gTRKRestoreFlags.dec = 1;
            }

            error = fn_80061084(buffer, data, count);
        }
    }

    if (gTRKExceptionStatus_804979FC.exceptionDetected) {
        *length = 0;
        error = DS_CWDSException;
    }

    gTRKExceptionStatus_804979FC = savedStatus;
    return error;
}

s32 fn_80064CFC(u32 firstRegister, u32 lastRegister, TRKBuffer* buffer, u32* length, BOOL read) {
    s32 error;
    u32 count;
    u32* data;
    TRKExceptionStatus savedStatus;

    if (lastRegister > 0x24) {
        return DS_InvalidRegister;
    }

    savedStatus = gTRKExceptionStatus_804979FC;
    gTRKExceptionStatus_804979FC.exceptionDetected = FALSE;

    data = &gTRKCPUState.gpr[firstRegister];
    count = lastRegister - firstRegister + 1;
    *length = count * sizeof(u32);

    if (read) {
        error = fn_800612F4(buffer, data, count);
    } else {
        error = fn_80061084(buffer, data, count);
    }

    if (gTRKExceptionStatus_804979FC.exceptionDetected) {
        *length = 0;
        error = DS_CWDSException;
    }

    gTRKExceptionStatus_804979FC = savedStatus;
    return error;
}

s32 fn_80064DF0(u32* instruction, u32 address) {
    s32 error;
    u32 length = sizeof(*instruction);

    error = fn_80064E3C(instruction, address, &length, 0, TRUE);
    if (error == 0 && length != sizeof(*instruction)) {
        error = DS_InvalidMemory;
    }

    return error;
}

s32 fn_80064E3C(void* data, u32 start, u32* length, s32 accessOptions, BOOL read) {
    s32 error;
    u32 targetMSR;
    void* address;
    u32 trkMSR;
    TRKExceptionStatus savedStatus = gTRKExceptionStatus_804979FC;

    gTRKExceptionStatus_804979FC.exceptionDetected = FALSE;

    address = (void*)fn_80065B84(start);
    error = fn_80064F88((u32)address, *length, read ? VALIDMEM_Readable : VALIDMEM_Writeable);

    if (error != 0) {
        *length = 0;
    } else {
        trkMSR = fn_800636A0();
        targetMSR = trkMSR | (gTRKCPUState.msr & MSR_DR);

        if (read) {
            fn_800636B0(data, address, *length, trkMSR, targetMSR);
        } else {
            fn_800636B0(address, data, *length, targetMSR, trkMSR);
            fn_800635B0(address, *length);
            if ((void*)start != address) {
                fn_800635B0((void*)start, *length);
            }
        }
    }

    if (gTRKExceptionStatus_804979FC.exceptionDetected) {
        error = DS_CWDSException;
        *length = 0;
    }

    gTRKExceptionStatus_804979FC = savedStatus;
    return error;
}

#pragma auto_inline on
s32 fn_80064F88(u32 address, u32 length, s32 accessType) {
    s32 error = DS_InvalidMemory;
    u32 start;
    u32 end;
    s32 i;

    start = address;
    end = address + (length - 1);

    if (end < start) {
        return DS_InvalidMemory;
    }

    for (i = 0; i < (s32)(sizeof(lbl_8045D928) / sizeof(lbl_8045D928[0])); i++) {
        if (start <= lbl_8045D928[i].end && end >= lbl_8045D928[i].start) {
            if ((accessType == VALIDMEM_Readable && !lbl_8045D928[i].readable) ||
                (accessType == VALIDMEM_Writeable && !lbl_8045D928[i].writeable)) {
                error = DS_InvalidMemory;
            } else {
                error = DSREPLY_NoError;
                if (start < lbl_8045D928[i].start) {
                    error = fn_80064F88(start, lbl_8045D928[i].start - start, accessType);
                }
                if (error == DSREPLY_NoError && end > lbl_8045D928[i].end) {
                    error = fn_80064F88(lbl_8045D928[i].end, end - lbl_8045D928[i].end, accessType);
                }
            }
            break;
        }
    }
    return error;
}

#pragma use_lmw_stmw on
void fn_800656EC(u32 data, u32 start, u32* length) {
    u8 buffer[32] __attribute__((aligned(32)));
    u16 interruptStatus;
    u32 alignedStart;
    u32 size;
    u32 readBlock;
    u32 offset;
    u32 alignedEnd;

    if (start < 0x4000 || start + *length > 0x08000000) {
        return;
    }

    alignedStart = start & ~0x1F;
    size = *length + (start & 0x1F);
    size = (size + 0x1F) & ~0x1F;

    for (offset = 0; offset < size; offset += 0x20) {
        __dcbf((void*)offset, data);
    }

    while (fn_8004FE1C() != 0) {
    }

    interruptStatus = fn_80050114();
    readBlock = 0x08000000;

    // Keep the ARAM bytes that share the first block with the data
    offset = start & 0x1F;
    if (offset != 0) {
        readBlock = alignedStart;
        __dcbi(buffer, 0);
        fn_800500F4();
        fn_8004FE58(1, (u32)buffer, alignedStart, sizeof(buffer));
        while (fn_80050114() == 0) {
        }
        fn_80003488((void*)data, buffer, offset);
        __dcbf((void*)data, 0);
    }

    // Same for the last block
    start += *length;
    offset = start & 0x1F;
    if (offset != 0) {
        alignedEnd = start & ~0x1F;
        if (alignedEnd != readBlock) {
            __dcbi(buffer, 0);
            fn_800500F4();
            fn_8004FE58(1, (u32)buffer, alignedEnd, sizeof(buffer));
            while (fn_80050114() == 0) {
            }
        }
        fn_80003488((void*)(data + start), buffer + offset, sizeof(buffer) - offset);
        __dcbf((void*)(data + start), 0);
    }

    __sync();
    fn_800500F4();
    fn_8004FE58(0, data, alignedStart, size);

    if (interruptStatus == 0) {
        while (fn_80050114() == 0) {
        }
        fn_800500F4();
    }
}
#pragma use_lmw_stmw reset

void fn_800658D8(u32 data, u32 start, u32* length) {
    u16 interruptStatus;
    u32 alignedStart;
    u32 size;
    u32 i;

    if (start < 0x4000 || start + *length > 0x08000000) {
        return;
    }

    alignedStart = start & ~0x1F;
    size = *length + (start & 0x1F);
    size = (size + 0x1F) & ~0x1F;

    for (i = 0; i < size; i += 0x20) {
        __dcbi((void*)i, data);
    }

    while (fn_8004FE1C() != 0) {
    }

    interruptStatus = fn_80050114();
    fn_800500F4();
    fn_8004FE58(1, data, alignedStart, size);

    while (fn_80050114() == 0) {
    }

    if (interruptStatus == 0) {
        fn_800500F4();
    }
}

#pragma auto_inline reset
s32 TRKInitializeTarget(void) {
    gTRKState.stopped = TRUE;
    gTRKState.msr = fn_800636A0();
    lbl_804B8618[0] = 0xE0000000;
    return 0;
}

void fn_80065A58(void) {
    s32 i;
    u32 mask = *(u32*)TRKTranslateAddress(0x44);

    for (i = 0; i <= 14; i++) {
        if ((mask & (1 << i)) && i != 4) {
            TRKCopyVector(lbl_80497A20[i]);
        }
    }
}

u32 fn_80065B84(u32 address) {
    return TRKTranslateAddress(address);
}

void fn_80065E70(void);
void EnableMetroTRKInterrupts(void) {
    fn_80065E70();
}

#pragma dont_inline on
s32 TRK_main(void) {
    MWTRACE(1, "TRK_Main \n");
    TRK_mainError_804B8620[0] = TRKInitializeNub();
    if (TRK_mainError_804B8620[0] == 0) {
        TRKNubWelcome();
        TRKNubMainLoop();
    }
    TRK_mainError_804B8620[0] = TRKTerminateNub();
    return TRK_mainError_804B8620[0];
}
#pragma dont_inline reset

void TRKUARTInterruptHandler(void) {

}

#pragma dont_inline on
void InitializeProgramEndTrap(void) {
    static const u32 EndofProgramInstruction = 0x00454E44; // "\0END"
    u8* ppcHalt = (u8*)PPCHalt;

    fn_80003488(ppcHalt + 4, &EndofProgramInstruction, 4);
    ICInvalidateRange(ppcHalt + 4, 4);
    DCFlushRange(ppcHalt + 4, 4);
}
#pragma dont_inline reset
void TRK_board_display(char* str) {
    OSReport(lbl_8045D9D4, str);
}

void UnreserveEXI2Port(void) {
    gDBCommTable.preContinue();
}

void ReserveEXI2Port(void) {
    gDBCommTable.postStop();
}

s32 fn_80065DC8(const void* bytes, u32 length) {
    s32 result = gDBCommTable.write(bytes, length);
    return result == 0 ? 0 : -1;
}

s32 fn_80065E04(void* bytes, u32 length) {
    s32 result = gDBCommTable.read(bytes, length);
    return result == 0 ? 0 : -1;
}

s32 fn_80065E40(void) {
    return gDBCommTable.peek();
}

void fn_80065E70(void) {
    if (TRK_Use_BBA[0] == 0 && gDBCommTable.initInterrupts != NULL) {
        gDBCommTable.initInterrupts();
    }
}

extern void TRKEXICallBack(s16 interrupt, OSContext* context);
s32 TRKInitializeIntDrivenUART(u32 baudRate, u32 unk1, u32 unk2, void* inputPendingPtr) {
    gDBCommTable.initialize(inputPendingPtr, TRKEXICallBack);
    gDBCommTable.open();
    return 0;
}

#pragma dont_inline on
s32 InitMetroTRKCommTable(s32 hwId) {
    s32 result = 1;

    OSReport("Devkit set to : %ld\n", hwId);
    TRK_Use_BBA[0] = FALSE;

    if (hwId == HARDWARE_BBA) {
        OSReport("MetroTRK : Set to BBA\n");
        TRK_Use_BBA[0] = TRUE;
        gDBCommTable.initialize = udp_cc_initialize;
        gDBCommTable.open = udp_cc_open;
        gDBCommTable.close = udp_cc_close;
        gDBCommTable.read = udp_cc_read;
        gDBCommTable.write = udp_cc_write;
        gDBCommTable.shutdown = udp_cc_shutdown;
        gDBCommTable.peek = udp_cc_peek;
        gDBCommTable.preContinue = udp_cc_pre_continue;
        gDBCommTable.postStop = udp_cc_post_stop;
        gDBCommTable.initInterrupts = NULL;
        return 0;
    } else if (hwId == HARDWARE_GDEV) {
        OSReport("MetroTRK : Set to GDEV hardware\n");
        result = Hu_IsStub();
        gDBCommTable.initialize = gdev_cc_initialize;
        gDBCommTable.open = gdev_cc_open;
        gDBCommTable.close = gdev_cc_close;
        gDBCommTable.read = gdev_cc_read;
        gDBCommTable.write = gdev_cc_write;
        gDBCommTable.shutdown = gdev_cc_shutdown;
        gDBCommTable.peek = gdev_cc_peek;
        gDBCommTable.preContinue = gdev_cc_pre_continue;
        gDBCommTable.postStop = gdev_cc_post_stop;
        gDBCommTable.initInterrupts = gdev_cc_initinterrupts;
    } else if (hwId == HARDWARE_AMC_DDH) {
        OSReport("MetroTRK : Set to AMC DDH hardware\n");
        result = AMC_IsStub();
        gDBCommTable.initialize = ddh_cc_initialize;
        gDBCommTable.open = ddh_cc_open;
        gDBCommTable.close = ddh_cc_close;
        gDBCommTable.read = ddh_cc_read;
        gDBCommTable.write = ddh_cc_write;
        gDBCommTable.shutdown = ddh_cc_shutdown;
        gDBCommTable.peek = ddh_cc_peek;
        gDBCommTable.preContinue = ddh_cc_pre_continue;
        gDBCommTable.postStop = ddh_cc_post_stop;
        gDBCommTable.initInterrupts = ddh_cc_initinterrupts;
    } else {
        OSReport("MetroTRK : Set to UNKNOWN hardware. (%ld)\n", hwId);
        OSReport("MetroTRK : Invalid hardware ID passed from OS\n");
        OSReport("MetroTRK : Defaulting to GDEV Hardware\n");
    }

    return result;
}
#pragma dont_inline reset

void TRKEXICallBack(s16 interrupt, OSContext* context) {
    OSEnableScheduler();
    TRKLoadContext(context, 0x500);
}

s32 TRKTargetContinue(void) {
    TRKTargetSetStopped(FALSE);
    UnreserveEXI2Port();
    TRKSwapAndGo();
    ReserveEXI2Port();
    return 0;
}

u8 fn_800661E0(void) {
    return lbl_804B8630[0];
}

void fn_800661F0(u8 useSerialIO) {
    lbl_804B8630[0] = useSerialIO;
}

s32 fn_800661FC(u32 handle) {
    if (!fn_80062D34()) {
        return 1;
    }

    switch (fn_80065240(DSMSG_CloseFile, handle)) {
    case 0:
        return 0;
    case 2:
        return 2;
    case 1:
    default:
        return 1;
    }
}

s32 fn_80066280(u32 handle, void* buffer, u32* count) {
    u32 length;
    u8 result;

    if (fn_800661E0() == 0) {
        return 1;
    }
    if (!fn_80062D34()) {
        return 1;
    }

    length = *count;
    result = fn_80065230(DSMSG_WriteFile, 1, &length, buffer);
    *count = length;

    switch (result) {
    case 0:
        return 0;
    case 2:
        return 2;
    case 1:
    default:
        return 1;
    }
}

s32 fn_8006633C(u32 handle, void* buffer, u32* count) {
    u32 length;
    u8 result;

    if (fn_800661E0() == 0) {
        return 1;
    }
    if (!fn_80062D34()) {
        return 1;
    }

    length = *count;
    result = fn_80065230(DSMSG_ReadFile, 0, &length, buffer);
    *count = length;

    switch (result) {
    case 0:
        return 0;
    case 2:
        return 2;
    case 1:
    default:
        return 1;
    }
}

#pragma dont_inline reset

