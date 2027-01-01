// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
/* Class, slot and member names follow JSystem and text_80402CE0.c (inferred) */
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
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);

    f32 getWidth() const { return mBounds.getWidth(); }
    f32 getHeight() const { return mBounds.getHeight(); }

    /* 0x04 */ u8 unk_0x04[0x20 - 0x04];
    /* 0x20 */ UnkBox2f mBounds;
};

extern "C" UnkBox2f* fn_80095FB4(J2DPane* pane); /* J2DPane::getGlbBounds */

class UnkPane {
public:
    f32 getPosX() { return fn_80095FB4(mPane)->x1; }

    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x10 - 0x08];
    /* 0x10 */ f32 mCenterX;
    /* 0x14 */ f32 mCenterY;
    /* 0x18 */ u8 unk_0x18[0x20 - 0x18];
    /* 0x20 */ s16 mTimerX;
    /* 0x22 */ s16 mTimerY;
};

extern "C" {
extern const f32 lbl_80543868; /* 0.5f */
}
#pragma cplusplus reset

#pragma exceptions on
