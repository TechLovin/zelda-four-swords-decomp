// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on

/* JGeometry::TBox2<f32> */
struct TBox2 {
    f32 getWidth() const { return x1 - x0; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);

    f32 getWidth() const { return mBounds.getWidth(); }

    /* 0x04 */ u8 unk_0x04[0x20 - 0x4];
    /* 0x20 */ TBox2 mBounds;
};

struct UnkStruct_80402B10 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x10 - 0x8];
    /* 0x10 */ f32 mCenterX;
    /* 0x14 */ u8 unk_0x14[0x20 - 0x14];
    /* 0x20 */ s16 mMoveTimer;
};

extern "C" TBox2* fn_80095FB4(J2DPane* self); /* J2DPane::getGlbBounds */

#pragma cplusplus reset

extern const f32 lbl_80543868; /* 0.5f */

#pragma cplusplus on
extern "C" BOOL fn_80402B10(UnkStruct_80402B10* self, s16 duration, f32 start, f32 end, u8 easing) {
    if (self->mMoveTimer < duration - 1) {
        f32 ratio;

        self->mMoveTimer++;
        if (easing == 0) {
            ratio = (f32)(self->mMoveTimer * self->mMoveTimer) / (f32)(duration * duration);
        } else if (easing == 1) {
            ratio = (f32)self->mMoveTimer / (f32)duration;
        } else {
            s32 time = duration - self->mMoveTimer;
            f32 temp = start;
            start = end;
            end = temp;
            ratio = (f32)(time * time) / (f32)(duration * duration);
        }

        f32 offset = ratio * (end - start) + start;
        f32 x = self->mCenterX + offset - self->mPane->getWidth() * lbl_80543868;
        f32 y = fn_80095FB4(self->mPane)->y0;
        self->mPane->move(x, y);
    } else {
        self->mMoveTimer = duration;
        f32 x = self->mCenterX + end - self->mPane->getWidth() * lbl_80543868;
        f32 y = fn_80095FB4(self->mPane)->y0;
        self->mPane->move(x, y);
        return TRUE;
    }
    return FALSE;
}
#pragma cplusplus reset
