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
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803D49A4(UnkClass_803D5090* self) {
    f32 initWidth = self->unk_0x2C[0]->mWidth;
    f32 width = self->unk_0x2C[0]->mPane->getWidth();

    fn_80402E08(self->unk_0x2C[0], -(lbl_805434F4 * (width - initWidth)),
                -(lbl_805434F4 * (self->unk_0x2C[0]->mPane->getHeight() - self->unk_0x2C[0]->mHeight)));
    fn_80402E08(self->unk_0x2C[1], lbl_805434F4 * (self->unk_0x2C[1]->mPane->getWidth() - self->unk_0x2C[1]->mWidth),
                -(lbl_805434F4 * (self->unk_0x2C[1]->mPane->getHeight() - self->unk_0x2C[1]->mHeight)));
    fn_80402E08(self->unk_0x2C[2], -(lbl_805434F4 * (self->unk_0x2C[2]->mPane->getWidth() - self->unk_0x2C[2]->mWidth)),
                lbl_805434F4 * (self->unk_0x2C[2]->mPane->getHeight() - self->unk_0x2C[2]->mHeight));
    fn_80402E08(self->unk_0x2C[3], lbl_805434F4 * (self->unk_0x2C[3]->mPane->getWidth() - self->unk_0x2C[3]->mWidth),
                lbl_805434F4 * (self->unk_0x2C[3]->mPane->getHeight() - self->unk_0x2C[3]->mHeight));

    if (width / initWidth < lbl_805434CC) {
        fn_80402CE0(self->unk_0x2C[4],
                    (self->unk_0x2C[4]->mWidth +
                     lbl_805434D0 * (self->unk_0x2C[0]->mWidth - self->unk_0x2C[0]->mPane->getWidth())) /
                        self->unk_0x2C[4]->mWidth,
                    self->unk_0x2C[4]->mHeight);
        fn_80402E08(self->unk_0x2C[4], lbl_805434C0, lbl_805434C0);
        fn_80402CE0(self->unk_0x2C[5],
                    (self->unk_0x2C[5]->mWidth +
                     lbl_805434D0 * (self->unk_0x2C[1]->mWidth - self->unk_0x2C[1]->mPane->getWidth())) /
                        self->unk_0x2C[5]->mWidth,
                    self->unk_0x2C[5]->mHeight);
        fn_80402E08(self->unk_0x2C[5], lbl_805434C0, lbl_805434C0);
        fn_80402CE0(self->unk_0x2C[6],
                    (self->unk_0x2C[0]->mPane->getWidth() + self->unk_0x2C[1]->mPane->getWidth()) /
                        self->unk_0x2C[6]->mWidth,
                    (self->unk_0x2C[6]->mHeight +
                     lbl_805434D0 * (self->unk_0x2C[2]->mHeight - self->unk_0x2C[2]->mPane->getHeight())) /
                        self->unk_0x2C[6]->mHeight);
        fn_80402E08(self->unk_0x2C[6], lbl_805434C0, lbl_805434C0);
        fn_80402CE0(self->unk_0x2C[7],
                    (self->unk_0x2C[2]->mPane->getWidth() + self->unk_0x2C[3]->mPane->getWidth()) /
                        self->unk_0x2C[7]->mWidth,
                    (self->unk_0x2C[7]->mHeight +
                     lbl_805434D0 * (self->unk_0x2C[3]->mHeight - self->unk_0x2C[3]->mPane->getHeight())) /
                        self->unk_0x2C[7]->mHeight);
        fn_80402E08(self->unk_0x2C[7], lbl_805434C0, lbl_805434C0);
    } else {
        fn_80402E08(self->unk_0x2C[4],
                    -((self->unk_0x2C[0]->mPane->getWidth() - self->unk_0x2C[0]->mWidth) +
                      lbl_805434F4 * (self->unk_0x2C[4]->mPane->getWidth() - self->unk_0x2C[4]->mWidth)),
                    lbl_805434C0);
        fn_80402E08(self->unk_0x2C[5],
                    (self->unk_0x2C[1]->mPane->getWidth() - self->unk_0x2C[1]->mWidth) +
                        lbl_805434F4 * (self->unk_0x2C[5]->mPane->getWidth() - self->unk_0x2C[5]->mWidth),
                    lbl_805434C0);
        fn_80402E08(self->unk_0x2C[6], lbl_805434C0,
                    -((self->unk_0x2C[2]->mPane->getHeight() - self->unk_0x2C[2]->mHeight) +
                      lbl_805434F4 * (self->unk_0x2C[6]->mPane->getHeight() - self->unk_0x2C[6]->mHeight)));
        fn_80402E08(self->unk_0x2C[7], lbl_805434C0,
                    (self->unk_0x2C[3]->mPane->getHeight() - self->unk_0x2C[3]->mHeight) +
                        lbl_805434F4 * (self->unk_0x2C[7]->mPane->getHeight() - self->unk_0x2C[7]->mHeight));
    }
}
#pragma cplusplus reset
