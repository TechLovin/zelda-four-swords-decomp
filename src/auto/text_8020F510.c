// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8020F510 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ f32 unk_0x2A8;
    /* 0x2AC */ f32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ f32 unk_0x2B4;
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ s32 unk_0x2BC;
    /* 0x2C0 */ s32 unk_0x2C0;
} UnkClass_8020F510;

extern void* lbl_804A6004[]; /* vtable */
extern const f32 lbl_8053FA2C; /* 0.0f */

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_8020F510* fn_8020F510(UnkClass_8020F510* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A6004;
    self->unk_0x2A8 = lbl_8053FA2C;
    self->unk_0x2AC = lbl_8053FA2C;
    self->unk_0x2B0 = 0;
    self->unk_0x2B4 = lbl_8053FA2C;
    self->unk_0x2B8 = -1;
    self->unk_0x2BC = 0;
    self->unk_0x2C0 = -1;
    return self;
}
