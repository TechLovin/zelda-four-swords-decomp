// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801FFC0C {
    /* 0x0 */ void* vtable;
} UnkStruct_801FFC0C;

extern void* lbl_804AAFB8[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */

UnkStruct_801FFC0C* fn_801FFC0C(UnkStruct_801FFC0C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AAFB8;
    return self;
}
