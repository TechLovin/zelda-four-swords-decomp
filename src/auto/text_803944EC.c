// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

extern const f32 lbl_805431DC; /* 0.0f */

#pragma cplusplus on

/* names from JSystem, inferred */
class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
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

    /* 0x004 */ u8 unk_0x004[0x100 - 0x004];
};

class J2DTextBox : public J2DPane {
public:
    struct TFontSize {
        /* 0x0 */ f32 mSizeX;
        /* 0x4 */ f32 mSizeY;
    };

    void setFontSize(f32 sizeX, f32 sizeY) {
        mFontSizeX = sizeX > 0.0f ? sizeX : 0.0f;
        mFontSizeY = sizeY > 0.0f ? sizeY : 0.0f;
    }

    void setFontSize(TFontSize size) { setFontSize(size.mSizeX, size.mSizeY); }

    void setLineSpace(f32 space) { mLineSpace = space; }

    /* 0x100 */ u8 unk_0x100[0x118 - 0x100];
    /* 0x118 */ f32 mLineSpace;
    /* 0x11C */ f32 mFontSizeX;
    /* 0x120 */ f32 mFontSizeY;
};

struct MessageWindow {
    void setScale(f32 scale, f32 fontSize) {
        unk_0x2C8 = scale;
        unk_0x07C = scale;
        unk_0x080 = fontSize;
    }

    /* 0x000 */ u8 unk_0x000[0x7C];
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ u8 unk_0x084[0x2C8 - 0x084];
    /* 0x2C8 */ f32 unk_0x2C8;
};

struct MessageText {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ MessageWindow* mWindow;
    /* 0x18 */ u8 unk_0x18[0x20 - 0x18];
    /* 0x20 */ J2DPane* mScreen;
    /* 0x24 */ u8 unk_0x24[0x60 - 0x24];
    /* 0x60 */ J2DTextBox::TFontSize mFontSize;
    /* 0x68 */ u8 unk_0x68[0xB0 - 0x68];
    /* 0xB0 */ f32 mLineSpace;
    /* 0xB4 */ f32 mScale;
};

extern "C" void fn_803944EC(MessageText* self, f32 scale) {
    J2DTextBox::TFontSize size;
    MessageWindow* window;

    self->mScale = scale;
    size.mSizeX = self->mFontSize.mSizeX * scale;
    size.mSizeY = self->mFontSize.mSizeY * scale;

    ((J2DTextBox*)self->mScreen->search('Tm01'))->setFontSize(size);
    ((J2DTextBox*)self->mScreen->search('Tm01'))->setLineSpace(self->mLineSpace * scale);
    ((J2DTextBox*)self->mScreen->search('Tm02'))->setFontSize(size);
    ((J2DTextBox*)self->mScreen->search('Tm02'))->setLineSpace(self->mLineSpace * scale);

    window = self->mWindow;
    window->unk_0x2C8 = scale;
    window->unk_0x07C = scale;
    window->unk_0x080 = self->mFontSize.mSizeX;
}
#pragma cplusplus reset
