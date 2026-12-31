// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801BCCF0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ f32 unk_0x2B0;
    /* 0x2B4 */ f32 unk_0x2B4;
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ s32 unk_0x2BC;
    /* 0x2C0 */ s32 unk_0x2C0;
    /* 0x2C4 */ s32 unk_0x2C4;
    /* 0x2C8 */ s32 unk_0x2C8;
    /* 0x2CC */ u8 unk_0x2CC[0x18];
    /* 0x2E4 */ s32 unk_0x2E4;
    /* 0x2E8 */ s32 unk_0x2E8;
    /* 0x2EC */ s32 unk_0x2EC;
} UnkClass_801BCCF0;

extern void* lbl_804A3E44[]; /* vtable */
extern const f32 lbl_8053EC0C;

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_801BCCF0* fn_801BCCF0(UnkClass_801BCCF0* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A3E44;
    self->unk_0x2A8 = 0;
    self->unk_0x2AC = 0;
    self->unk_0x2B0 = lbl_8053EC0C;
    self->unk_0x2B4 = lbl_8053EC0C;
    self->unk_0x2B8 = -1;
    self->unk_0x2BC = 0;
    self->unk_0x2C0 = 0;
    self->unk_0x2C4 = -1;
    self->unk_0x2C8 = 8;
    self->unk_0x2E4 = 0;
    self->unk_0x2E8 = 2;
    self->unk_0x2EC = 0;
    return self;
}
