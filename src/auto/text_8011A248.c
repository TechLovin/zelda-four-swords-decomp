// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8011A248 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238;
    /* 0x239 */ u8 unk_0x239;
} UnkClass_8011A248;

extern void* lbl_8049DAD8[]; /* vtable */

void* fn_801F5AE0(void* self); /* base class constructor */

UnkClass_8011A248* fn_8011A248(UnkClass_8011A248* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049DAD8;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x239 = 0;
    return self;
}
