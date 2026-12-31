// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80340C60 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x2B4];
    /* 0x2B8 */ s32 unk_0x2B8;
} UnkClass_80340C60;

extern void* lbl_804AC3E0[]; /* vtable */

void* fn_801BB3B0(void* self); /* base class constructor */

UnkClass_80340C60* fn_80340C60(UnkClass_80340C60* self) {
    fn_801BB3B0(self);
    self->vtable = lbl_804AC3E0;
    self->unk_0x2B8 = 0;
    return self;
}
