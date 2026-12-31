// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80222190 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x2B4];
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ u8 unk_0x2BC[0xC];
    /* 0x2C8 */ u8 unk_0x2C8;
} UnkClass_80222190;

extern void* lbl_804A6AA8[]; // vtable

void* fn_802218C8(void* self); // base class constructor

UnkClass_80222190* fn_80222190(UnkClass_80222190* self) {
    fn_802218C8(self);
    self->vtable = lbl_804A6AA8;
    self->unk_0x2B8 = 0;
    self->unk_0x2C8 = 0;
    return self;
}
