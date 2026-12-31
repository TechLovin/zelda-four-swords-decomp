// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801BD640 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x2A4];
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ u8 unk_0x2AC[0x40];
    /* 0x2EC */ u8 unk_0x2EC;
    /* 0x2F0 */ s32 unk_0x2F0;
    /* 0x2F4 */ s32 unk_0x2F4;
    /* 0x2F8 */ s16 unk_0x2F8;
    /* 0x2FA */ s16 unk_0x2FA;
    /* 0x2FC */ s16 unk_0x2FC;
} UnkClass_801BD640;

extern void* lbl_804A3F90[]; /* vtable */

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_801BD640* fn_801BD640(UnkClass_801BD640* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A3F90;
    self->unk_0x2A8 = 0;
    self->unk_0x2EC = 0;
    self->unk_0x2F0 = 0;
    self->unk_0x2F4 = 0;
    self->unk_0x2F8 = 0;
    self->unk_0x2FA = 0;
    self->unk_0x2FC = 0;
    return self;
}
