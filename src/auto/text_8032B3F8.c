// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

/* same actor as in text_8032B0A4.c */
typedef struct UnkActor_8032B0A4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x230 - 0x48];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x260 - 0x234];
    /* 0x260 */ s32 mBounceCount;
    /* 0x264 */ u8 unk_0x264[0x27D - 0x264];
    /* 0x27D */ u8 unk_0x27D;
    /* 0x27E */ u8 unk_0x27E;
    /* 0x27F */ u8 unk_0x27F; /* bounces straight up once */
    /* 0x280 */ u8 unk_0x280; /* sound 0x42 is to be played on landing */
    /* 0x281 */ u8 unk_0x281[0x284 - 0x281];
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
} UnkActor_8032B0A4;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541D88; /* 0.0f */
extern const f32 lbl_80541D90; /* 1.0f */
extern const f32 lbl_80541DA0; /* 2.0f */
extern const f32 lbl_80541DA8; /* 0.3f */
extern const f32 lbl_80541DAC; /* 0.5f */
extern const f32 lbl_80541DB0; /* -2.0f */
extern const f32 lbl_80541DB4; /* 3.0f */

void fn_801F0D20(UnkActor_8032B0A4* actor, u32 soundId);
void fn_801F0E34(UnkActor_8032B0A4* actor, u32 soundId, s32 arg2);
UnkScene* fn_802D6A9C(void);
u8 fn_802DEBA0(void);
u8 fn_8032B0A4(UnkActor_8032B0A4* self);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541D90;
}

/* random number in (-1, 1] */
static inline f32 UnkStruct_8053AAF8_getRandomSigned(UnkStruct_8053AAF8* self) {
    return lbl_80541D90 - lbl_80541DA0 * UnkStruct_8053AAF8_getRandomF(self);
}

/* random number in (center - 1, center + 1] */
static inline f32 UnkStruct_8053AAF8_getRandomAround(UnkStruct_8053AAF8* self, f32 center) {
    return center + (lbl_80541D90 - lbl_80541DA0 * UnkStruct_8053AAF8_getRandomF(self));
}

/* random number in (-0.5, 0.5] */
static inline f32 UnkStruct_8053AAF8_getRandomHalf(UnkStruct_8053AAF8* self) {
    return lbl_80541DAC - UnkStruct_8053AAF8_getRandomF(self);
}

BOOL fn_8032B3F8(UnkActor_8032B0A4* self) {
    if (UnkScene_getUnk131DF(fn_802D6A9C(), self->mLayer) == 0) {
        if (self->mPos.z > lbl_80541D88 || self->mVelocity.z > lbl_80541D88) {
            self->mVelocity.z -= lbl_80541DA8;
        } else if (self->mPos.z <= lbl_80541D88) {
            self->mPos.z = lbl_80541D88;
            if (self->unk_0x280 == 1) {
                fn_801F0D20(self, 0x42);
                self->unk_0x280 = 0;
            }
            if (fn_8032B0A4(self)) {
                return FALSE;
            }
            if (self->mBounceCount == 0) {
                if (!fn_802DEBA0()) {
                    fn_801F0E34(self, 0x3000A, 0);
                }
                self->mBounceCount = 1;
                if (self->unk_0x27F == 0) {
                    self->mVelocity.z = lbl_80541DA0 + UnkStruct_8053AAF8_getRandomSigned(lbl_8053AAF8);
                    self->mVelocity.x = UnkStruct_8053AAF8_getRandomHalf(lbl_8053AAF8);
                    self->mVelocity.y = UnkStruct_8053AAF8_getRandomHalf(lbl_8053AAF8);
                } else {
                    self->mVelocity.z = lbl_80541DA0;
                    self->unk_0x27F = 0;
                }
            } else {
                self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80541D88;
                if (self->unk_0x27D) {
                    self->mState = 9;
                } else {
                    self->mState = 1;
                }
            }
        }
    } else {
        if (lbl_80541D88 != self->mVelocity.z) {
            self->mVelocity.y -= self->mVelocity.z;
            self->mVelocity.z = lbl_80541D88;
        }
        if (self->mPos.z > lbl_80541D88) {
            self->mPos.y -= self->mPos.z;
            self->mPos.z = lbl_80541D88;
        }
        self->mVelocity.y += lbl_80541DA8;
        if (self->unk_0x27E == 1 && self->mVelocity.y > lbl_80541D88) {
            if (lbl_80541D88 != self->unk_0x284) {
                self->mVelocity.x -= self->mVelocity.x;
            }
            if (lbl_80541D88 != self->unk_0x288) {
                if (self->unk_0x280 == 1) {
                    fn_801F0D20(self, 0x42);
                    self->unk_0x280 = 0;
                }
                if (self->mBounceCount == 0) {
                    if (!fn_802DEBA0()) {
                        fn_801F0E34(self, 0x3000A, 0);
                    }
                    self->mBounceCount = 1;
                    self->mVelocity.z = lbl_80541D88;
                    self->mVelocity.x = UnkStruct_8053AAF8_getRandomHalf(lbl_8053AAF8);
                    self->mVelocity.y = lbl_80541DB0 + UnkStruct_8053AAF8_getRandomSigned(lbl_8053AAF8);
                } else {
                    self->mVelocity.x = lbl_80541D88;
                    self->mVelocity.z = lbl_80541D88;
                    self->mVelocity.y = lbl_80541DB4;
                    if (self->unk_0x27D) {
                        self->mState = 9;
                    } else {
                        self->mState = 1;
                    }
                }
            }
        }
    }
    return TRUE;
}
