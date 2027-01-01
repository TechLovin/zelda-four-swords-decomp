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
    /* 0x14 */ virtual void add(f32 x, f32 y);
    /* 0x18 */ virtual void resize(f32 width, f32 height);

    f32 getWidth() const { return mBounds.getWidth(); }
    f32 getHeight() const { return mBounds.getHeight(); }

    /* 0x04 */ u8 unk_0x04[0x20 - 0x04];
    /* 0x20 */ UnkBox2f mBounds;
};

extern "C" UnkBox2f* fn_80095FB4(J2DPane* pane); /* J2DPane::getGlbBounds */

extern "C" {
extern const f32 lbl_80543868; /* 0.5f */
}

class UnkPane {
public:
    f32 getPosX() { return fn_80095FB4(mPane)->x1; }
    f32 getPosY() { return fn_80095FB4(mPane)->y1; }

    /* Scales the pane around its center, see fn_80402CE0 */
    void scale(f32 scaleX, f32 scaleY) {
        f32 width = mPane->getWidth();
        f32 x = getPosX();
        f32 height = mPane->getHeight();
        f32 y = getPosY();

        mPane->resize(mWidth * scaleX, mHeight * scaleY);
        mPane->move(x + lbl_80543868 * width - lbl_80543868 * mPane->getWidth(),
                    y + lbl_80543868 * height - lbl_80543868 * mPane->getHeight());
    }

    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x18 - 0x08];
    /* 0x18 */ f32 mWidth;
    /* 0x1C */ f32 mHeight;
    /* 0x20 */ s16 mTimerX;
    /* 0x22 */ s16 mTimerY;
    /* 0x24 */ s16 mTimerScale;
};
#pragma cplusplus reset

#pragma exceptions on

#pragma cplusplus on
extern "C" u8 fn_8040271C(UnkPane* self, s16 duration, f32 start, f32 end) {
    if (self->mTimerScale < duration - 1) {
        f32 ratio;
        f32 scale;

        self->mTimerScale++;
        ratio = (f32)(self->mTimerScale * self->mTimerScale) / (f32)(duration * duration);
        scale = ratio * (end - start) + start;
        self->scale(scale, scale);
    } else {
        self->mTimerScale = duration;
        self->scale(end, end);
        return TRUE;
    }
    return FALSE;
}
#pragma cplusplus reset
