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

