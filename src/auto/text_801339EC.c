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

/* JUtility::TColor */
struct JUTColor : public GXColor {
    JUTColor(u8 red, u8 green, u8 blue, u8 alpha) { set(red, green, blue, alpha); }
    JUTColor(const JUTColor& other) { set(other.toUInt32()); }

    JUTColor& operator=(const JUTColor& other) {
        set(other.toUInt32());
        return *this;
    }

    u32 toUInt32() const { return *(u32*)&r; }
    void set(u32 color) { *(u32*)&r = color; }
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

void fn_801339EC(UnkActor_801339EC* self) {
    s32 i;

    if (!lbl_8053AAE8) {
        lbl_804BE720[0] = JUTColor(0x2D, 0x78, 0xFF, 0xFF);
        lbl_804BE720[1] = JUTColor(0xC8, 0xA0, 0x28, 0xFF);
        lbl_804BE720[2] = JUTColor(0x4B, 0xFF, 0x2D, 0xFF);
        lbl_804BE720[3] = JUTColor(0x1E, 0xA0, 0xBE, 0xFF);
        lbl_804BE720[4] = JUTColor(0xFF, 0x41, 0x37, 0xFF);
        lbl_804BE720[5] = JUTColor(0xDC, 0x1E, 0xDC, 0xFF);
        lbl_8053AAE8 = 1;
    }

    for (i = 0; i < 2; i++) {
        if (self->mEmitters[i] != NULL) {
            fn_8013CB44(self->mEmitters[i], &self->mPos, 0, 0, 1);
            self->mEmitters[i]->setColor(lbl_804BE720[self->mColorIndex].r, lbl_804BE720[self->mColorIndex].g, lbl_804BE720[self->mColorIndex].b);
        }
    }
}
