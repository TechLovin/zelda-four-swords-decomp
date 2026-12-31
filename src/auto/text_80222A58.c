// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80222A58 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x2B4];
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ s32 unk_0x2BC;
} UnkClass_80222A58;

extern void* lbl_804A6B70[]; /* vtable */

void* fn_802218C8(void* self); /* base class constructor */

UnkClass_80222A58* fn_80222A58(UnkClass_80222A58* self) {
    fn_802218C8(self);
    self->vtable = lbl_804A6B70;
    self->unk_0x2B8 = 0;
    self->unk_0x2BC = 0;
    return self;
}
