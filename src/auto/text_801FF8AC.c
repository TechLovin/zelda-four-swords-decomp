// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_801FF8AC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x28]; /* constructed by fn_801D267C */
    /* 0x268 */ u8 unk_0x268[0x10];
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
} UnkObject_801FF8AC;

extern u8 lbl_8049ED30[]; /* vtable */
extern const f32 lbl_8053F830; /* 0.0f */

void* fn_801F5AE0(void* self); /* base constructor */
void* fn_801D267C(void* self);

UnkObject_801FF8AC* fn_801FF8AC(UnkObject_801FF8AC* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049ED30;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = -1;
    self->unk_0x23C = lbl_8053F830;
    fn_801D267C(self->unk_0x240);
    self->unk_0x278 = 0;
    self->unk_0x27C = 0;
    return self;
}
