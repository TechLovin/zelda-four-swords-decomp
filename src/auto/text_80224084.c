// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80224084 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x2B4];
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ s32 unk_0x2BC;
    /* 0x2C0 */ s32 unk_0x2C0;
} UnkClass_80224084;

extern void* lbl_804A6D00[]; /* vtable */

void* fn_802218C8(void* self); /* base class constructor */

UnkClass_80224084* fn_80224084(UnkClass_80224084* self) {
    fn_802218C8(self);
    self->vtable = lbl_804A6D00;
    self->unk_0x2B8 = 0;
    self->unk_0x2BC = 0;
    self->unk_0x2C0 = 0;
    return self;
}
