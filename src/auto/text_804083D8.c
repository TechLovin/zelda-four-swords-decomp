// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
/* Class, slot and member names follow JSystem, text_80402CE0.c and text_80408114.c (inferred) */
struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

struct JUTColor : public GXColor {
    JUTColor() { set(0xFFFFFFFF); }
    JUTColor(u32 color) { set(color); }
    void set(u32 color) { *(u32*)&r = color; }
};

struct UnkBox2f {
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
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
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
};

class J2DTextBox : public J2DPane {
public:
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual void unkVirtual_0xA8();
    /* 0xAC */ virtual bool setBlackWhite(JUTColor black, JUTColor white);
};

class J2DPicture : public J2DPane {
public:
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
    /* 0x104 */ virtual void unkVirtual_0x104();
    /* 0x108 */ virtual void unkVirtual_0x108();
    /* 0x10C */ virtual void unkVirtual_0x10C();
    /* 0x110 */ virtual void unkVirtual_0x110();
    /* 0x114 */ virtual void unkVirtual_0x114();
    /* 0x118 */ virtual void unkVirtual_0x118();
    /* 0x11C */ virtual void unkVirtual_0x11C();
    /* 0x120 */ virtual void unkVirtual_0x120();
    /* 0x124 */ virtual void unkVirtual_0x124();
    /* 0x128 */ virtual void unkVirtual_0x128();
    /* 0x12C */ virtual void unkVirtual_0x12C();
    /* 0x130 */ virtual bool setBlackWhite(JUTColor black, JUTColor white);
};

extern "C" UnkBox2f* fn_80095FB4(J2DPane* pane); /* J2DPane::getGlbBounds */

class UnkPane {
public:
    f32 getPosX() { return fn_80095FB4(mPane)->x1; }
    f32 getPosY() { return fn_80095FB4(mPane)->y1; }
    f32 getInitPosX() { return mX; }
    f32 getInitPosY() { return mY; }
    f32 getInitWidth() { return mWidth; }
    f32 getInitHeight() { return mHeight; }

    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 mX;
    /* 0x0C */ f32 mY;
    /* 0x10 */ f32 mCenterX;
    /* 0x14 */ f32 mCenterY;
    /* 0x18 */ f32 mWidth;
    /* 0x1C */ f32 mHeight;
};

struct UnkAreaPanes {
    /* 0x00 */ UnkPane* mBase;
    /* 0x04 */ UnkPane* mPicture;
    /* 0x08 */ UnkPane* mText;
    /* 0x0C */ UnkPane* unk_0x0C[2];
}; // size 0x14

/* Same object as in text_80408114.c */
class UnkScreen_804083D8 {
public:
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ J2DPane* mScreen;
    /* 0x014 */ u8 unk_0x014[0x28 - 0x14];
    /* 0x028 */ UnkAreaPanes mAreas[8];
    /* 0x0C8 */ u8 unk_0x0C8[0x310 - 0xC8];
    /* 0x310 */ JUTColor mWhite[3];
    /* 0x31C */ JUTColor mSelectedWhite[3];
    /* 0x328 */ JUTColor mBlack[3];
    /* 0x334 */ JUTColor mSelectedBlack[3];
    /* 0x340 */ s32 unk_0x340; // selected area
    /* 0x344 */ u8 unk_0x344[0x42E - 0x344];
    /* 0x42E */ s16 unk_0x42E;
};

extern "C" {
extern const f32 lbl_805438BC; /* 1.0f */
extern const f32 lbl_80543908; /* 72.0f */
extern const f32 lbl_8054390C; /* 36.0f */

bool fn_800954B4(J2DPane* self, J2DPane* child); /* J2DPane::appendChild */
void fn_80402CE0(UnkPane* self, f32 scaleX, f32 scaleY);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_804083D8(UnkScreen_804083D8* self) {
    f32 ratioX = self->mAreas[0].mBase->getInitWidth() / lbl_80543908;
    f32 ratioY = self->mAreas[0].mBase->getInitHeight() / lbl_8054390C;
    self->unk_0x42E = 30;

    for (s32 i = 0; i < 8; i++) {
        if (i == self->unk_0x340) {
            fn_80402CE0(self->mAreas[i].mBase, lbl_805438BC / ratioX, lbl_805438BC / ratioY);
            self->mAreas[i].mPicture->mPane->resize(lbl_80543908, lbl_8054390C);
            self->mAreas[i].mText->mPane->move(
                self->mAreas[i].mText->getInitPosX() + (self->mAreas[i].mBase->getInitPosX() - self->mAreas[i].mBase->getPosX()),
                self->mAreas[i].mText->getInitPosY() + (self->mAreas[i].mBase->getInitPosY() - self->mAreas[i].mBase->getPosY()));
            ((J2DPicture*)self->mAreas[i].mBase->mPane)->setBlackWhite(self->mSelectedBlack[0], self->mSelectedWhite[0]);
            ((J2DPicture*)self->mAreas[i].mPicture->mPane)->setBlackWhite(self->mSelectedBlack[1], self->mSelectedWhite[1]);
            ((J2DTextBox*)self->mAreas[i].mText->mPane)->setBlackWhite(self->mSelectedBlack[2], self->mSelectedWhite[2]);
        } else {
            fn_80402CE0(self->mAreas[i].mBase, lbl_805438BC, lbl_805438BC);
            self->mAreas[i].mPicture->mPane->resize(self->mAreas[i].mPicture->getInitWidth(), self->mAreas[i].mPicture->getInitHeight());
            self->mAreas[i].mText->mPane->move(self->mAreas[i].mText->getInitPosX(), self->mAreas[i].mText->getInitPosY());
            ((J2DPicture*)self->mAreas[i].mBase->mPane)->setBlackWhite(self->mBlack[0], self->mWhite[0]);
            ((J2DPicture*)self->mAreas[i].mPicture->mPane)->setBlackWhite(self->mBlack[1], self->mWhite[1]);
            ((J2DTextBox*)self->mAreas[i].mText->mPane)->setBlackWhite(self->mBlack[2], self->mWhite[2]);
        }
    }

    /* the selected area goes last, so it's drawn on top */
    if (self->unk_0x340 < 8) {
        for (s32 i = 0; i < 8; i++) {
            if (i != self->unk_0x340) {
                fn_800954B4(self->mScreen->search('Ndata01'), self->mAreas[i].mBase->mPane);
            }
        }
        fn_800954B4(self->mScreen->search('Ndata01'), self->mAreas[self->unk_0x340].mBase->mPane);
    }
}
#pragma cplusplus reset
