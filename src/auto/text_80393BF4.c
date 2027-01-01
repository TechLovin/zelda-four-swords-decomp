// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x0[0x1F4];
    /* 0x1F4 */ u16 unk_0x1F4[4]; /* one per player */
} UnkStruct_80529DEC;

typedef struct UnkStruct_80393BF4 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x24];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x48[0x48];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x88];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x113];
    /* 0x230 */ s32 mTimer;
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 mPlayer;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ f32 unk_0x248;
    /* 0x24C */ f32 unk_0x24C;
} UnkStruct_80393BF4;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_805431BC; /* 0.0f */
extern const f32 lbl_805431C0; /* -1.0f */
extern const f32 lbl_805431C4; /* 32.0f */
extern const f32 lbl_805431C8; /* 24.0f */
extern const f32 lbl_805431CC; /* -0.2f */

void fn_801F0D20(UnkStruct_80393BF4* self, u32 soundId);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_802DE814(void);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_80393BF4(UnkStruct_80393BF4* self) {
    self->unk_0x23C = (u16)self->mParams;
    self->mPlayer = (u8)(self->mParams >> 16);
    self->mType = self->mParams >> 24;
    self->unk_0x248 = self->mPos.x - fn_8023E724(self->mPlayer)->x;
    self->unk_0x24C = self->mPos.y - fn_8023E724(self->mPlayer)->y - lbl_805431C8;
    self->unk_0x240 = self->unk_0x23C;
    self->unk_0x244 = lbl_80529DEC.unk_0x1F4[self->mPlayer];

    if (self->mType == 0 || self->mType == 4) {
        if (lbl_8053AAF8->unk_0x7F == 0 || fn_802DE814()) {
            self->unk_0x11C = 0;
        }
        if (self->unk_0x23C == 0) {
            self->unk_0x11C = 0;
        } else if (self->unk_0x23C >= 100) {
            self->unk_0x23C = 100;
        }
        if (self->mType == 0) {
            Vec3f_set(&self->mVelocity, lbl_805431BC, lbl_805431CC, lbl_805431BC);
        } else {
            Vec3f_set(&self->mVelocity, lbl_805431BC, lbl_805431BC, lbl_805431BC);
        }
        self->mTimer = 90;
        lbl_80529DEC.unk_0x1F4[self->mPlayer] = self->unk_0x240;
    } else if (self->mType == 1) {
        Vec3f_set(&self->mVelocity, lbl_805431BC, lbl_805431C0, lbl_805431BC);
        self->mTimer = 90;
        fn_801F0D20(self, 0x41);
    } else if (self->mType == 2) {
        if (self->unk_0x23C >= 12) {
            self->unk_0x11C = 0;
        }
        Vec3f_set(&self->mVelocity, lbl_805431BC, lbl_805431CC, lbl_805431BC);
        self->mTimer = 90;
    } else if (self->mType == 3) {
        self->mTimer = 599;
        Vec3f_set(&self->mPos, fn_8023E724(self->mPlayer)->x, fn_8023E724(self->mPlayer)->y - lbl_805431C4,
                  fn_8023E724(self->mPlayer)->z);
    } else if (self->mType == 5) {
        self->mTimer = 419;
        Vec3f_set(&self->mPos, fn_8023E724(self->mPlayer)->x, fn_8023E724(self->mPlayer)->y - lbl_805431C4,
                  fn_8023E724(self->mPlayer)->z);
    } else if (self->mType == 6) {
        self->mTimer = 299;
        Vec3f_set(&self->mPos, fn_8023E724(self->mPlayer)->x, fn_8023E724(self->mPlayer)->y - lbl_805431C4,
                  fn_8023E724(self->mPlayer)->z);
    } else if (self->mType == 7) {
        self->mTimer = 179;
        Vec3f_set(&self->mPos, fn_8023E724(self->mPlayer)->x, fn_8023E724(self->mPlayer)->y - lbl_805431C4,
                  fn_8023E724(self->mPlayer)->z);
    }
}
