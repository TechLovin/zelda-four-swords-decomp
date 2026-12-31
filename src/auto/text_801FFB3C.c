// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801FFB3C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
} UnkClass_801FFB3C;

extern u8 lbl_8049CB04[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */

UnkClass_801FFB3C* fn_801FFB3C(UnkClass_801FFB3C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049CB04;
    return self;
}

