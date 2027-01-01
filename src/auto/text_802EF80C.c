// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor; // size 0x4

typedef struct UnkColor_802EF80C {
    /* 0x0 */ s32 r;
    /* 0x4 */ s32 g;
    /* 0x8 */ s32 b;
    /* 0xC */ s32 a;
} UnkColor_802EF80C;

class UnkActor_802EF80C {
public:
    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14();
    /* 0x18 */ virtual void unk_vt18();
    /* 0x1C */ virtual void unk_vt1C();
    /* 0x20 */ virtual void unk_vt20();
    /* 0x24 */ virtual void unk_vt24();
    /* 0x28 */ virtual void unk_vt28();
    /* 0x2C */ virtual void unk_vt2C();
    /* 0x30 */ virtual void unk_vt30();
    /* 0x34 */ virtual u8 unk_vt34();

    /* 0x004 */ u8 unk_0x004[0x90 - 0x4];
    /* 0x090 */ u32 mParams; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x240 - 0x234];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x24C - 0x248];
    /* 0x24C */ UnkColor_802EF80C mColor;
    /* 0x25C */ s32 mTargetR;
    /* 0x260 */ s32 mTargetG;
    /* 0x264 */ s32 mTargetB;
    /* 0x268 */ s32 mAlpha;
    /* 0x26C */ s32 mTargetAlpha;
    /* 0x270 */ s32 mStepR;
    /* 0x274 */ s32 mStepG;
    /* 0x278 */ s32 mStepB;
};

extern "C" {
extern void* lbl_8053AF80; /* sound manager */

void fn_80128C58(u8 arg0);
void fn_8013A884(const GXColor* color);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
}

static inline u32 packColor(s32 r, s32 g, s32 b, s32 a) {
    return (r << 24) | (g << 16) | (b << 8) | a;
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802EF80C(UnkActor_802EF80C* self) {
    switch (self->mState) {
    case 0: {
        GXColor color;

        self->mAlpha -= 4;
        if (self->mColor.r > self->mTargetR) {
            self->mColor.r += self->mStepR;
        } else {
            self->mColor.r = self->mTargetR;
        }
        if (self->mColor.g > self->mTargetG) {
            self->mColor.g += self->mStepG;
        } else {
            self->mColor.g = self->mTargetG;
        }
        if (self->mColor.b > self->mTargetB) {
            self->mColor.b += self->mStepB;
        } else {
            self->mColor.b = self->mTargetB;
        }
        if (self->mAlpha <= self->mTargetAlpha) {
            self->mAlpha = self->mTargetAlpha;
            self->mColor.r = self->mTargetR;
            self->mColor.g = self->mTargetG;
            self->mColor.b = self->mTargetB;
            self->mState = 4;
        }
        fn_80128C58(self->mAlpha);
        *(u32*)&color = packColor(self->mColor.r, self->mColor.g, self->mColor.b, self->mColor.a);
        fn_8013A884(&color);
        break;
    }
    case 1: {
        GXColor color;

        self->mAlpha += 4;
        if (self->mColor.r > self->mTargetR) {
            self->mColor.r += self->mStepR;
        } else {
            self->mColor.r = self->mTargetR;
        }
        if (self->mColor.g > self->mTargetG) {
            self->mColor.g += self->mStepG;
        } else {
            self->mColor.g = self->mTargetG;
        }
        if (self->mColor.b > self->mTargetB) {
            self->mColor.b += self->mStepB;
        } else {
            self->mColor.b = self->mTargetB;
        }
        if (self->mAlpha >= self->mTargetAlpha) {
            self->mAlpha = self->mTargetAlpha;
            self->mColor.r = self->mTargetR;
            self->mColor.g = self->mTargetG;
            self->mColor.b = self->mTargetB;
            self->mState = 4;
        }
        fn_80128C58(self->mAlpha);
        *(u32*)&color = packColor(self->mColor.r, self->mColor.g, self->mColor.b, self->mColor.a);
        fn_8013A884(&color);
        break;
    }
    case 2: {
        GXColor color;

        self->mAlpha += 4;
        if (self->mAlpha >= self->mTargetAlpha) {
            self->mAlpha = self->mTargetAlpha;
            self->mState = 4;
            if (self->unk_0x244 == 0x10 && !fn_802D800C(fn_802D6A9C(), self->unk_0x240)) {
                fn_80458FF0(lbl_8053AF80, 0x01000021, 0, 0);
            }
        }
        fn_80128C58(self->mAlpha);
        *(u32*)&color = packColor(self->mColor.r, self->mColor.g, self->mColor.b, self->mColor.a);
        fn_8013A884(&color);
        break;
    }
    case 3:
    default: {
        GXColor color;

        fn_80128C58(self->mAlpha);
        *(u32*)&color = packColor(self->mColor.r, self->mColor.g, self->mColor.b, self->mColor.a);
        fn_8013A884(&color);
        break;
    }
    case 5: {
        GXColor color;

        if (self->mParams >> 27 == 0 || self->unk_vt34()) {
            self->mState = 2;
        }
        fn_80128C58(self->mAlpha);
        *(u32*)&color = packColor(self->mColor.r, self->mColor.g, self->mColor.b, self->mColor.a);
        fn_8013A884(&color);
        break;
    }
    }
}
#pragma cplusplus reset
