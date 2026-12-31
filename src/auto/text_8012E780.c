// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8012E780 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
} UnkClass_8012E780;

extern void* lbl_8049E8A0[]; /* vtable */
extern const f32 lbl_8053CC3C; /* 1.0f */

void* fn_801F5AE0(void* self); /* base class constructor */

UnkClass_8012E780* fn_8012E780(UnkClass_8012E780* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049E8A0;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = lbl_8053CC3C;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    return self;
}
