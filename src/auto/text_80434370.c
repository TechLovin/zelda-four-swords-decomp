// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

/* names from JSystem, inferred */
class JUTFont {
public:
    /* 0x08 */ virtual ~JUTFont();
    /* 0x0C */ virtual void setGX();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual int getLeading() const;
    /* 0x1C */ virtual int getAscent() const;
    /* 0x20 */ virtual int getDescent() const;
    /* 0x24 */ virtual int getHeight() const;
    /* 0x28 */ virtual int getWidth() const;
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual int getCellWidth() const;
};

struct TBox2 {
    f32 getWidth() const { return right - left; }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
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

    f32 getWidth() const { return mBounds.getWidth(); }

    /* 0x004 */ u8 unk_0x004[0x20 - 0x4];
    /* 0x020 */ TBox2 mBounds;
    /* 0x030 */ u8 unk_0x030[0x11C - 0x30];
};

class J2DTextBox : public J2DPane {
public:
    f32 getFontSizeX() const { return mFontSizeX; }

    /* 0x11C */ f32 mFontSizeX;
};

/* full layout in text_8038DA00.c */
struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x154];
    /* 0x154 */ JUTFont* mFont;
};

/* same screen as in text_804361A8.c: two or three on / off options */
class UnkClass_804361A8 {
public:
    s16 getCursor() const { return mCursor; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ u8 unk_0x08[0x40 - 0x8];
    /* 0x40 */ f32 unk_0x40;      /* x offset that centers the selected text */
    /* 0x44 */ u8 unk_0x44[0x48 - 0x44];
    /* 0x48 */ f32 mTextWidth[3]; /* unscaled widths of the option texts */
    /* 0x54 */ s32 unk_0x54;
    /* 0x58 */ u8 unk_0x58[0x5A - 0x58];
    /* 0x5A */ s16 mCursor;
    /* 0x5C */ u8 unk_0x5C[0x68 - 0x5C];
    /* 0x68 */ u8 mOptions[3];
    /* 0x6B */ u8 mState;
    /* 0x6C */ u8 mMode; /* 0: two options, otherwise three */
};

extern "C" {
extern UnkStruct_8053AD78* lbl_8053AD78;
extern const f32 lbl_80543BC8; /* 0.5f */

char* fn_8009F0D0(J2DPane* self); /* J2DTextBox::getStringPtr */
f32 fn_803832BC(char* dst, u32 messageId, s32 number, char* line2, char* line3);
void fn_80434370(UnkClass_804361A8* self);
}
#pragma cplusplus reset

#pragma cplusplus on
void fn_80434370(UnkClass_804361A8* self) {
    f32 fontSize = ((J2DTextBox*)self->mScreen->search('Ta01'))->getFontSizeX();
    f32 scale = fontSize / lbl_8053AD78->mFont->getCellWidth();
    s16 cursor = self->mCursor;

    if (cursor == 0) {
        if (self->mOptions[0] == 1) {
            self->mOptions[0] = 0;
            self->mTextWidth[0] = fn_803832BC(fn_8009F0D0(self->mScreen->search('Ta01')), 0xFD, 0, 0, 0);
        } else {
            self->mOptions[0] = 1;
            self->mTextWidth[0] = fn_803832BC(fn_8009F0D0(self->mScreen->search('Ta01')), 0xFC, 0, 0, 0);
        }
        self->unk_0x40 = (self->mScreen->search('Ta01')->getWidth() - self->mTextWidth[0] * scale) / 2.0f;
    } else if (cursor == 1) {
        if (self->mMode == 0) {
            if (self->mOptions[1] == 1) {
                self->mOptions[1] = 0;
                self->mTextWidth[1] = fn_803832BC(fn_8009F0D0(self->mScreen->search('Ta02')), 0xFD, 0, 0, 0);
            } else {
                self->mOptions[1] = 1;
                self->mTextWidth[1] = fn_803832BC(fn_8009F0D0(self->mScreen->search('Ta02')), 0xFC, 0, 0, 0);
            }
        } else {
            if (self->mOptions[1] == 1) {
                self->mOptions[1] = 0;
                self->mTextWidth[1] = fn_803832BC(fn_8009F0D0(self->mScreen->search('Ta02')), 0xFF, 0, 0, 0);
            } else {
                self->mOptions[1] = 1;
                self->mTextWidth[1] = fn_803832BC(fn_8009F0D0(self->mScreen->search('Ta02')), 0xFE, 0, 0, 0);
            }
        }
        self->unk_0x40 = (self->mScreen->search('Ta02')->getWidth() - self->mTextWidth[1] * scale) / 2.0f;
    } else if (cursor == 2 && self->mMode == 1) {
        if (self->mOptions[2] == 1) {
            self->mOptions[2] = 0;
            self->mTextWidth[2] = fn_803832BC(fn_8009F0D0(self->mScreen->search('Ta03')), 0xFD, 0, 0, 0);
        } else {
            self->mOptions[2] = 1;
            self->mTextWidth[2] = fn_803832BC(fn_8009F0D0(self->mScreen->search('Ta03')), 0xFC, 0, 0, 0);
        }
    }
}
#pragma cplusplus reset
