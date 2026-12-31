// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Destroyed by fn_8010BF7C. */
typedef struct UnkObject_8010C00C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x4];
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x28]; /* constructed by fn_801D267C */
    /* 0x26C */ u8 unk_0x26C[0x10];
    /* 0x27C */ void* unk_0x27C;
} UnkObject_8010C00C;

extern u8 lbl_8049CFC8[]; /* vtable */
extern const f32 lbl_8053C478; /* 1.0f */

void* fn_801F5AE0(void* self); /* base constructor */
void* fn_801D267C(void* self);

UnkObject_8010C00C* fn_8010C00C(UnkObject_8010C00C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049CFC8;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x240 = lbl_8053C478;
    fn_801D267C(self->unk_0x244);
    self->unk_0x27C = NULL;
    return self;
}
