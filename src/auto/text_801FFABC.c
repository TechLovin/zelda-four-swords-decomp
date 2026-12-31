// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801FFABC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x24A];
    /* 0x24E */ u8 unk_0x24E;
} UnkClass_801FFABC;

extern void* lbl_8049CB58[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */

UnkClass_801FFABC* fn_801FFABC(UnkClass_801FFABC* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049CB58;
    self->unk_0x24E = 0;
    return self;
}
