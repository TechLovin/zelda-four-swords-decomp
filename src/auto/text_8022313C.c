// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8022313C {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x2B4];
    /* 0x2B8 */ s32 unk_0x2B8;
} UnkClass_8022313C;

extern void* lbl_804A6C38[]; /* vtable */

void* fn_802218C8(void* self); /* base class constructor */

UnkClass_8022313C* fn_8022313C(UnkClass_8022313C* self) {
    fn_802218C8(self);
    self->vtable = lbl_804A6C38;
    self->unk_0x2B8 = -1;
    return self;
}
