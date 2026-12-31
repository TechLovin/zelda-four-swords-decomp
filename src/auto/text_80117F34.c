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
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC;
} UnkScene;

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x250 - 0x8];
    /* 0x250 */ u8 anim[0x2A8 - 0x250]; /* AnimPlayer, size unknown */
    /* 0x2A8 */ s32 unk_0x2A8; /* what fn_8013CC50 returns */
} Actor;

extern const AnimFrame* lbl_8049DA00[3];
extern const f32 lbl_8053C750; /* 0.5f */
extern const f32 lbl_8053C754;
extern const f32 lbl_8053C75C;

UnkScene* fn_802D6A9C(void);
void fn_8010DF98(Actor* self);
s32 fn_8013CC50(s32 layer, Vec3f* pos, s32 id, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 scale);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);

/* same formula as fn_80154528 */
static inline void UnkBox_getCenter(const UnkBox* box, f32* x, f32* y) {
    f32 x1 = box->right;
    f32 y1 = box->bottom;
    f32 y0 = box->top;
    f32 x0 = box->left;

    *x = 0.5f * (x0 - x1) + x1;
    *y = 0.5f * (y0 - y1) + y1;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_80117F34(Actor* self) {
    Vec3f pos;
    UnkBox box;

    fn_8010DF98(self);
    fn_801D2608((AnimPlayer*)self->anim, lbl_8049DA00, 3);
    fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, 0.0f);
    box = fn_802D6A9C()->unk_0xCC;
    pos.z = 0.0f;
    pos.x = 0.5f * (box.left - box.right) + box.right;
    pos.y = 0.5f * (box.top - box.bottom) + box.bottom;
    self->unk_0x2A8 = fn_8013CC50(self->mLayer, &pos, 0x33E, 0, 0, 0, 0, 1, 1.0f);
}
