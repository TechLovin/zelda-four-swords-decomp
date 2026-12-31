// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8011CC2C {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_8010E074 */
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ f32 unk_0x244;
    /* 0x248 */ f32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x4];
    /* 0x250 */ f32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
} UnkClass_8011CC2C;

extern void* lbl_8049DB90[]; /* vtable */
extern const f32 lbl_8053C7D8;

void* fn_8010E074(void* self); /* base class constructor */

UnkClass_8011CC2C* fn_8011CC2C(UnkClass_8011CC2C* self) {
    fn_8010E074(self);
    self->vtable = lbl_8049DB90;
    self->unk_0x230 = 1;
    self->unk_0x231 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = lbl_8053C7D8;
    self->unk_0x248 = lbl_8053C7D8;
    self->unk_0x254 = lbl_8053C7D8;
    self->unk_0x250 = lbl_8053C7D8;
    self->unk_0x25C = lbl_8053C7D8;
    self->unk_0x258 = lbl_8053C7D8;
    return self;
}
