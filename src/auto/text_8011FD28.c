// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8011FD28 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
} UnkClass_8011FD28;

extern void* lbl_8049DEE8[]; /* vtable */

void* fn_801F5AE0(void* self); /* base class constructor */

UnkClass_8011FD28* fn_8011FD28(UnkClass_8011FD28* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049DEE8;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x241 = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    return self;
}
