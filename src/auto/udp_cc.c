/* MetroTRK's stub for the broadband adapter (BBA) device, 0x800663F8 to 0x80066440. */
#include "common.h"
#include "stdarg.h"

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

#define __OSFPUContext (*(OSContext* volatile*)0x800000D8)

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
extern s64 lbl_8053A480;             // HoldDown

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
extern VIRetraceCallback lbl_8053A57C;
extern void (*lbl_8053A550)(void);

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
    /* 0x02C */ u8 unk_0x2C[0x4];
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
#define CARD_RESULT_CANCELED -14
#define CARD_RESULT_FATAL_ERROR -128

// Round down to a multiple of align (a power of two)
#define TRUNC(n, align) (((u32)(n)) & ~((align) - 1))

#define CARD_ATTR_PUBLIC 0x04
#define CARD_ATTR_COMPANY 0x40
#define CARD_ATTR_GLOBAL 0x20

typedef struct CARDID {
    /* 0x00 */ u8 serial[32];
} CARDID;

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

s32 udp_cc_post_stop(void) {
    return -1;
}

s32 udp_cc_pre_continue(void) {
    return -1;
}

s32 udp_cc_peek(void) {
    return 0;
}

s32 udp_cc_write(const void* data, u32 size) {
    return 0;
}

s32 udp_cc_read(void* data, u32 size) {
    return 0;
}

s32 udp_cc_close(void) {
    return -1;
}

s32 udp_cc_open(void) {
    return -1;
}

s32 udp_cc_shutdown(void) {
    return -1;
}

s32 udp_cc_initialize(void* inputPendingPtr, void* callback) {
    return -1;
}
