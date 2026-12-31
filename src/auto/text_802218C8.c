// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_802218C8 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x2A4];
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2B0 */ f32 unk_0x2B0;
    /* 0x2B4 */ f32 unk_0x2B4;
} UnkClass_802218C8;

extern void* lbl_804A6A00[]; /* vtable */
extern const f32 lbl_8053FE78;

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_802218C8* fn_802218C8(UnkClass_802218C8* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A6A00;
    self->unk_0x2A8 = 0;
    self->unk_0x2AC = 0;
    self->unk_0x2AD = 0;
    self->unk_0x2B0 = lbl_8053FE78;
    self->unk_0x2B4 = lbl_8053FE78;
    return self;
}
