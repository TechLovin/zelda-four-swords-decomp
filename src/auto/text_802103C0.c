// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_802103C0 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x2A8];
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
} UnkClass_802103C0;

extern void* lbl_804A6100[]; /* vtable */

void* fn_80210AB4(void* self); /* base class constructor */

UnkClass_802103C0* fn_802103C0(UnkClass_802103C0* self) {
    fn_80210AB4(self);
    self->vtable = lbl_804A6100;
    self->unk_0x2AC = 0;
    self->unk_0x2B0 = 0;
    self->unk_0x2B4 = 0;
    return self;
}
