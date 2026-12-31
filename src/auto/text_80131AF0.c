// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80131AF0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C];   /* base class, built by fn_801F5AE0 */
    /* 0x230 */ u8 unk_0x230[0x38]; /* AnimPlayer, constructed by fn_801D267C */
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ f32 unk_0x27C;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
    /* 0x290 */ f32 unk_0x290;
    /* 0x294 */ f32 unk_0x294;
    /* 0x298 */ f32 unk_0x298;
} UnkActor_80131AF0;

extern u8 lbl_8049EAE0[];      /* vtable */
extern const f32 lbl_8053CCA0; /* 0.0f */

void* fn_801F5AE0(void* self); /* base constructor */
void* fn_801D267C(void* self);

UnkActor_80131AF0* fn_80131AF0(UnkActor_80131AF0* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049EAE0;
    fn_801D267C(self->unk_0x230);
    self->unk_0x268 = 0;
    self->unk_0x26C = -1;
    self->unk_0x270 = 0;
    self->unk_0x274 = 0;
    self->unk_0x278 = 0;
    self->unk_0x27C = lbl_8053CCA0;
    self->unk_0x280 = lbl_8053CCA0;
    self->unk_0x284 = lbl_8053CCA0;
    self->unk_0x288 = lbl_8053CCA0;
    self->unk_0x28C = lbl_8053CCA0;
    self->unk_0x290 = lbl_8053CCA0;
    self->unk_0x294 = lbl_8053CCA0;
    self->unk_0x298 = lbl_8053CCA0;
    return self;
}
