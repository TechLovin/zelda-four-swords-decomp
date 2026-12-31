// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8020CA34 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x2A4];
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AE */ s16 unk_0x2AE;
} UnkClass_8020CA34;

extern void* lbl_804A5F40[]; /* vtable */

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_8020CA34* fn_8020CA34(UnkClass_8020CA34* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A5F40;
    self->unk_0x2A8 = -1;
    self->unk_0x2AC = 0;
    self->unk_0x2AE = 0;
    return self;
}
