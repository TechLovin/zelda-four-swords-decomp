// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8010E004 {
    /* 0x0 */ void* vtable;
} UnkStruct_8010E004;

extern u8 lbl_8049D140[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */

UnkStruct_8010E004* fn_8010E074(UnkStruct_8010E004* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049D140;
    return self;
}
