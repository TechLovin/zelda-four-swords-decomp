// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801BEB44 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x2A4];
    /* 0x2A8 */ s16 unk_0x2A8;
    /* 0x2AA */ s16 unk_0x2AA;
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
} UnkClass_801BEB44;

extern void* lbl_804A40E0[]; /* vtable */

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_801BEB44* fn_801BEB44(UnkClass_801BEB44* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A40E0;
    self->unk_0x2A8 = 0;
    self->unk_0x2AA = 0;
    self->unk_0x2AC = 0;
    self->unk_0x2B0 = 0;
    self->unk_0x2B4 = 0;
    return self;
}
