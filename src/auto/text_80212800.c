// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80212800 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ u8 unk_0x2BC;
    /* 0x2BD */ u8 unk_0x2BD[0x4];
    /* 0x2C1 */ u8 unk_0x2C1;
    /* 0x2C2 */ u8 unk_0x2C2;
    /* 0x2C3 */ u8 unk_0x2C3;
    /* 0x2C4 */ u8 unk_0x2C4[0xC4];
    /* 0x388 */ s32 unk_0x388;
    /* 0x38C */ s32 unk_0x38C;
    /* 0x390 */ f32 unk_0x390;
    /* 0x394 */ f32 unk_0x394;
    /* 0x398 */ f32 unk_0x398;
    /* 0x39C */ f32 unk_0x39C;
    /* 0x3A0 */ f32 unk_0x3A0;
    /* 0x3A4 */ f32 unk_0x3A4;
    /* 0x3A8 */ f32 unk_0x3A8;
    /* 0x3AC */ s32 unk_0x3AC;
    /* 0x3B0 */ u8 unk_0x3B0;
} UnkClass_80212800;

extern void* lbl_804A6270[]; /* vtable */
extern const f32 lbl_8053FAF8; /* 0.0f */
extern const f32 lbl_8053FB14;

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_80212800* fn_80212800(UnkClass_80212800* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A6270;
    self->unk_0x2A8 = 0;
    self->unk_0x2AC = 0;
    self->unk_0x2B0 = 0;
    self->unk_0x2B4 = 0;
    self->unk_0x2B8 = 0;
    self->unk_0x2BC = 0;
    self->unk_0x388 = -1;
    self->unk_0x38C = -1;
    self->unk_0x390 = lbl_8053FAF8;
    self->unk_0x394 = lbl_8053FAF8;
    self->unk_0x398 = lbl_8053FAF8;
    self->unk_0x39C = lbl_8053FAF8;
    self->unk_0x3A0 = lbl_8053FAF8;
    self->unk_0x3A4 = lbl_8053FAF8;
    self->unk_0x3A8 = lbl_8053FB14;
    self->unk_0x3AC = -1;
    self->unk_0x3B0 = 0;
    self->unk_0x2C2 = 0;
    self->unk_0x2C3 = 0;
    self->unk_0x2C1 = 0;
    return self;
}
