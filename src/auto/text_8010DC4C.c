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
    /* 0x000 */ u8 unk_0x0[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 unk_0x90[0x108 - 0x90];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ u8 anim[1]; /* AnimPlayer, size unknown */
} Actor;

extern const AnimFrame* lbl_80539EF0[1];
extern const f32 lbl_8053C504;
extern const f32 lbl_8053C508;
extern const f32 lbl_8053C50C;

void fn_801F5938(Actor* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);

void fn_8010DC4C(Actor* self) {
    fn_801F5938(self);
    self->unk_0x60 = lbl_8053C504;
    self->unk_0x64 = lbl_8053C504;
    self->unk_0x68 = lbl_8053C508;
    self->unk_0x6C = lbl_8053C508;
    self->unk_0x80 = lbl_8053C50C;
    self->unk_0x84 = lbl_8053C50C;
    self->unk_0x88 = lbl_8053C50C;
    self->unk_0x8C = lbl_8053C50C;
    self->unk_0x108 = 0;
    fn_801D2608((AnimPlayer*)self->anim, lbl_80539EF0, 1);
    fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C50C);
}
