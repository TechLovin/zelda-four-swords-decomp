// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    s32 x;
    s32 y;
} Vec2i;

typedef struct UnkStruct_8053AAF8 {
    u8 unk_0x00[0xB4];
    u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct {
    u8 unk_0x000[0x118];
    s32 unk_0x118;
    s32 unk_0x11C;
} UnkStruct_80529DEC;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x3C;
    /* 0x048 */ u8 unk_0x48[0x60 - 0x48];
    /* 0x060 */ Vec2f unk_0x60;
    /* 0x068 */ Vec2f unk_0x68;
    /* 0x070 */ Vec2f unk_0x70;
    /* 0x078 */ Vec2f unk_0x78;
    /* 0x080 */ Vec2f unk_0x80;
    /* 0x088 */ Vec2f unk_0x88;
    /* 0x090 */ u32 mType; /* spawn parameter; the upper bytes go to unk_0x94 and unk_0x280 */
    /* 0x094 */ u16 unk_0x94;
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x9C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0xB8 - 0xB4];
    /* 0x0B8 */ s32 unk_0xB8;
    /* 0x0BC */ s32 unk_0xBC;
    /* 0x0C0 */ u8 unk_0xC0[0x108 - 0xC0];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u16 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ s32 unk_0x284;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ f32 unk_0x294;
    /* 0x298 */ f32 unk_0x298;
    /* 0x29C */ f32 unk_0x29C;
    /* 0x2A0 */ f32 unk_0x2A0;
    /* 0x2A4 */ f32 unk_0x2A4;
    /* 0x2A8 */ u8 unk_0x2A8;
    /* 0x2AA */ u16 unk_0x2AA;
    /* 0x2AC */ Vec3f unk_0x2AC;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_80529DEC lbl_80529DEC;
extern s32 lbl_8053AB50; /* number of these actors created */
extern s32 lbl_8049FDC8[][2];
extern Vec2i lbl_8049FFD8[6]; /* tile positions */

extern const f32 lbl_8053D378; /* 0.0f */
extern const f32 lbl_8053D37C; /* 1.0f */
extern const f32 lbl_8053D380;
extern const f32 lbl_8053D388;
extern const f32 lbl_8053D38C;
extern const f32 lbl_8053D390;
extern const f32 lbl_8053D394;
extern const f32 lbl_8053D3A4;
extern const f32 lbl_8053D3C0;
extern const f32 lbl_8053D3C4;
extern const f32 lbl_8053D3F4;
extern const f32 lbl_8053D3FC;
extern const f32 lbl_8053D410;
extern const f32 lbl_8053D414;
extern const f32 lbl_8053D418;
extern const f32 lbl_8053D41C;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053D37C;
}

static inline void setVec2f(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

static inline void setVec3i(s32* vec, s32 x, s32 y, s32 z) {
    vec[0] = x;
    vec[1] = y;
    vec[2] = z;
}

static inline void zeroVec3f(Vec3f* vec) {
    vec->x = vec->y = vec->z = lbl_8053D378;
}

void fn_80157FB0(UnkActor* self) {
    s32 i;

    setVec2f(&self->unk_0x60, lbl_8053D390, lbl_8053D388);
    setVec2f(&self->unk_0x68, lbl_8053D394, lbl_8053D38C);
    setVec2f(&self->unk_0x80, lbl_8053D410, lbl_8053D410);
    setVec2f(&self->unk_0x88, lbl_8053D380, lbl_8053D380);
    setVec2f(&self->unk_0x70, lbl_8053D414, lbl_8053D414);
    setVec2f(&self->unk_0x78, lbl_8053D3C0, lbl_8053D3C0);

    self->unk_0x94 = (self->mType >> 16) & 0xFF;
    self->unk_0x280 = self->mType >> 24;
    self->unk_0x28C = 0;
    if (self->unk_0x280 == 0) {
        self->unk_0x280 = -1;
    }

    self->unk_0x25C = 0;
    self->unk_0x260 = 0;
    self->unk_0x264 = 0;
    self->unk_0x268 = 0;
    self->unk_0x26C = 0;
    self->unk_0x270 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->mType &= 0xFF;
    self->unk_0x108 = lbl_8049FDC8[self->mType][0];
    self->unk_0x274 = 0;
    self->unk_0x278 = 0;
    self->unk_0x298 = 1.0f;
    self->unk_0x2AC.x = self->unk_0x2AC.y = self->unk_0x2AC.z = 0.0f;
    self->unk_0x3C.x = self->unk_0x3C.y = self->unk_0x3C.z = 0.0f;
    self->mDirection = (s32)(4.0f * (bitsToFloat((UnkStruct_8053AAF8_getRandom(lbl_8053AAF8) >> 9) | 0x3F800000) - 1.0f)) & 3;
    self->unk_0x2A8 = 0;
    self->unk_0x238 = 8;
    self->unk_0x284 = -1;
    self->unk_0x27C = lbl_8053AB50;
    self->unk_0x2AA = 0xFFFF;
    lbl_8053AB50++;

    self->unk_0xB0 = 0x12205;
    if (self->unk_0x94 == 2 || self->mType == 3) {
        self->unk_0xB0 = 0x4000000;
    }

    self->unk_0x290 = 0;
    if (self->mType == 2 && lbl_80529DEC.unk_0x118 == 0 && lbl_80529DEC.unk_0x11C == 3) {
        self->unk_0x108 = 1;
        for (i = 0; i < 6; i++) {
            if ((s32)(lbl_8053D3F4 * self->mPos.x) == lbl_8049FFD8[i].x &&
                (s32)(lbl_8053D3F4 * self->mPos.y) == lbl_8049FFD8[i].y) {
                self->unk_0x290 = i;
                break;
            }
        }
    }

    self->unk_0x2A4 = lbl_8053D41C;
    if (self->unk_0x94 == 1) {
        self->unk_0x2A4 = lbl_8053D3FC;
    }
    self->unk_0x294 = lbl_8053D3C4 * self->unk_0x2A4 + lbl_8053D3A4 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->unk_0x234 = 0;

    switch ((s32)self->mType) {
    case 2:
        self->unk_0xBC = 4;
        self->unk_0xB8 = 1;
        self->mState = 15;
        break;
    case 0:
    case 1:
    default:
        self->unk_0xBC = 2;
        self->unk_0xB8 = 1;
        self->mState = 0;
        break;
    case 3:
        self->unk_0x298 = lbl_8053D378;
        self->unk_0x278 = 1;
        self->mState = 8;
        break;
    }

    self->unk_0x29C = lbl_8053D378;
    self->unk_0x2A0 = lbl_8053D37C;
    self->unk_0x288 = 0;
    if (self->unk_0x280 >= 0) {
        self->mState = 14;
    }
}
