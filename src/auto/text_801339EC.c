// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

struct JUTColor : public GXColor {
    JUTColor(u8 red, u8 green, u8 blue, u8 alpha) { set(red, green, blue, alpha); }

    void set(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};

struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xBC];
    /* 0xBC */ GXColor mColor;

    void setColor(u8 red, u8 green, u8 blue) {
        mColor.r = red;
        mColor.g = green;
        mColor.b = blue;
    }
};

struct UnkActor_801339EC {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x234 - 0x18];
    /* 0x234 */ s32 mColorIndex;
    /* 0x238 */ u8 unk_0x238[0x278 - 0x238];
    /* 0x278 */ JPABaseEmitter* mEmitters[2];
};

extern "C" {
extern JUTColor lbl_804BE720[6];
extern s8 lbl_8053AAE8; /* init guard of lbl_804BE720 */

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
void fn_801339EC(UnkActor_801339EC* self);
}
