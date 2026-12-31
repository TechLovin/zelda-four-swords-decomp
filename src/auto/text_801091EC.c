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

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct Actor {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f pos;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ u8 anim[0x268 - 0x230]; /* AnimPlayer, size unknown */
    /* 0x268 */ s32 animIndex;
    /* 0x26C */ u8 unk_0x26C[0x278 - 0x26C];
    /* 0x278 */ Vec3f unk_0x278;
} Actor;

extern const AnimFrame* lbl_8049CDA0[8];
extern const f32 lbl_8053C36C;
extern const f32 lbl_8053C370;
extern const f32 lbl_8053C374;
extern const f32 lbl_8053C378;

void fn_801F5938(Actor* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);

void fn_801091EC(Actor* self) {
    fn_801F5938(self);
    self->unk_0x60 = lbl_8053C36C;
    self->unk_0x64 = lbl_8053C36C;
    self->unk_0x68 = lbl_8053C370;
    self->unk_0x6C = lbl_8053C370;
    self->unk_0x80 = lbl_8053C36C;
    self->unk_0x84 = lbl_8053C36C;
    self->unk_0x88 = lbl_8053C370;
    self->unk_0x8C = lbl_8053C370;
    self->unk_0x108 = 0;
    self->animIndex = (u8)self->unk_0x90;
    self->unk_0x278.x = self->pos.x;
    self->unk_0x278.y = self->pos.y;
    self->unk_0x278.z = self->pos.z;
    self->unk_0x278.y -= lbl_8053C374;
    fn_801D2608((AnimPlayer*)self->anim, lbl_8049CDA0, 8);
    fn_801D22DC((AnimPlayer*)self->anim, self->animIndex, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C378);
}
