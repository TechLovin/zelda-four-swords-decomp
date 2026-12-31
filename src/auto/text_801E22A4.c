// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801E22A4 {
    /* 0x000 */ const void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ s32 unk_0x2BC;
    /* 0x2C0 */ s32 unk_0x2C0;
    /* 0x2C4 */ f32 unk_0x2C4;
    /* 0x2C8 */ f32 unk_0x2C8;
    /* 0x2CC */ s16 unk_0x2CC;
    /* 0x2CE */ s16 unk_0x2CE;
    /* 0x2D0 */ s32 unk_0x2D0;
} UnkClass_801E22A4;

extern const u32 lbl_804A51E4[]; /* vtable */
extern const f32 lbl_8053F480;

void* fn_801D0F40(void* self); /* base class constructor */

UnkClass_801E22A4* fn_801E22A4(UnkClass_801E22A4* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A51E4;
    self->unk_0x2A8 = -1;
    self->unk_0x2AC = -1;
    self->unk_0x2B0 = -1;
    self->unk_0x2B4 = -1;
    self->unk_0x2B8 = -1;
    self->unk_0x2BC = -1;
    self->unk_0x2C0 = 0;
    self->unk_0x2C4 = lbl_8053F480;
    self->unk_0x2C8 = lbl_8053F480;
    self->unk_0x2CC = 0;
    self->unk_0x2CE = 0;
    self->unk_0x2D0 = -1;
    return self;
}
