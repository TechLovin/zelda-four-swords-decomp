// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_8011E6E0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x28]; /* constructed by fn_801D267C */
    /* 0x26C */ u8 unk_0x26C[0x10];
    /* 0x27C */ void* unk_0x27C;
} UnkObject_8011E6E0;

extern u8 lbl_8049DE18[]; /* vtable */
extern const f32 lbl_8053C8BC;

void* fn_801F5AE0(void* self); /* base constructor */
void* fn_801D267C(void* self);

UnkObject_8011E6E0* fn_8011E6E0(UnkObject_8011E6E0* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049DE18;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = lbl_8053C8BC;
    fn_801D267C(self->unk_0x244);
    self->unk_0x27C = NULL;
    return self;
}
