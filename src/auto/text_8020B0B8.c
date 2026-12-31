// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8020B0B8 {
    /* 0x000 */ const void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ u8 unk_0x2B0;
    /* 0x2B1 */ u8 unk_0x2B1;
    /* 0x2B4 */ f32 unk_0x2B4;
    /* 0x2B8 */ f32 unk_0x2B8;
    /* 0x2BC */ f32 unk_0x2BC;
    /* 0x2C0 */ f32 unk_0x2C0;
    /* 0x2C4 */ f32 unk_0x2C4;
    /* 0x2C8 */ f32 unk_0x2C8;
    /* 0x2CC */ f32 unk_0x2CC;
} UnkClass_8020B0B8;

extern const u32 lbl_804A5D60[]; /* vtable */
extern const f32 lbl_8053F964; /* 0.0f */

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_8020B0B8* fn_8020B0B8(UnkClass_8020B0B8* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A5D60;
    self->unk_0x2A8 = -1;
    self->unk_0x2AC = 0;
    self->unk_0x2B0 = 1;
    self->unk_0x2B1 = 0;
    self->unk_0x2B4 = lbl_8053F964;
    self->unk_0x2B8 = lbl_8053F964;
    self->unk_0x2BC = lbl_8053F964;
    self->unk_0x2C0 = lbl_8053F964;
    self->unk_0x2C4 = lbl_8053F964;
    self->unk_0x2C8 = lbl_8053F964;
    self->unk_0x2CC = lbl_8053F964;
    return self;
}
