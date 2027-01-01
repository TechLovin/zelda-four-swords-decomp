// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Rect2f {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect2f; // size 0x10

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

// Sprite indices of an enemy type.
typedef struct UnkSpriteTables_80471BB8 {
    /* 0x0 */ s32 (*unk_0x0)[4];
    /* 0x4 */ s32 (*unk_0x4)[4];
    /* 0x8 */ s32 (*unk_0x8)[4];
    /* 0xC */ s32 (*unk_0xC)[4];
} UnkSpriteTables_80471BB8;

/* same actor as fn_80337A08 */
typedef struct UnkActor_80338570 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x3C - 0x30];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Rect2f unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ Rect2f unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x194 - 0x10C];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ s32 mMoveType;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 mTimer; // frames until the next look at the player
    /* 0x248 */ s32 mDirection;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 mType;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258; // signed x distance to the target, in tiles
    /* 0x25C */ s32 unk_0x25C; // signed y distance to the target, in tiles
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268;
    /* 0x26C */ Vec3f unk_0x26C;
    /* 0x278 */ Vec3f mTargetPos;
} UnkActor_80338570;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const UnkSpriteTables_80471BB8 lbl_80471BB8[];
extern const f32 lbl_8054205C; /* 1.0f */
extern const f32 lbl_80542078; /* 0.0f */
extern const f32 lbl_80542088;
extern const f32 lbl_8054208C;
extern const f32 lbl_80542090;
extern const f32 lbl_80542094;
extern const f32 lbl_80542098;

u8 fn_801F6758(f32 margin, const Vec3f* pos, s32 layer); /* outside the layer's box */
void fn_80337A08(UnkActor_80338570* self);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    register const __vec2x32float__* srcXY = (const __vec2x32float__*)src;
    register __vec2x32float__* dstXY = (__vec2x32float__*)dst;
    register __vec2x32float__ xy = *srcXY;
    register f32 z = src->z;

    *dstXY = xy;
    dst->z = z;
}

static inline void Rect2f_set(Rect2f* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8054205C;
}

void fn_80338570(UnkActor_80338570* self) {
    self->mMoveType = 0;
    self->unk_0x0B0 = 0;
    Vec3f_set(&self->mVelocity, lbl_80542078, lbl_80542078, lbl_80542078);
    self->unk_0x108 = 10000;
    self->unk_0x23C = 0;
    Vec3f_copy(&self->unk_0x26C, &self->unk_0x024);
    self->mPos.x += (s32)(lbl_80542088 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) - 3;
    self->mPos.y += (s32)(lbl_80542088 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) - 3;
    Vec3f_copy(&self->unk_0x024, &self->mPos);
    self->unk_0x238 = 0;
    self->unk_0x234 = 0;
    self->mTimer = 0;
    self->mDirection = 3;

    self->unk_0x258 = (self->mParams >> 22) & 7;
    if ((self->mParams >> 25) & 1) {
        self->unk_0x258 = -self->unk_0x258;
    }
    self->mTargetPos.x = self->unk_0x024.x + lbl_8054208C * self->unk_0x258;

    self->unk_0x25C = (self->mParams >> 18) & 7;
    if ((self->mParams >> 21) & 1) {
        self->unk_0x25C = -self->unk_0x25C;
    }
    self->mTargetPos.y = self->unk_0x024.y + lbl_8054208C * self->unk_0x25C;
    self->mTargetPos.z = lbl_80542078;

    self->unk_0x24C = -1;
    self->unk_0x264 = (self->mParams & 0xFFF) + 299;
    self->mType = (self->mParams >> 12) & 0xF;
    self->unk_0x240 = 0;
    self->unk_0x260 = lbl_80542078;
    self->unk_0x254 = 1;
    self->unk_0x268 = (self->mParams >> 26) & 1;
    if (self->unk_0x268 == 1) {
        self->mMoveType = 2;
        self->unk_0x254 = 0;
        if (!fn_801F6758(lbl_80542078, &self->mTargetPos, self->mLayer)) {
            self->mMoveType = 1;
            Vec3f_copy(&self->mPos, &self->mTargetPos);
        }
    }

    fn_80337A08(self);
    switch (self->mType) {
        case 2:
            Rect2f_set(&self->unk_0x080, lbl_80542090, lbl_80542090, lbl_8054208C, lbl_80542094);
            Rect2f_set(&self->unk_0x060, lbl_80542090, lbl_80542090, lbl_8054208C, lbl_80542094);
            self->unk_0x234 = lbl_80471BB8[self->mType].unk_0x0[0][0];
            break;
        default:
            Rect2f_set(&self->unk_0x080, lbl_80542098, lbl_80542098, lbl_80542094, lbl_80542094);
            Rect2f_set(&self->unk_0x060, lbl_80542098, lbl_80542098, lbl_80542094, lbl_80542094);
            self->unk_0x234 = lbl_80471BB8[self->mType].unk_0x0[0][0];
            break;
    }
    self->unk_0x194 = 1;
}
