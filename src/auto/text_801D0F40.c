// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801D0F40 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270[0x38]; /* AnimPlayer, constructed by fn_801D267C */
} UnkActor_801D0F40;

extern u8 lbl_804A4808[]; /* vtable */
extern const f32 lbl_8053EFC4; /* 0.0f */
extern const f32 lbl_8053EFD0;
extern const f32 lbl_8053F014;

void* fn_801F5AE0(void* self); /* base class constructor */
void* fn_801D267C(void* self);

UnkActor_801D0F40* fn_801D0F40(UnkActor_801D0F40* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A4808;
    self->unk_0x230 = 0;
    self->unk_0x234 = lbl_8053EFC4;
    self->unk_0x238 = lbl_8053EFC4;
    self->unk_0x23C = lbl_8053EFC4;
    self->unk_0x240 = 0;
    self->unk_0x244 = 8;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = lbl_8053EFC4;
    self->unk_0x258 = lbl_8053EFC4;
    self->unk_0x25C = lbl_8053EFD0;
    self->unk_0x260 = lbl_8053F014;
    self->unk_0x264 = lbl_8053EFC4;
    self->unk_0x268 = lbl_8053EFC4;
    self->unk_0x26C = lbl_8053EFC4;
    fn_801D267C(self->unk_0x270);
    return self;
}
