// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8012D848 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
} UnkClass_8012D848;

extern void* lbl_8049E7F0[]; /* vtable */

void* fn_801F5AE0(void* self); /* base class constructor */

UnkClass_8012D848* fn_8012D848(UnkClass_8012D848* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049E7F0;
    self->unk_0x230 = 0;
    self->unk_0x231 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    return self;
}
