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

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

class UnkActor_80323434 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual u8 unkVirtual_0x4C(s32 layer, const Vec3f* pos); /* is the position blocked? */

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ UnkRect unk_0x070;
    /* 0x080 */ UnkRect unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 unk_0x094; // kind, from the params
    /* 0x096 */ u8 unk_0x096[0xB0 - 0x96];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x11C - 0xB4];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ s32 mPlayer;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 mFrameTimer;
    /* 0x24C */ s32 mStepsLeft;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 mStartDelay;
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mStep;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ s32 unk_0x284;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ u8 unk_0x28C;
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ s32 unk_0x298;
    /* 0x29C */ s32 unk_0x29C;
    /* 0x2A0 */ s32 unk_0x2A0;
    /* 0x2A4 */ u8 unk_0x2A4;
    /* 0x2A5 */ u8 unk_0x2A5;
    /* 0x2A6 */ u8 mIsStarting;
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 mTargetStep;
    /* 0x2B8 */ Vec3f unk_0x2B8;
    /* 0x2C4 */ s32 unk_0x2C4;
    /* 0x2C8 */ s32 unk_0x2C8;
};

extern "C" {
extern const f32 lbl_80541ADC; /* 8.0f */
extern const f32 lbl_80541AE0; /* 0.0f */
extern const f32 lbl_80541AEC; /* 1.0f */
extern const f32 lbl_80541B3C; /* -6.0f */
extern const f32 lbl_80541B40; /* 6.0f */
extern const f32 lbl_80541B44; /* -8.0f */
extern const f32 lbl_80541B54; /* 4.0f */
extern const f32 lbl_80541B58; /* -4.0f */
extern const f32 lbl_80541B5C; /* -10.0f */
extern const f32 lbl_80541B60; /* -14.0f */
extern const f32 lbl_80541B64; /* 10.0f */

u8 fn_8022F9E4(s32 player, s32 arg1, u8 arg2, u8 arg3);
UnkScene* fn_802D6A9C(void);
void fn_80322F44(UnkActor_80323434* self);
void fn_80323434(UnkActor_80323434* self);
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

void fn_80323434(UnkActor_80323434* self) {
    s32 layer;

    self->unk_0x094 = self->mParams & 0xF;
    self->unk_0x284 = (self->mParams >> 8) & 0xF;
    self->mPlayer = (self->mParams >> 16) & 3;
    self->unk_0x290 = 0;
    self->unk_0x2C4 = 0;
    self->unk_0x2C8 = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x280 = 0;
    self->unk_0x294 = 0;
    self->unk_0x288 = 0;
    self->unk_0x298 = 1;
    self->unk_0x2A4 = 0;
    self->unk_0x2A5 = 0;
    self->mIsStarting = 1;
    self->unk_0x2AD = 0;
    self->mTargetStep = 0;
    self->mFrameTimer = 0;
    self->mStepsLeft = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->mStartDelay = 0;
    self->mFrame = 0;
    self->mStep = 0;
    self->unk_0x26C = 0;
    self->unk_0x270 = 0;
    self->unk_0x274 = 0;
    self->unk_0x278 = 900;
    self->unk_0x27C = 0;
    self->unk_0x234 = lbl_80541AEC;
    self->unk_0x238 = lbl_80541AE0;
    self->unk_0x28C = 0xFF;
    self->unk_0x29C = -1;
    UnkRect_set(&self->unk_0x080, lbl_80541B58, lbl_80541B3C, lbl_80541B54, lbl_80541B40);
    UnkRect_set(&self->unk_0x060, lbl_80541B44, lbl_80541B44, lbl_80541ADC, lbl_80541ADC);
    UnkRect_set(&self->unk_0x070, lbl_80541B5C, lbl_80541B60, lbl_80541B64, lbl_80541ADC);
    self->unk_0x2A8 = 0;
    self->unk_0x2AC = 0;
    self->unk_0x2B8.x = self->unk_0x2B8.y = self->unk_0x2B8.z = lbl_80541AE0;
    self->unk_0x2A0 = -1;

    switch (self->unk_0x094) {
        case 0:
        case 2:
            self->mFrameTimer = 10;
            self->unk_0x0B0 = 0x2100A;
            self->mState = 0;
            break;
        case 1:
            self->unk_0x0B0 = 0;
            if (fn_8022F9E4(self->mPlayer, self->unk_0x198, 0, 0) == 1) {
                fn_80322F44(self);
            } else {
                self->mState = 1;
            }
            break;
        case 3:
            self->unk_0x0B0 = 0;
            self->unk_0x294 = 2;
            self->mFrame = 2;
            if (fn_8022F9E4(self->mPlayer, self->unk_0x198, 0, 0) == 1) {
                self->mState = 4;
            } else {
                self->mState = 3;
            }
            break;
    }

    layer = self->mLayer;
    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) == 1) {
        self->mPos.y -= self->mPos.z;
        self->mPos.z = lbl_80541AE0;
        self->unk_0x03C.y -= self->unk_0x03C.z;
        self->unk_0x03C.z = lbl_80541AE0;
    }

    self->unk_0x2B0 = (self->mParams >> 12) & 0xF;
    if (self->unk_0x2B0 != 0) {
        self->unk_0x0B0 = 0;
        self->mState = 7;
    }
    if (self->mState == 0 && self->unkVirtual_0x4C(self->mLayer, &self->mPos) == 1) {
        self->unk_0x11C = 0;
    }
}
