// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0xB4 - 0x80];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
} UnkStruct_80529DEC; // only the start is known

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
} UnkScene; // only the start is known

/* same actor as in text_80170008.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams; // spawn parameters
    /* 0x094 */ u16 mType;
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xBC - 0xB4];
    /* 0x0BC */ s32 unk_0x0BC;
    /* 0x0C0 */ u8 unk_0x0C0[0x108 - 0xC0];
    /* 0x108 */ s32 mHealth;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x1A8 - 0x11C];
    /* 0x1A8 */ u8 unk_0x1A8;
    /* 0x1A9 */ u8 unk_0x1A9[0x230 - 0x1A9];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 mFrame; // sprite index, from 0x7F
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 mMaxHealth;
    /* 0x26C */ s32 unk_0x26C; // id of the 'SLR3' actor
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ u8 mPalette;
    /* 0x278 */ f32 mRotationY;
    /* 0x27C */ f32 mScale;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ Vec3f unk_0x290;
    /* 0x29C */ Vec3f mBodyPos[10];
    /* 0x314 */ Vec3f mTailPos;
    /* 0x320 */ u8 unk_0x320[0x32C - 0x320];
    /* 0x32C */ Vec3f mHomePos;
} UnkActor;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80;     /* sound object */
extern const f32 lbl_8053DA10; /* 0.0f */
extern const f32 lbl_8053DA14; /* 1.0f */
extern const f32 lbl_8053DA28;
extern const f32 lbl_8053DA34;
extern const f32 lbl_8053DA3C;
extern const f32 lbl_8053DA40;
extern const f32 lbl_8053DA48;
extern const f32 lbl_8053DA70;
extern const f32 lbl_8053DA74;
extern const f32 lbl_8053DA88;

void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
UnkScene* fn_802D6A9C(void);
u8 fn_802DE814(void);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053DA14;
}

static inline s32 getUnk118(const UnkStruct_80529DEC* self) {
    return self->unk_0x118;
}

static inline s32 getUnk11C(const UnkStruct_80529DEC* self) {
    return self->unk_0x11C;
}

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Vec3f_copy(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(const __vec2x32float__*)&other->x;
    self->z = other->z;
}

void fn_80171AF8(UnkActor* self) {
    self->mType = self->mParams & 0xFF;
    self->unk_0x270 = (self->mParams >> 8) & 1;
    UnkBox_set(&self->unk_0x060, lbl_8053DA70, lbl_8053DA70, lbl_8053DA74, lbl_8053DA74);
    UnkBox_set(&self->unk_0x080, lbl_8053DA70, lbl_8053DA70, lbl_8053DA74, lbl_8053DA74);
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    Vec3f_copy(&self->mBodyPos[0], &self->mPos);
    Vec3f_copy(&self->mBodyPos[1], &self->mPos);
    Vec3f_copy(&self->mBodyPos[2], &self->mPos);
    Vec3f_copy(&self->mBodyPos[3], &self->mPos);
    Vec3f_copy(&self->mBodyPos[4], &self->mPos);
    Vec3f_copy(&self->mBodyPos[5], &self->mPos);
    Vec3f_copy(&self->mBodyPos[6], &self->mPos);
    Vec3f_copy(&self->mBodyPos[7], &self->mPos);
    Vec3f_copy(&self->mBodyPos[8], &self->mPos);
    Vec3f_copy(&self->mBodyPos[9], &self->mPos);
    Vec3f_copy(&self->mTailPos, &self->mPos);
    self->unk_0x290.x = self->unk_0x290.y = self->unk_0x290.z = lbl_8053DA10;
    self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_8053DA10;
    self->unk_0x280 = lbl_8053DA34;
    self->mRotationY = lbl_8053DA10;
    self->mScale = lbl_8053DA88;
    self->unk_0x0B0 = 0x0A002204;
    self->unk_0x0BC = 3;
    self->unk_0x28C = 0;
    self->unk_0x264 = 0;
    if (fn_802DE814() == 1) {
        self->mHealth = 16;
    }
    if (getUnk118(&lbl_80529DEC) == 0 && getUnk11C(&lbl_80529DEC) == 3) {
        self->mHealth = 24;
    }
    self->mMaxHealth = self->mHealth;
    self->mFrame = 0;
    self->unk_0x284 = lbl_8053DA10;
    self->unk_0x288 = lbl_8053DA40;
    self->unk_0x118 = 0x10;
    self->mHomePos.x = self->mPos.x;
    self->mHomePos.y = self->mPos.y;
    self->mHomePos.z = self->mPos.z;
    if (getUnk118(&lbl_80529DEC) == 0 && getUnk11C(&lbl_80529DEC) == 3 && fn_802D6A9C()->unk_0x18 == 3 &&
        fn_802D6A9C()->unk_0x14 == 1) {
        self->unk_0x244 = 100;
    }
    self->unk_0x260 = 0;
    self->unk_0x25C = 0;
    self->mDirection = 2;
    self->unk_0x250 = 1150;
    self->unk_0x23C = (s32)(lbl_8053DA3C * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 100;
    self->mPalette = 8;
    self->unk_0x26C = 0;
    self->unk_0x230 = 0;

    switch (self->mType) {
        case 0:
            self->unk_0x250 = 400;
            break;
        case 3:
            self->mPalette = 6;
            self->unk_0x23C = (s32)(lbl_8053DA48 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 50;
            self->unk_0x250 = 100;
            self->mScale = lbl_8053DA14;
            self->unk_0x288 = lbl_8053DA28;
            self->unk_0x230 = 2;
            break;
        case 1:
            self->mPalette = 4;
            self->mScale = lbl_8053DA14;
            self->unk_0x288 = lbl_8053DA28;
            self->unk_0x230 = 1;
            break;
        case 2:
            self->mPalette = 2;
            break;
        case 4:
            self->unk_0x23C = 50;
            self->mPalette = 3;
            self->unk_0x230 = 3;
            break;
        case 5:
            self->unk_0x114 = 4;
            self->mHealth = 10000;
            self->unk_0x1A8 = 0;
            break;
    }

    if ((self->mParams >> 27) != 0) {
        self->unk_0x0B0 = 0;
    } else if (self->mType != 5) {
        self->unk_0x26C = fn_801F9484(fn_801F856C(), 'SLR3', self->mLayer, &self->mPos, 5, -1, -1);
        if (lbl_8053AAF8->unk_0x7F == 1) {
            fn_80458FF0(lbl_8053AF80, 0x01000021, 0, 0);
        }
    }
}
