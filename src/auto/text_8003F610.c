/* Functions from 0x8003F610 to 0x80066EA8, found by decomp-toolkit. */
#include "common.h"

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

void fn_800450A8(void) {

}

void fn_800489B0(void) {

}

void fn_80051A18(void) {

}

void fn_800522B4(void) {

}

void fn_8005E988(void) {

}

s32 fn_800618C0(void) {
    return 0;
}

void usr_put_initialize(void) {

}

s32 TRKInitializeDispatcher(void) {
    return 0;
}

s32 fn_80062B8C(void) {
    return 0;
}

s32 fn_80062B94(void) {
    return 0;
}

s32 fn_80063500(void) {
    return 0;
}

s32 fn_80063508(void) {
    return 0;
}

s32 fn_80063510(void) {
    return 0;
}

void TRKUARTInterruptHandler(void) {

}

s32 udp_cc_peek(void) {
    return 0;
}

s32 udp_cc_write(void) {
    return 0;
}

s32 udp_cc_read(void) {
    return 0;
}

s32 ddh_cc_close(void) {
    return 0;
}

s32 ddh_cc_shutdown(void) {
    return 0;
}

s32 gdev_cc_close(void) {
    return 0;
}

s32 gdev_cc_shutdown(void) {
    return 0;
}

void fn_80066DDC(void) {

}

