// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80201384 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
} UnkClass_80201384;

extern void* lbl_8049E500[]; /* vtable */
extern const f32 lbl_8053F830; /* 0.0f */

void* fn_8010E074(void* self); /* base class constructor */

UnkClass_80201384* fn_80201384(UnkClass_80201384* self) {
    fn_8010E074(self);
    self->vtable = lbl_8049E500;
    self->unk_0x230 = 0;
    self->unk_0x234 = lbl_8053F830;
    self->unk_0x238 = lbl_8053F830;
    self->unk_0x23C = 0;
    return self;
}
