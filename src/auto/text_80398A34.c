// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* JUTFont::TWidth */
struct JUTFontWidth {
    /* 0x0 */ u8 field_0x0;
    /* 0x1 */ u8 field_0x1;
};

/* JUTFont's virtual functions (names from JSystem, inferred) */
class JUTFont {
public:
    /* 0x08 */ virtual ~JUTFont();
    /* 0x0C */ virtual void setGX();
    /* 0x10 */ virtual void setGX(const void* color1, const void* color2);
    /* 0x14 */ virtual f32 drawChar_scale(f32 x, f32 y, f32 width, f32 height, int chr, bool flag);
    /* 0x18 */ virtual int getLeading() const;
    /* 0x1C */ virtual int getAscent() const;
    /* 0x20 */ virtual int getDescent() const;
    /* 0x24 */ virtual int getHeight() const;
    /* 0x28 */ virtual int getWidth() const;
    /* 0x2C */ virtual void getWidthEntry(int chr, JUTFontWidth* width) const;
    /* 0x30 */ virtual int getCellWidth() const;
};

extern "C" {
extern const f32 lbl_805431E8; /* 3.0f */
}

/* Measures the lines of a message (names inferred), same object as in text_80398EF4.c */
struct UnkStruct_80398EF4 {
    /* 0x000 */ u8 unk_0x000[0x38];
    /* 0x038 */ JUTFont* mFont;
    /* 0x03C */ u8 unk_0x03C[0x44 - 0x3C];
    /* 0x044 */ f32 mScaleX;
    /* 0x048 */ f32 mFontSizeX;
    /* 0x04C */ f32 mLineWidth[42];
    /* 0x0F4 */ f32 mLineSpacing[42];
    /* 0x19C */ u8 unk_0x19C[0x201 - 0x19C];
    /* 0x201 */ u8 mLine;
    /* 0x202 */ u8 unk_0x202[0x22D - 0x202];
    /* 0x22D */ u8 mLineCharCount[42];

    void addCharacter(int chr, f32 ratio) {
        JUTFontWidth width;
        mFont->getWidthEntry(chr, &width);
        mLineWidth[mLine] += ratio * (mScaleX * (s32)width.field_0x1);
        mLineSpacing[mLine] += lbl_805431E8;
        mLineCharCount[mLine]++;
    }
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80398A34(UnkStruct_80398EF4* self, s32 value) {
    bool started = false;
    f32 ratio = self->mFontSizeX / self->mFont->getCellWidth();
    s32 digit;

    if (value < 0) {
        value *= -1;
        self->addCharacter('-', ratio);
    }

    digit = value / 10000;
    value %= 10000;
    if (digit != 0) {
        started = true;
        self->addCharacter(digit + '0', ratio);
    }

    digit = value / 1000;
    value %= 1000;
    if (digit != 0 || started) {
        started = true;
        self->addCharacter(digit + '0', ratio);
    }

    digit = value / 100;
    value %= 100;
    if (digit != 0 || started) {
        started = true;
        self->addCharacter(digit + '0', ratio);
    }

    digit = value / 10;
    value %= 10;
    if (digit != 0 || started) {
        self->addCharacter(digit + '0', ratio);
    }

    self->addCharacter(value + '0', ratio);
}
#pragma cplusplus reset
