// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JKRHeap JKRHeap;

typedef struct UnkStruct_80401FA0 {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ void* vtable;
} UnkStruct_80401FA0;

extern u8 lbl_804B0FD0[]; /* vtable */

void fn_800838F4(void* ptr, JKRHeap* heap); /* JKRHeap::free */

UnkStruct_80401FA0* fn_80401FA0(UnkStruct_80401FA0* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_804B0FD0;
        if (flag > 0) {
            fn_800838F4(self, NULL);
        }
    }
    return self;
}
