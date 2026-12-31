// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8020BE40 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x2A4];
    /* 0x2A8 */ s32 unk_0x2A8;
} UnkClass_8020BE40;

extern void* lbl_804A5E98[]; /* vtable */

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_8020BE40* fn_8020BE40(UnkClass_8020BE40* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A5E98;
    self->unk_0x2A8 = -1;
    return self;
}
