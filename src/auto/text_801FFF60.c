// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801FFF60 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C];
    /* 0x230 */ s32 unk_0x230;
} UnkClass_801FFF60;

extern u8 lbl_8049EA00[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */

UnkClass_801FFF60* fn_801FFF60(UnkClass_801FFF60* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049EA00;
    self->unk_0x230 = 0;
    return self;
}
