/* Functions from 0x800834E8 to 0x800858F8, found by decomp-toolkit. */
#include "common.h"

#pragma cplusplus on

class JKRHeap {
public:
    /* 0x08 */ virtual ~JKRHeap();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void* alloc(u32 size, int alignment);
    /* 0x28 */ virtual void free(void* ptr);
};

extern "C" {
extern JKRHeap* lbl_8053A8AC; /* sCurrentHeap */

void* fn_80083868(u32 size, int alignment, JKRHeap* heap);
void* fn_800838C8(JKRHeap* heap, u32 size, int alignment);
void fn_800838F4(void* ptr, JKRHeap* heap);
void fn_8008393C(JKRHeap* heap, void* ptr);
JKRHeap* fn_80083B50(void* ptr); /* JKRHeap::findFromRoot */
}

/* JKRHeap::alloc(size, alignment, heap) */
extern "C" void* fn_80083868(u32 size, int alignment, JKRHeap* heap) {
    if (heap != 0) {
        return fn_800838C8(heap, size, alignment);
    }

    if (lbl_8053A8AC != 0) {
        return fn_800838C8(lbl_8053A8AC, size, alignment);
    }

    return 0;
}

/* JKRHeap::alloc(size, alignment) */
extern "C" void* fn_800838C8(JKRHeap* heap, u32 size, int alignment) {
    return heap->alloc(size, alignment);
}

/* JKRHeap::free(ptr, heap) */
extern "C" void fn_800838F4(void* ptr, JKRHeap* heap) {
    if (heap == 0) {
        heap = fn_80083B50(ptr);
        if (heap == 0) {
            return;
        }
    }

    fn_8008393C(heap, ptr);
}

/* JKRHeap::free(ptr) */
extern "C" void fn_8008393C(JKRHeap* heap, void* ptr) {
    heap->free(ptr);
}

#pragma cplusplus reset

s32 fn_80083AC0(void) {
    return 0;
}

s32 fn_80083AC8(void) {
    return 0;
}

s32 fn_80083E4C(void) {
    return 0;
}

void fn_800845C8(void) {

}

void fn_800845E4(void) {

}

void fn_800851B8(void) {

}

s32 fn_80085878(void) {
    return 0;
}

