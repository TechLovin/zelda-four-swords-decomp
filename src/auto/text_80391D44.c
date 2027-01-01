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
        f32 otherZ = other.z;
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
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
extern const u8 lbl_8054317C[4]; /* red per player */
extern const u8 lbl_80543180[4]; /* green per player */
extern const u8 lbl_80543184[4]; /* blue per player */
extern const f32 lbl_8054318C;   /* 0.5f */
extern const f32 lbl_80543190;   /* 10.0f */

s32 fn_8023BC38(s32 player);
void fn_80455770(UnkClass_80455770* self, s32 type, TVec3f pos, GXColor color, f32 scale);
}

static inline void addNumber(s32 type, TVec3f pos, const JUTColor& color, f32 scale) {
    fn_80455770(lbl_8053AF50, type, pos, color, scale);
}

struct UnkActor_80391D44 {
    void drawDigit(s32 digit, const TVec3f& pos) {
        if (mLayer < 8) {
            addNumber(digit, pos, getColor(), lbl_8054318C);
        }
    }
    JUTColor getColor() const {
        return JUTColor(lbl_8054317C[mPlayer], lbl_80543180[mPlayer], lbl_80543184[mPlayer], 255);
    }

    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x018[0x238 - 0x18];
    /* 0x238 */ s32 mPlayer;
};

extern "C" void fn_80391D44(UnkActor_80391D44* self) {
    TVec3f pos;
    s32 seconds = fn_8023BC38(self->mPlayer) / 60 + 1;

    if (seconds < 10) {
        pos.x = self->mPosX;
        pos.y = self->mPosY;
        pos.z = self->mPosZ;
        self->drawDigit(seconds, pos);
    } else {
        pos.x = self->mPosX;
        pos.y = self->mPosY;
        pos.z = self->mPosZ;
        pos.x -= lbl_80543190;
        self->drawDigit(1, pos);

        pos.x = self->mPosX;
        pos.y = self->mPosY;
        pos.z = self->mPosZ;
        pos.x += lbl_80543190;
        self->drawDigit(0, pos);
    }
}
