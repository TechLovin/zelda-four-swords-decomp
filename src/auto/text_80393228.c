// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct TVec3f {
    TVec3f() {}
    TVec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    TVec3f(const TVec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

/* JUtility::TColor */
struct JUTColor : public GXColor {
    JUTColor(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
}; // size 0x4

struct UnkClass_80455770;

extern "C" {
extern UnkClass_80455770* lbl_8053AF50;
extern const u8 lbl_80543170[4]; /* red per player */
extern const u8 lbl_80543174[4]; /* green per player */
extern const u8 lbl_80543178[4]; /* blue per player */
extern const f32 lbl_8054318C;   /* scale */
extern const f32 lbl_80543194;   /* full alpha */
extern const f32 lbl_80543198;   /* fade time */
extern const f32 lbl_805431B4;   /* digit offset */

void fn_80455770(UnkClass_80455770* self, s32 type, TVec3f pos, JUTColor color, f32 scale);
}

static inline void addNumber(s32 type, TVec3f pos, JUTColor color, f32 scale) {
    fn_80455770(lbl_8053AF50, type, pos, color, scale);
}

struct UnkActor_80393228 {
    f32 getAlpha() const { return lbl_80543194 * (mTimer / lbl_80543198); }
    JUTColor getColor(f32 alpha) const {
        return JUTColor(lbl_80543170[mPlayer], lbl_80543174[mPlayer], lbl_80543178[mPlayer], alpha);
    }

    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 mTimer;
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ s32 mPlayer;
    /* 0x23C */ s32 mNumber;
};

extern "C" void fn_80393228(UnkActor_80393228* self) {
    f32 alpha = self->getAlpha();

    if (self->mNumber < 10) {
        if (self->mLayer < 8) {
            addNumber(self->mNumber, self->mPos,
                      JUTColor(lbl_80543170[self->mPlayer], lbl_80543174[self->mPlayer], lbl_80543178[self->mPlayer], alpha),
                      lbl_8054318C);
        }
    } else if (self->mNumber < 100) {
        if (self->mLayer < 8) {
            addNumber(self->mNumber / 10, TVec3f(self->mPos.x - lbl_805431B4, self->mPos.y, self->mPos.z),
                      JUTColor(lbl_80543170[self->mPlayer], lbl_80543174[self->mPlayer], lbl_80543178[self->mPlayer], alpha),
                      lbl_8054318C);
        }
        alpha = self->getAlpha();
        if (self->mLayer < 8) {
            addNumber(self->mNumber % 10, TVec3f(self->mPos.x + lbl_805431B4, self->mPos.y, self->mPos.z),
                      JUTColor(lbl_80543170[self->mPlayer], lbl_80543174[self->mPlayer], lbl_80543178[self->mPlayer], alpha),
                      lbl_8054318C);
        }
    } else if (self->mLayer < 8) {
        addNumber(10, self->mPos,
                  JUTColor(lbl_80543170[self->mPlayer], lbl_80543174[self->mPlayer], lbl_80543178[self->mPlayer], alpha),
                  lbl_8054318C);
    }
}
