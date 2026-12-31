// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

typedef struct UnkActor80220BD0 {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x9C[0x248 - 0x9C];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ u8 anim[0x2B8 - 0x270];
    /* 0x2B8 */ s32 unk_0x2B8;
} UnkActor80220BD0;

extern const f32 lbl_8053FE18; /* 0.0f */

void fn_802217C8(UnkActor80220BD0* self);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);

void fn_80220BD0(UnkActor80220BD0* self) {
    fn_802217C8(self);
    self->unk_0x2B8 = self->unk_0x90 & 3;
    self->unk_0x98 = 2;
    self->unk_0x248 = 3;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053FE18;
    self->unk_0x258 = lbl_8053FE18;
    fn_801D22DC((AnimPlayer*)self->anim, 2, 0, 0);
}
