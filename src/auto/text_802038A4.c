// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_802038A4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2D8];
    /* 0x2DC */ s32 unk_0x2DC;
} UnkClass_802038A4;

extern void* lbl_804A8638[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */

UnkClass_802038A4* fn_802038A4(UnkClass_802038A4* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A8638;
    self->unk_0x2DC = -1;
    return self;
}
