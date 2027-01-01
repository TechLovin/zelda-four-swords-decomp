// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    f32 getWidth() const { return mBounds.x2 - mBounds.x1; }
    f32 getHeight() const { return mBounds.y2 - mBounds.y1; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x20 - 0x04];
    /* 0x20 */ struct {
        f32 x1, y1, x2, y2;
    } mBounds;
};

/* A layout pane and its movement (see fn_80402E08). */
class UnkPane {
public:
    f32 getWidth() const { return mPane->getWidth(); }
    f32 getHeight() const { return mPane->getHeight(); }
    f32 getInitWidth() const { return mWidth; }
    f32 getInitHeight() const { return mHeight; }

    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x18 - 0x08];
    /* 0x18 */ f32 mWidth;  // before scaling
    /* 0x1C */ f32 mHeight; // before scaling
};

class UnkClass_803D5090 {
public:
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ UnkPane* unk_0x2C[8]; // window frame: 4 corners, then top, bottom, left, right (sides inferred)
};

extern "C" {
extern const f32 lbl_805434C0; // 0.0f
extern const f32 lbl_805434CC; // 1.0f
extern const f32 lbl_805434D0; // 2.0f
extern const f32 lbl_805434F4; // 0.5f

void fn_80402CE0(UnkPane* self, f32 scaleX, f32 scaleY);
void fn_80402E08(UnkPane* self, f32 x, f32 y);
}

/* How far an edge of the pane moved from its centre by scaling */
static inline f32 getOffsetX(const UnkPane* pane) {
    return lbl_805434F4 * (pane->getWidth() - pane->getInitWidth());
}

static inline f32 getOffsetY(const UnkPane* pane) {
    return lbl_805434F4 * (pane->getHeight() - pane->getInitHeight());
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803D49A4(UnkClass_803D5090* self) {
    f32 width = self->unk_0x2C[0]->getWidth();
    f32 initWidth = self->unk_0x2C[0]->getInitWidth();
    f32 dx;
    f32 dy;

    dx = width - initWidth;
    dy = self->unk_0x2C[0]->getHeight() - self->unk_0x2C[0]->getInitHeight();
    fn_80402E08(self->unk_0x2C[0], -(lbl_805434F4 * dx), -(lbl_805434F4 * dy));
    dx = self->unk_0x2C[1]->getWidth() - self->unk_0x2C[1]->getInitWidth();
    dy = self->unk_0x2C[1]->getHeight() - self->unk_0x2C[1]->getInitHeight();
    fn_80402E08(self->unk_0x2C[1], lbl_805434F4 * dx, -(lbl_805434F4 * dy));
    dx = self->unk_0x2C[2]->getWidth() - self->unk_0x2C[2]->getInitWidth();
    dy = self->unk_0x2C[2]->getHeight() - self->unk_0x2C[2]->getInitHeight();
    fn_80402E08(self->unk_0x2C[2], -(lbl_805434F4 * dx), lbl_805434F4 * dy);
    dx = self->unk_0x2C[3]->getWidth() - self->unk_0x2C[3]->getInitWidth();
    dy = self->unk_0x2C[3]->getHeight() - self->unk_0x2C[3]->getInitHeight();
    fn_80402E08(self->unk_0x2C[3], lbl_805434F4 * dx, lbl_805434F4 * dy);

    if (width / initWidth < lbl_805434CC) {
        f32 scaleX;
        f32 scaleY;

        scaleX = (self->unk_0x2C[4]->getInitWidth() +
                  lbl_805434D0 * (self->unk_0x2C[0]->getInitWidth() - self->unk_0x2C[0]->getWidth())) /
                 self->unk_0x2C[4]->getInitWidth();
        fn_80402CE0(self->unk_0x2C[4], scaleX, self->unk_0x2C[4]->getInitHeight());
        fn_80402E08(self->unk_0x2C[4], lbl_805434C0, lbl_805434C0);
        scaleX = (self->unk_0x2C[5]->getInitWidth() +
                  lbl_805434D0 * (self->unk_0x2C[1]->getInitWidth() - self->unk_0x2C[1]->getWidth())) /
                 self->unk_0x2C[5]->getInitWidth();
        fn_80402CE0(self->unk_0x2C[5], scaleX, self->unk_0x2C[5]->getInitHeight());
        fn_80402E08(self->unk_0x2C[5], lbl_805434C0, lbl_805434C0);
        scaleX = (self->unk_0x2C[0]->getWidth() + self->unk_0x2C[1]->getWidth()) / self->unk_0x2C[6]->getInitWidth();
        scaleY = (self->unk_0x2C[6]->getInitHeight() +
                  lbl_805434D0 * (self->unk_0x2C[2]->getInitHeight() - self->unk_0x2C[2]->getHeight())) /
                 self->unk_0x2C[6]->getInitHeight();
        fn_80402CE0(self->unk_0x2C[6], scaleX, scaleY);
        fn_80402E08(self->unk_0x2C[6], lbl_805434C0, lbl_805434C0);
        scaleX = (self->unk_0x2C[2]->getWidth() + self->unk_0x2C[3]->getWidth()) / self->unk_0x2C[7]->getInitWidth();
        scaleY = (self->unk_0x2C[7]->getInitHeight() +
                  lbl_805434D0 * (self->unk_0x2C[3]->getInitHeight() - self->unk_0x2C[3]->getHeight())) /
                 self->unk_0x2C[7]->getInitHeight();
        fn_80402CE0(self->unk_0x2C[7], scaleX, scaleY);
        fn_80402E08(self->unk_0x2C[7], lbl_805434C0, lbl_805434C0);
    } else {
        f32 offset;

        offset = lbl_805434F4 * (self->unk_0x2C[4]->getWidth() - self->unk_0x2C[4]->getInitWidth()) +
                 (self->unk_0x2C[0]->getWidth() - self->unk_0x2C[0]->getInitWidth());
        fn_80402E08(self->unk_0x2C[4], -offset, lbl_805434C0);
        offset = lbl_805434F4 * (self->unk_0x2C[5]->getWidth() - self->unk_0x2C[5]->getInitWidth()) +
                 (self->unk_0x2C[1]->getWidth() - self->unk_0x2C[1]->getInitWidth());
        fn_80402E08(self->unk_0x2C[5], offset, lbl_805434C0);
        offset = lbl_805434F4 * (self->unk_0x2C[6]->getHeight() - self->unk_0x2C[6]->getInitHeight()) +
                 (self->unk_0x2C[2]->getHeight() - self->unk_0x2C[2]->getInitHeight());
        fn_80402E08(self->unk_0x2C[6], lbl_805434C0, -offset);
        offset = lbl_805434F4 * (self->unk_0x2C[7]->getHeight() - self->unk_0x2C[7]->getInitHeight()) +
                 (self->unk_0x2C[3]->getHeight() - self->unk_0x2C[3]->getInitHeight());
        fn_80402E08(self->unk_0x2C[7], lbl_805434C0, offset);
    }
}
#pragma cplusplus reset
