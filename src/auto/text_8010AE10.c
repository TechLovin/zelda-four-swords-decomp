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

/* Constructed by fn_8010AFC4. */
typedef struct UnkActor_8010AE10 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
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
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB8 - 0x94];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0x108 - 0xBC];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x11E - 0x10C];
    /* 0x11E */ u8 unk_0x11E;
    /* 0x11F */ u8 unk_0x11F[0x2FC - 0x11F];
    /* 0x2FC */ s32 unk_0x2FC;
    /* 0x300 */ u8 unk_0x300[0x310 - 0x300];
    /* 0x310 */ s32 unk_0x310; /* id of the 'LIMT' actor */
    /* 0x314 */ u8 unk_0x314[0x320 - 0x314];
    /* 0x320 */ s32 unk_0x320;
    /* 0x324 */ s32 unk_0x324;
    /* 0x328 */ u8 unk_0x328[0x33C - 0x328];
    /* 0x33C */ u8 anim[0x38]; /* AnimPlayer */
} UnkActor_8010AE10;

extern const AnimFrame* lbl_8049CE70[14];
extern const AnimFrame* lbl_8049CEA8[14];
extern const f32 lbl_8053C3E0;
extern const f32 lbl_8053C43C;
extern const f32 lbl_8053C440;

void fn_801F5938(UnkActor_8010AE10* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

void fn_8010AE10(UnkActor_8010AE10* self) {
    fn_801F5938(self);
    self->unk_0x320 = self->mParams & 0x1F;
    self->unk_0x324 = (self->mParams >> 4) & 0x1F;
    self->unk_0x2FC = (self->mParams >> 8) & 0xFF;
    self->unk_0x060 = lbl_8053C43C;
    self->unk_0x064 = lbl_8053C43C;
    self->unk_0x068 = lbl_8053C440;
    self->unk_0x06C = lbl_8053C440;
    self->unk_0x070 = lbl_8053C43C;
    self->unk_0x074 = lbl_8053C43C;
    self->unk_0x078 = lbl_8053C440;
    self->unk_0x07C = lbl_8053C440;
    self->unk_0x080 = lbl_8053C43C;
    self->unk_0x084 = lbl_8053C43C;
    self->unk_0x088 = lbl_8053C440;
    self->unk_0x08C = lbl_8053C440;
    self->unk_0x108 = 4;
    self->unk_0x0B8 = 2;
    self->unk_0x11E = 1;
    if (self->unk_0x320 == 0) {
        fn_801D2608((AnimPlayer*)self->anim, lbl_8049CEA8, 14);
    } else {
        fn_801D2608((AnimPlayer*)self->anim, lbl_8049CE70, 14);
    }
    fn_801D22DC((AnimPlayer*)self->anim, 2, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C3E0);
    fn_802D7440(fn_802D6A9C(), 0);
    self->unk_0x310 = fn_801F9484(fn_801F856C(), 'LIMT', self->mLayer, &self->mPos, 0, -1, -1);
}
