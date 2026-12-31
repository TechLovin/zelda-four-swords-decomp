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
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u8 unk_0x090[0x108 - 0x90];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x238 - 0x10C];
    /* 0x238 */ u8 anim[1]; /* AnimPlayer, size unknown */
} Actor;

extern const AnimFrame* lbl_80539ED8[1];
extern const f32 lbl_8053C31C;
extern const f32 lbl_8053C320;
extern const f32 lbl_8053C324;

void fn_801F5938(void);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);

void fn_80108764(Actor* self) {
    fn_801F5938();
    self->unk_0x060 = lbl_8053C31C;
    self->unk_0x064 = lbl_8053C31C;
    self->unk_0x068 = lbl_8053C320;
    self->unk_0x06C = lbl_8053C320;
    self->unk_0x080 = lbl_8053C324;
    self->unk_0x084 = lbl_8053C324;
    self->unk_0x088 = lbl_8053C324;
    self->unk_0x08C = lbl_8053C324;
    self->unk_0x108 = 0;
    fn_801D2608((AnimPlayer*)self->anim, lbl_80539ED8, 1);
    fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C324);
}
