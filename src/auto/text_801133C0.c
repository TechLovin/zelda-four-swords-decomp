// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 unk_0x090; /* packed parameters */
    /* 0x094 */ u8 unk_0x094[0x234 - 0x94];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x260 - 0x238];
    /* 0x260 */ u8 anim[1]; /* AnimPlayer, size unknown */
} Actor;

extern const AnimFrame* lbl_8049D710[12];
extern const f32 lbl_8053C628;

void fn_8010DF98(Actor* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);

void fn_801133C0(Actor* self) {
    fn_8010DF98(self);
    self->unk_0x234 = self->unk_0x090 & 0x1F;
    fn_801D2608((AnimPlayer*)self->anim, lbl_8049D710, 12);
    fn_801D22DC((AnimPlayer*)self->anim, 5, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C628);
}
