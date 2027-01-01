// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct Rect2f {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect2f;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor_80140920 {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ Rect2f unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x10];
    /* 0x080 */ Rect2f unk_0x080;
    /* 0x090 */ s32 mType; /* 0-2 */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection; /* 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xB8 - 0xB4];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0xC0 - 0xBC];
    /* 0x0C0 */ s32 unk_0x0C0;
    /* 0x0C4 */ u8 unk_0x0C4[0x108 - 0xC4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ f32 mSpeed;
    /* 0x260 */ Vec3f mScale;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274; /* 0-31, counts up from actor to actor */
    /* 0x278 */ u8 unk_0x278;
    /* 0x27C */ Vec3f mVelocity;
} UnkActor_80140920;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern s32 lbl_8053AB28; /* number of these actors created */
extern const f32 lbl_8053CE28; /* 0.0f */
extern const f32 lbl_8053CE2C; /* 1.0f */
extern const f32 lbl_8053CE34; /* 0.7f */
extern const f32 lbl_8053CE3C; /* 4.0f */
extern const f32 lbl_8053CE50; /* 0.3f */
extern const f32 lbl_8053CE54; /* 100.0f */
extern const f32 lbl_8053CE80; /* -8.0f */
extern const f32 lbl_8053CE84; /* 8.0f */
extern const f32 lbl_8053CE88; /* 3.99f */
extern const f32 lbl_8053CE8C; /* 0.35f */
extern const f32 lbl_8053CE90; /* -4.0f */
extern const f32 lbl_8053CE94; /* -12.0f */
extern const f32 lbl_8053CE98; /* 12.0f */

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053CE2C;
}

void fn_80140920(UnkActor_80140920* self) {
    Rect2f_set(&self->unk_0x060, lbl_8053CE80, lbl_8053CE80, lbl_8053CE84, lbl_8053CE84);
    Rect2f_set(&self->unk_0x080, lbl_8053CE80, lbl_8053CE28, lbl_8053CE84, lbl_8053CE84);
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    Vec3f_set(&self->mScale, lbl_8053CE2C, lbl_8053CE2C, lbl_8053CE2C);
    self->unk_0x26C = lbl_8053CE50;
    self->unk_0x274 = lbl_8053AB28 & 0x1F;
    lbl_8053AB28++;
    self->mType &= 0xFF;
    self->mDirection = (s32)(lbl_8053CE88 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) & 3;
    self->unk_0x0B0 = 0x11101;
    self->unk_0x270 = 0;
    self->mSpeed = lbl_8053CE2C;
    self->unk_0x278 = 3;
    self->unk_0x234 = (s32)(lbl_8053CE54 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 50;
    self->unk_0x238 = (s32)(lbl_8053CE54 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 100;

    switch (self->mType) {
    case 0:
    case 3:
        break;
    case 1:
        self->mSpeed = lbl_8053CE8C;
        self->unk_0x0C0 = 3;
        self->unk_0x108 = 48;
        Vec3f_set(&self->mScale, lbl_8053CE34, lbl_8053CE34, lbl_8053CE34);
        self->unk_0x278 = 4;
        Rect2f_set(&self->unk_0x060, lbl_8053CE90, lbl_8053CE90, lbl_8053CE3C, lbl_8053CE3C);
        Rect2f_set(&self->unk_0x080, lbl_8053CE94, lbl_8053CE90, lbl_8053CE98, lbl_8053CE98);
        break;
    case 2:
        self->unk_0x238 = 10000;
        self->unk_0x270 = 400;
        self->unk_0x0B8 = 1;
        self->unk_0x278 = 5;
        break;
    }

    switch (self->mDirection) {
    case 0:
        Vec3f_set(&self->mVelocity, self->mSpeed, lbl_8053CE28, lbl_8053CE28);
        break;
    case 1:
        Vec3f_set(&self->mVelocity, -self->mSpeed, lbl_8053CE28, lbl_8053CE28);
        break;
    case 2:
        Vec3f_set(&self->mVelocity, lbl_8053CE28, self->mSpeed, lbl_8053CE28);
        break;
    case 3:
        Vec3f_set(&self->mVelocity, lbl_8053CE28, -self->mSpeed, lbl_8053CE28);
        break;
    }
    self->mState = 0;
}
