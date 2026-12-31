// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8021EDC0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
    /* 0x2B8 */ f32 unk_0x2B8;
    /* 0x2BC */ f32 unk_0x2BC;
    /* 0x2C0 */ f32 unk_0x2C0;
    /* 0x2C4 */ f32 unk_0x2C4;
    /* 0x2C8 */ f32 unk_0x2C8;
    /* 0x2CC */ f32 unk_0x2CC;
    /* 0x2D0 */ s32 unk_0x2D0;
    /* 0x2D4 */ s32 unk_0x2D4;
} UnkClass_8021EDC0;

extern void* lbl_804A6708[]; /* vtable */
extern const f32 lbl_8053FD58;
extern const f32 lbl_8053FD88;

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_8021EDC0* fn_8021EDC0(UnkClass_8021EDC0* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A6708;
    self->unk_0x2A8 = 0;
    self->unk_0x2AC = 0;
    self->unk_0x2AD = 0;
    self->unk_0x2B0 = 0;
    self->unk_0x2B4 = -1;
    self->unk_0x2B8 = lbl_8053FD88;
    self->unk_0x2BC = lbl_8053FD58;
    self->unk_0x2C0 = lbl_8053FD58;
    self->unk_0x2C4 = lbl_8053FD58;
    self->unk_0x2C8 = lbl_8053FD58;
    self->unk_0x2CC = lbl_8053FD58;
    self->unk_0x2D0 = 0;
    self->unk_0x2D4 = 0;
    return self;
}
