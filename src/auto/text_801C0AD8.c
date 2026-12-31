// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801C0AD8 {
    /* 0x000 */ const void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ f32 unk_0x2AC;
    /* 0x2B0 */ s16 unk_0x2B0;
    /* 0x2B2 */ s16 unk_0x2B2;
    /* 0x2B4 */ u8 unk_0x2B4;
    /* 0x2B8 */ f32 unk_0x2B8;
    /* 0x2BC */ f32 unk_0x2BC;
    /* 0x2C0 */ f32 unk_0x2C0;
    /* 0x2C4 */ f32 unk_0x2C4;
    /* 0x2C8 */ f32 unk_0x2C8;
    /* 0x2CC */ f32 unk_0x2CC;
} UnkClass_801C0AD8;

extern const u32 lbl_804A4230[]; /* vtable */
extern const f32 lbl_8053ED34;

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_801C0AD8* fn_801C0AD8(UnkClass_801C0AD8* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A4230;
    self->unk_0x2A8 = -1;
    self->unk_0x2AC = lbl_8053ED34;
    self->unk_0x2B0 = 0;
    self->unk_0x2B2 = 0;
    self->unk_0x2B4 = 0;
    self->unk_0x2B8 = lbl_8053ED34;
    self->unk_0x2BC = lbl_8053ED34;
    self->unk_0x2C0 = lbl_8053ED34;
    self->unk_0x2C4 = lbl_8053ED34;
    self->unk_0x2C8 = lbl_8053ED34;
    self->unk_0x2CC = lbl_8053ED34;
    return self;
}
