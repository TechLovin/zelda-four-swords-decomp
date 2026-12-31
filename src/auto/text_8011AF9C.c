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
    /* 0x094 */ u8 unk_0x094[0x238 - 0x94];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x25C - 0x240];
    /* 0x25C */ u8 anim[1]; /* AnimPlayer, size unknown */
} Actor;

extern const AnimFrame* lbl_80539F18[1];
extern const f32 lbl_8053C7D0;

void fn_8010DF98(Actor* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);

void fn_8011AF9C(Actor* self) {
    fn_8010DF98(self);
    self->unk_0x238 = self->unk_0x090 & 0xF;
    self->unk_0x23C = (self->unk_0x090 >> 4) & 0xF;
    fn_801D2608((AnimPlayer*)self->anim, lbl_80539F18, 1);
    fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C7D0);
    fn_802D7440(fn_802D6A9C(), 0);
}
