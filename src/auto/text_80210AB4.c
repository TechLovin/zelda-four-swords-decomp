// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80210AB4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4];
    /* 0x2A8 */ f32 unk_0x2A8;
} UnkClass_80210AB4;

extern u8 lbl_804A61C8[]; /* vtable */
extern const f32 lbl_8053FAC0; /* 0.0f */

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_80210AB4* fn_80210AB4(UnkClass_80210AB4* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A61C8;
    self->unk_0x2A8 = lbl_8053FAC0;
    return self;
}
