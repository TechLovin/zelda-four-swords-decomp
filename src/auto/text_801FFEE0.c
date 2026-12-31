// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801FFEE0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x244];
    /* 0x248 */ s32 unk_0x248;
} UnkClass_801FFEE0;

extern u8 lbl_804AA4F0[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */

UnkClass_801FFEE0* fn_801FFEE0(UnkClass_801FFEE0* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AA4F0;
    self->unk_0x248 = -1;
    return self;
}
