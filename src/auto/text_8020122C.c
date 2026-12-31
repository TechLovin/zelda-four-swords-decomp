// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8020122C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x38];
    /* 0x280 */ s32 unk_0x280;
} UnkClass_8020122C;

extern void* lbl_8049E5B8[]; /* vtable */

void* fn_801F5AE0(void* self); /* base class constructor */

UnkClass_8020122C* fn_8020122C(UnkClass_8020122C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049E5B8;
    self->unk_0x230 = 1;
    self->unk_0x234 = 4;
    self->unk_0x238 = 0;
    self->unk_0x23C = -1;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x280 = 0;
    return self;
}
