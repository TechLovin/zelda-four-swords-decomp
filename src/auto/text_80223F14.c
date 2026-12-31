// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

typedef struct UnkActor80223F14 {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x9C[0x230 - 0x9C];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ u8 anim[1]; /* AnimPlayer, size unknown */
} UnkActor80223F14;

extern const f32 lbl_8053FF1C;

void fn_802217C8(UnkActor80223F14* self);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);

void fn_80223F14(UnkActor80223F14* self) {
    fn_802217C8(self);
    self->unk_0x98 = self->unk_0x90 & 3;
    self->unk_0x230 &= ~0x100;
    self->unk_0x248 = 4;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053FF1C;
    self->unk_0x258 = lbl_8053FF1C;
    fn_801D22DC((AnimPlayer*)self->anim, 2, 0, 0);
}
