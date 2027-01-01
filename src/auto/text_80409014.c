// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

enum J2DRotateAxis { ROTATE_X = 'x', ROTATE_Y = 'y', ROTATE_Z = 'z' };

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();

    void show() { mVisible = true; }
    void hide() { mVisible = false; }
    bool isVisible() const { return mVisible; }

    /* 0x04 */ u8 unk_0x04[0xAC];
    /* 0xB0 */ bool mVisible;
};

class J2DPicture : public J2DPane {
public:
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual void unkVirtual_0xA8();
    /* 0xAC */ virtual void unkVirtual_0xAC();
    /* 0xB0 */ virtual void unkVirtual_0xB0();
    /* 0xB4 */ virtual void unkVirtual_0xB4();
    /* 0xB8 */ virtual void unkVirtual_0xB8();
    /* 0xBC */ virtual void unkVirtual_0xBC();
    /* 0xC0 */ virtual void unkVirtual_0xC0();
    /* 0xC4 */ virtual void unkVirtual_0xC4();
    /* 0xC8 */ virtual void unkVirtual_0xC8();
    /* 0xCC */ virtual void unkVirtual_0xCC();
    /* 0xD0 */ virtual void unkVirtual_0xD0();
    /* 0xD4 */ virtual void unkVirtual_0xD4();
    /* 0xD8 */ virtual void unkVirtual_0xD8();
    /* 0xDC */ virtual void unkVirtual_0xDC();
    /* 0xE0 */ virtual void unkVirtual_0xE0();
    /* 0xE4 */ virtual void unkVirtual_0xE4();
    /* 0xE8 */ virtual void unkVirtual_0xE8();
    /* 0xEC */ virtual void unkVirtual_0xEC();
    /* 0xF0 */ virtual void unkVirtual_0xF0();
    /* 0xF4 */ virtual void unkVirtual_0xF4();
    /* 0xF8 */ virtual void unkVirtual_0xF8();
    /* 0xFC */ virtual void unkVirtual_0xFC();
    /* 0x100 */ virtual void unkVirtual_0x100();
    /* 0x104 */ virtual void setBlendRatio(f32 ratio0, f32 ratio1, f32 ratio2, f32 ratio3, f32 ratio4, f32 ratio5,
                                           f32 ratio6, f32 ratio7);
};

extern "C" const f32 lbl_805438C8; /* 0.5f */

/* a pane of the screen with its original size */
struct UnkPane_80409014 {
    f32 getCenterX() const { return mWidth * lbl_805438C8; }
    f32 getCenterY() const { return mHeight * lbl_805438C8; }

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPicture* mPicture;
    /* 0x08 */ u8 unk_0x08[0x18 - 0x8];
    /* 0x18 */ f32 mWidth;
    /* 0x1C */ f32 mHeight;
};

/* same object as in text_80409330.c */
struct UnkStruct_80409330 {
    /* 0x000 */ u8 unk_0x000[0x228];
    /* 0x228 */ UnkPane_80409014* mBlinkPanes[4];
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ UnkPane_80409014* mRotatePane;
    /* 0x240 */ u8 unk_0x240[0x420 - 0x240];
    /* 0x420 */ s16 mRotateTimer;
    /* 0x422 */ s16 mBlinkTimer;
};

extern "C" {
extern const f32 lbl_805438BC; /* 1.0f */
extern const f32 lbl_805438C8; /* 0.5f */
extern const f32 lbl_80543910; /* 2025.0f = 45 * 45 */
extern const f32 lbl_80543914; /* 90.0f */
extern const f32 lbl_80543918; /* 270.0f */

void fn_80096094(J2DPane* self, f32 offsetX, f32 offsetY, J2DRotateAxis axis, f32 angle); /* J2DPane::rotate */
void fn_80409014(UnkStruct_80409330* self);
}

void fn_80409014(UnkStruct_80409330* self) {
    self->mBlinkTimer++;
    if (self->mBlinkTimer >= 15) {
        self->mBlinkTimer = 0;
        if (self->mBlinkPanes[0]->mPicture->isVisible()) {
            self->mBlinkPanes[0]->mPicture->hide();
            self->mBlinkPanes[1]->mPicture->show();
            self->mBlinkPanes[2]->mPicture->hide();
            self->mBlinkPanes[3]->mPicture->show();
        } else {
            self->mBlinkPanes[0]->mPicture->show();
            self->mBlinkPanes[1]->mPicture->hide();
            self->mBlinkPanes[2]->mPicture->show();
            self->mBlinkPanes[3]->mPicture->hide();
        }
    }

    J2DPicture* picture = self->mRotatePane->mPicture;

    self->mRotateTimer++;
    if (self->mRotateTimer >= 180) {
        self->mRotateTimer = 0;
    }
    if (self->mRotateTimer < 45) {
        s32 time = self->mRotateTimer;
        f32 ratio = (time * time) / lbl_80543910;

        picture->setBlendRatio(lbl_805438BC - ratio, ratio, lbl_805438BC, lbl_805438BC, lbl_805438BC, lbl_805438BC,
                               lbl_805438BC, lbl_805438BC);

        f32 centerY = self->mRotatePane->mHeight * lbl_805438C8;
        f32 centerX = self->mRotatePane->mWidth * lbl_805438C8;
        fn_80096094(picture, centerX, centerY, ROTATE_Z, lbl_80543914);
    } else if (self->mRotateTimer < 90) {
        s32 time = self->mRotateTimer - 45;
        f32 ratio = (time * time) / lbl_80543910;

        picture->setBlendRatio(ratio, lbl_805438BC - ratio, lbl_805438BC, lbl_805438BC, lbl_805438BC, lbl_805438BC,
                               lbl_805438BC, lbl_805438BC);

        f32 centerY = self->mRotatePane->mHeight * lbl_805438C8;
        f32 centerX = self->mRotatePane->mWidth * lbl_805438C8;
        fn_80096094(picture, centerX, centerY, ROTATE_Z, lbl_80543914);
    } else if (self->mRotateTimer < 135) {
        s32 time = self->mRotateTimer - 90;
        f32 ratio = (time * time) / lbl_80543910;

        picture->setBlendRatio(lbl_805438BC - ratio, ratio, lbl_805438BC, lbl_805438BC, lbl_805438BC, lbl_805438BC,
                               lbl_805438BC, lbl_805438BC);

        f32 centerY = self->mRotatePane->mHeight * lbl_805438C8;
        f32 centerX = self->mRotatePane->mWidth * lbl_805438C8;
        fn_80096094(picture, centerX, centerY, ROTATE_Z, lbl_80543918);
    } else {
        s32 time = self->mRotateTimer - 135;
        f32 ratio = (time * time) / lbl_80543910;

        picture->setBlendRatio(ratio, lbl_805438BC - ratio, lbl_805438BC, lbl_805438BC, lbl_805438BC, lbl_805438BC,
                               lbl_805438BC, lbl_805438BC);

        f32 centerY = self->mRotatePane->mHeight * lbl_805438C8;
        f32 centerX = self->mRotatePane->mWidth * lbl_805438C8;
        fn_80096094(picture, centerX, centerY, ROTATE_Z, lbl_80543918);
    }
}
