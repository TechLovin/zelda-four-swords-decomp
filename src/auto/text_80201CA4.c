// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80201CA4 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ u8 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x34];
    /* 0x274 */ u8 unk_0x274[0x28]; /* constructed by fn_801D267C */
} UnkClass_80201CA4;

extern void* lbl_8049DD68[]; /* vtable */
extern const f32 lbl_8053F830; /* 0.0f */

void* fn_8010E074(void* self); /* base class constructor */
void* fn_801D267C(void* self);

UnkClass_80201CA4* fn_80201CA4(UnkClass_80201CA4* self) {
    fn_8010E074(self);
    self->vtable = lbl_8049DD68;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = lbl_8053F830;
    self->unk_0x23C = lbl_8053F830;
    fn_801D267C(self->unk_0x274);
    return self;
}
