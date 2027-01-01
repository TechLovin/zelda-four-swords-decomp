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
extern const f32 lbl_80543220; /* 2.0f */
extern const f32 lbl_80543294; /* 6.0f */
}

/* Measures the lines of a message (names inferred), same struct as in text_80398EF4.c */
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

    /* The closing mark: counts twice in the width and spacing */
    void addDoubleCharacter(int chr, f32 ratio) {
        JUTFontWidth width;
        mFont->getWidthEntry(chr, &width);
        mLineWidth[mLine] += lbl_80543220 * (ratio * (mScaleX * (s32)width.field_0x1));
        mLineSpacing[mLine] += lbl_80543294;
        mLineCharCount[mLine]++;
    }
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8039934C(UnkStruct_80398EF4* self, s32 minutes, s32 seconds) {
    f32 ratio = self->mFontSizeX / self->mFont->getCellWidth();

    if (minutes > 0) {
        if (minutes > 99) {
            minutes = 99;
            seconds = 59;
        }
        s32 tens = minutes / 10;
        s32 ones = minutes % 10;
        if (tens > 0) {
            self->addCharacter(tens + '0', ratio);
        }
        self->addCharacter(ones + '0', ratio);
        self->addCharacter('\'', ratio);
    }

    if (seconds > 59) {
        seconds = 59;
    }
    s32 tens = seconds / 10;
    s32 ones = seconds % 10;
    if (tens > 0 || minutes > 0) {
        self->addCharacter(tens + '0', ratio);
    }
    self->addCharacter(ones + '0', ratio);
    self->addDoubleCharacter('\'', ratio);
}
#pragma cplusplus reset
