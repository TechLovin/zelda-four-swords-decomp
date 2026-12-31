// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x54];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ f32 unk_0x070;
    /* 0x074 */ f32 unk_0x074;
    /* 0x078 */ f32 unk_0x078;
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xB8 - 0xB4];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ s32 unk_0x0BC;
    /* 0x0C0 */ u8 unk_0x0C0[0x118 - 0xC0];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x230 - 0x11C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 anim[1]; /* AnimPlayer, size unknown */
} Actor;

extern const AnimFrame* lbl_80539F28[1];
extern const f32 lbl_8053C8B8;
extern const f32 lbl_8053C8C0;
extern const f32 lbl_8053C8DC;
extern const f32 lbl_8053C8E0;
extern const f32 lbl_8053C8E4;
extern const f32 lbl_8053C8E8;
extern const f32 lbl_8053C8EC;
extern const f32 lbl_8053C8F0;

void fn_801F5938(Actor* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void fn_8011E4FC(Actor* self) {
    fn_801F5938(self);
    self->unk_0x230 = self->mParams & 0xF;
    self->unk_0x238 = (self->mParams >> 4) & 0xF;
    self->unk_0x23C = (self->mParams >> 8) & 0xFF;
    switch (self->unk_0x230) {
        case 1:
            self->unk_0x240 = lbl_8053C8C0;
            Vec3f_set(&self->mScale, self->unk_0x240, self->unk_0x240, self->unk_0x240);
            self->unk_0x060 = lbl_8053C8DC;
            self->unk_0x064 = lbl_8053C8DC;
            self->unk_0x068 = lbl_8053C8E0;
            self->unk_0x06C = lbl_8053C8E0;
            self->unk_0x080 = lbl_8053C8E4;
            self->unk_0x084 = lbl_8053C8E4;
            self->unk_0x088 = lbl_8053C8E8;
            self->unk_0x08C = lbl_8053C8E8;
            break;
        case 0:
        default:
            self->unk_0x060 = lbl_8053C8EC;
            self->unk_0x064 = lbl_8053C8EC;
            self->unk_0x068 = lbl_8053C8F0;
            self->unk_0x06C = lbl_8053C8F0;
            self->unk_0x080 = lbl_8053C8DC;
            self->unk_0x084 = lbl_8053C8DC;
            self->unk_0x088 = lbl_8053C8E0;
            self->unk_0x08C = lbl_8053C8E0;
            break;
    }
    self->unk_0x070 = self->unk_0x060;
    self->unk_0x074 = self->unk_0x064;
    self->unk_0x078 = self->unk_0x068;
    self->unk_0x07C = self->unk_0x06C;
    self->unk_0x0B8 = 1;
    self->unk_0x0B0 = 0x06040304;
    self->unk_0x118 = 0;
    self->unk_0x0BC = 3;
    fn_801D2608((AnimPlayer*)self->anim, lbl_80539F28, 1);
    fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C8B8);
}
