// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;
typedef struct UnkEffect UnkEffect;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

typedef struct UnkActor_8013416C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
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
    /* 0x090 */ u32 mParams; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x234 - 0x94];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x240 - 0x238];
    /* 0x240 */ u8 anim[0x278 - 0x240]; /* AnimPlayer */
    /* 0x278 */ UnkEffect* unk_0x278;
    /* 0x27C */ UnkEffect* unk_0x27C;
} UnkActor_8013416C;

extern const AnimFrame* lbl_80539F50[1];
extern const f32 lbl_8053CD30;
extern const f32 lbl_8053CD34;
extern const f32 lbl_8053CD48;
extern const f32 lbl_8053CD4C;

void fn_801F5938(UnkActor_8013416C* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_8013416C(UnkActor_8013416C* self) {
    fn_801F5938(self);
    self->unk_0x234 = self->mParams & 0x1F;
    self->unk_0x060 = lbl_8053CD48;
    self->unk_0x064 = lbl_8053CD48;
    self->unk_0x068 = lbl_8053CD4C;
    self->unk_0x06C = lbl_8053CD4C;
    self->unk_0x070 = self->unk_0x060;
    self->unk_0x074 = self->unk_0x064;
    self->unk_0x078 = self->unk_0x068;
    self->unk_0x07C = self->unk_0x06C;
    self->unk_0x080 = self->unk_0x060;
    self->unk_0x084 = self->unk_0x064;
    self->unk_0x088 = self->unk_0x068;
    self->unk_0x08C = self->unk_0x06C;
    fn_801D2608((AnimPlayer*)self->anim, lbl_80539F50, 1);
    fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053CD34);
    if (self->unk_0x278 == NULL) {
        self->unk_0x278 = fn_8013CC50(self->mLayer, &self->mPos, 0x32C, 0, 0, NULL, NULL, 1, lbl_8053CD30);
    }
    if (self->unk_0x27C == NULL) {
        self->unk_0x27C = fn_8013CC50(self->mLayer, &self->mPos, 0x183, 0, 0, NULL, NULL, 1, lbl_8053CD30);
    }
}
