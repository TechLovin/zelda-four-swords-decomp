// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
/* Class and member names follow JSystem and text_80402E70.c (inferred) */
struct UnkBox2f {
    f32 getWidth() const { return x2 - x1; }
    f32 getHeight() const { return y2 - y1; }

    /* 0x00 */ f32 x1;
    /* 0x04 */ f32 y1;
    /* 0x08 */ f32 x2;
    /* 0x0C */ f32 y2;
};

class J2DPane {
public:
    f32 getWidth() const { return mBounds.getWidth(); }
    f32 getHeight() const { return mBounds.getHeight(); }
    u8 getAlpha() const { return mAlpha; }

    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkBox2f mBounds;
    /* 0x30 */ u8 unk_0x30[0x82];
    /* 0xB2 */ u8 mAlpha;
};

class UnkPane {
public:
    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 mX;
    /* 0x0C */ f32 mY;
    /* 0x10 */ f32 mCenterX;
    /* 0x14 */ f32 mCenterY;
    /* 0x18 */ f32 mWidth;
    /* 0x1C */ f32 mHeight;
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ s16 unk_0x24;
    /* 0x26 */ s16 unk_0x26;
    /* 0x28 */ u8 mAlpha;
}; // size 0x2C

extern "C" {
extern const f32 lbl_80543868; /* 0.5f */
UnkBox2f* fn_80095FB4(J2DPane* pane);
}
#pragma cplusplus reset

#pragma exceptions on
#pragma cplusplus on
extern "C" void fn_80402F04(UnkPane* self, J2DPane* pane) {
    self->mPane = pane;
    self->mX = fn_80095FB4(pane)->x1;
    self->mY = fn_80095FB4(pane)->y1;
    self->mWidth = pane->getWidth();
    self->mHeight = pane->getHeight();
    self->mCenterX = self->mX + lbl_80543868 * self->mWidth;
    self->mCenterY = self->mY + lbl_80543868 * self->mHeight;
    self->mAlpha = pane->getAlpha();
    self->unk_0x20 = 0;
    self->unk_0x22 = 0;
    self->unk_0x24 = 0;
    self->unk_0x26 = 0;
}
#pragma cplusplus reset
