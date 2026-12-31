// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8021D4CC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4];
    /* 0x2A8 */ s16 unk_0x2A8;
} UnkClass_8021D4CC;

extern u8 lbl_804A6660[]; /* vtable */

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_8021D4CC* fn_8021D4CC(UnkClass_8021D4CC* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A6660;
    self->unk_0x2A8 = 120;
    return self;
}
