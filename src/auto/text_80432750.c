// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
struct UnkBox2f {
    /* 0x00 */ f32 x1;
    /* 0x04 */ f32 y1;
    /* 0x08 */ f32 x2;
    /* 0x0C */ f32 y2;
};

class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void add(f32 x, f32 y);
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void calcMtx();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);

    void show() {
        if (!mVisible) {
            mVisible = true;
        }
    }
    void hide() {
        if (mVisible) {
            mVisible = false;
        }
    }

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x04];
    /* 0xB0 */ bool mVisible;
};

class J2DScreen : public J2DPane {};

class J2DGrafContext;

/* A layout pane and its movement (see fn_80402E08) and scaling (see fn_80402CE0). */
struct UnkPane {
    f32 getCenterX() const { return mCenterX; }
    f32 getCenterY() const { return mCenterY; }
    f32 getWidth() const { return mWidth; }
    f32 getHeight() const { return mHeight; }

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 mX;
    /* 0x0C */ f32 mY;
    /* 0x10 */ f32 mCenterX;
    /* 0x14 */ f32 mCenterY;
    /* 0x18 */ f32 mWidth;
    /* 0x1C */ f32 mHeight;
};

/* Same object as in text_80432638.c and text_80433718.c */
struct UnkStruct_80432750 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DScreen* unk_0x04;
    /* 0x08 */ J2DScreen* unk_0x08;
    /* 0x0C */ J2DScreen* mScreen;
    /* 0x10 */ u8 unk_0x10[0x18 - 0x10];
    /* 0x18 */ UnkPane* unk_0x18[4]; /* panes of unk_0x04 */
    /* 0x28 */ UnkPane* unk_0x28[3]; /* panes of unk_0x08 */
    /* 0x34 */ UnkPane* unk_0x34;
    /* 0x38 */ u8 unk_0x38[0x9E - 0x38];
    /* 0x9E */ u16 unk_0x9E;
    /* 0xA0 */ u16 unk_0xA0;
    /* 0xA2 */ u8 unk_0xA2;
    /* 0xA3 */ u8 unk_0xA3; /* previous unk_0xA2 */
    /* 0xA4 */ u8 unk_0xA4;
    /* 0xA5 */ u8 unk_0xA5[0xAC - 0xA5];
    /* 0xAC */ u8 unk_0xAC;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ J2DGrafContext* mGrafContext;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543BA8; /* 0.0f */
extern const f32 lbl_80543BB8; /* 0.5f */
extern const f32 lbl_80543BBC; /* 1.0f */
extern const f32 lbl_80543BC0; /* 290.0f */

UnkBox2f* fn_80095FB4(J2DPane* self); /* J2DPane::getGlbBounds */
void fn_8009D340(J2DScreen* screen, f32 x, f32 y, const J2DGrafContext* grafContext); /* J2DScreen::draw (inferred) */
void fn_8013B490(UnkStruct_8053AB10* self);
void fn_80402CE0(UnkPane* self, f32 scaleX, f32 scaleY);
void fn_80402E08(UnkPane* self, f32 x, f32 y);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80432750(UnkStruct_80432750* self, bool arg1, f32 x, f32 y, f32 width, f32 height) {
    fn_8013B490(lbl_8053AB10);

    if (self->unk_0xA4 == 0) {
        f32 scaleX = width / self->unk_0x18[2]->getWidth();
        f32 scaleY = height / self->unk_0x18[2]->getHeight();
        f32 posX = x + width * lbl_80543BB8 -
                   (self->unk_0x18[2]->getCenterX() + fn_80095FB4(self->unk_0x04->search('Ndata01'))->x1);
        f32 posY = y + height * lbl_80543BB8 -
                   (self->unk_0x18[2]->getCenterY() + fn_80095FB4(self->unk_0x04->search('Ndata01'))->y1);

        for (s32 i = 0; i < 4; i++) {
            fn_80402E08(self->unk_0x18[i], posX, posY);
            fn_80402CE0(self->unk_0x18[i], scaleX, scaleY);
        }

        if (arg1 && lbl_80543BBC == scaleX) {
            if (self->unk_0x9E == 1 || self->unk_0x9E == 2 || self->unk_0x9E == 3) {
                self->unk_0xA2 = 1;
            } else {
                self->unk_0xA2 = 0;
            }

            if (self->unk_0xA2 == self->unk_0xA3) {
                self->unk_0x34->mPane->show();
                if (self->unk_0xA2 == 1) {
                    posY += lbl_80543BC0;
                }
                fn_80402E08(self->unk_0x34, posX, posY);
            } else {
                self->unk_0x34->mPane->hide();
                self->unk_0xA3 = self->unk_0xA2;
            }
        } else {
            self->unk_0x34->mPane->hide();
            if (lbl_80543BBC != scaleX && self->unk_0xAC == 1) {
                self->unk_0xAC = 0;
            }
        }

        fn_8009D340(self->unk_0x04, lbl_80543BA8, lbl_80543BA8, lbl_8053AB10->mGrafContext);
    } else {
        f32 scaleX = width / self->unk_0x28[1]->getWidth();
        f32 scaleY = height / self->unk_0x28[1]->getHeight();
        f32 posX = x + width * lbl_80543BB8 -
                   (self->unk_0x28[1]->getCenterX() + fn_80095FB4(self->unk_0x08->search('Ndata01'))->x1);
        f32 posY = y + height * lbl_80543BB8 -
                   (self->unk_0x28[1]->getCenterY() + fn_80095FB4(self->unk_0x08->search('Ndata01'))->y1);

        for (s32 i = 0; i < 3; i++) {
            fn_80402E08(self->unk_0x28[i], posX, posY);
            fn_80402CE0(self->unk_0x28[i], scaleX, scaleY);
        }

        fn_8009D340(self->unk_0x08, lbl_80543BA8, lbl_80543BA8, lbl_8053AB10->mGrafContext);
    }
}
#pragma cplusplus reset
