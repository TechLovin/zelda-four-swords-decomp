// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x60;
    /* 0x070 */ u8 unk_0x70[0x80 - 0x70];
    /* 0x080 */ UnkRect unk_0x80;
    /* 0x090 */ s32 mParams;
    /* 0x094 */ u8 unk_0x94[0x11F - 0x94];
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 unk_0x120[0x230 - 0x120];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250;
    /* 0x251 */ u8 unk_0x251;
    /* 0x252 */ u8 unk_0x252[0x2];
    /* 0x254 */ Vec3f mStartPos;
    /* 0x260 */ Vec3f mPlayerPos[4]; /* above each player */
    /* 0x290 */ s32 unk_0x290[4];
} UnkActor;

extern const f32 lbl_80543598; /* -1280.0f */
extern const f32 lbl_8054359C;
extern const f32 lbl_805435A0;
extern const f32 lbl_805435A4;
extern const f32 lbl_805435A8; /* height above the player */

s32 fn_8022EA0C(s32 index);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_803DA2F4(UnkActor* self) {
    s32 player;
    s32 i;

    self->unk_0x60.left = lbl_80543598;
    self->unk_0x60.top = lbl_80543598;
    self->unk_0x60.right = lbl_8054359C;
    self->unk_0x60.bottom = lbl_8054359C;
    self->unk_0x80.left = lbl_805435A0;
    self->unk_0x80.top = lbl_805435A0;
    self->unk_0x80.right = lbl_805435A4;
    self->unk_0x80.bottom = lbl_805435A4;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 1;
    for (i = 0; i < 4; i++) {
        self->unk_0x290[i] = 0;
    }
    self->unk_0x251 = 0;
    self->unk_0x11F = 1;
    if (self->mParams == 0) {
        player = fn_8022EA0C(0);
        if (player >= 0) {
            fn_8023DE58(player);
            Vec3f_copy(&self->mPos, fn_8023E724(player));
            self->mPos.y += lbl_805435A8;
            self->mLayer = fn_8023DE58(player);
        }
    }
    for (i = 0; i < 4; i++) {
        Vec3f_copy(&self->mPlayerPos[i], fn_8023E724(i));
        self->mPlayerPos[i].y += lbl_805435A8;
    }
    Vec3f_copy(&self->mStartPos, &self->mPos);
    if (self->mParams == 0) {
        self->unk_0x248 = 1;
        self->mState = 0;
    } else {
        self->mState = 5;
    }
}
