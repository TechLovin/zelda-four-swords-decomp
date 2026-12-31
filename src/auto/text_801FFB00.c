// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801FFB00 {
    /* 0x0 */ void* vtable;
} UnkStruct_801FFB00;

extern void* lbl_804AE5C8[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */

UnkStruct_801FFB00* fn_801FFB00(UnkStruct_801FFB00* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AE5C8;
    return self;
}
