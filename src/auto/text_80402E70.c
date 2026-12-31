// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
/* Class and member names follow JSystem and text_80402E08.c (inferred) */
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

    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkBox2f mBounds;
};

class UnkPane {
public:
    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 mX;
    /* 0x0C */ f32 mY;
    /* 0x10 */ f32 mCenterX;
    /* 0x14 */ f32 mCenterY;
    /* 0x18 */ f32 mWidth;
    /* 0x1C */ f32 mHeight;
};

extern "C" {
extern const f32 lbl_80543868; /* 0.5f */
UnkBox2f* fn_80095FB4(J2DPane* pane);
}
#pragma cplusplus reset

#pragma exceptions on

#pragma cplusplus on
extern "C" void fn_80402E70(UnkPane* self) {
    self->mX = fn_80095FB4(self->mPane)->x1;
    self->mY = fn_80095FB4(self->mPane)->y1;
    self->mWidth = self->mPane->getWidth();
    self->mHeight = self->mPane->getHeight();
    self->mCenterX = self->mX + lbl_80543868 * self->mWidth;
    self->mCenterY = self->mY + lbl_80543868 * self->mHeight;
}
#pragma cplusplus reset
