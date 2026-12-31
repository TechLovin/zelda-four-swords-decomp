// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JKRHeap JKRHeap;
typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct UnkObject_8013F378 {
    /* 0x0 */ void* vtable;
    /* 0x4 */ JKRHeap* mHeap;
    /* 0x8 */ u8 unk_0x8[0x4];
    /* 0xC */ JPAEmitterManager* mEmitterManager;
} UnkObject_8013F378;

void fn_800EC2BC(JPAEmitterManager* self, u8 resMgrId); /* deletes the emitters using a resource manager and clears it */
void fn_8008383C(JKRHeap* self);                        /* virtual call, probably JKRHeap::freeAll */
void dtor_80084580(void* ptr);                          /* operator delete */

extern void* lbl_8049F178[]; /* vtable */

void* fn_8013F378(UnkObject_8013F378* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049F178;
        fn_800EC2BC(self->mEmitterManager, 0);
        fn_8008383C(self->mHeap);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
