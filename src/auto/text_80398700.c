// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

#define ENTRY_MAX 42
#define CHANNEL_MAX 15

/* JUTFont::TWidth */
typedef struct JUTFontWidth {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
} JUTFontWidth;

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

    int getWidth(int chr) const {
        JUTFontWidth width;
        getWidthEntry(chr, &width);
        return width.unk_0x1;
    }
};

/* same object as in text_8039A350.c */
typedef struct UnkStruct_8039A510 {
    /* 0x000 */ u8 unk_0x000[0x38];
    /* 0x038 */ JUTFont* mFont;
    /* 0x03C */ s32 unk_0x03C;
    /* 0x040 */ s32 unk_0x040;
    /* 0x044 */ f32 unk_0x044;
    /* 0x048 */ f32 unk_0x048;
    /* 0x04C */ f32 unk_0x04C[ENTRY_MAX]; /* line widths */
    /* 0x0F4 */ f32 unk_0x0F4[ENTRY_MAX];
    /* 0x19C */ f32 unk_0x19C[CHANNEL_MAX];
    /* 0x1D8 */ u8 unk_0x1D8[0x10];
    /* 0x1E8 */ u8 unk_0x1E8;
    /* 0x1E9 */ u8 unk_0x1E9[0x5];
    /* 0x1EE */ u8 unk_0x1EE[CHANNEL_MAX];
    /* 0x1FD */ u8 unk_0x1FD;
    /* 0x1FE */ u8 unk_0x1FE[3];
    /* 0x201 */ u8 unk_0x201; /* line: index into unk_0x04C, unk_0x0F4 and unk_0x22D */
    /* 0x202 */ s8 unk_0x202[ENTRY_MAX];
    /* 0x22C */ s8 unk_0x22C;
    /* 0x22D */ u8 unk_0x22D[ENTRY_MAX]; /* characters per line */
    /* 0x257 */ u8 unk_0x257[ENTRY_MAX];
    /* 0x281 */ u8 unk_0x281; /* index into unk_0x202 and unk_0x257 */
    /* 0x282 */ u8 unk_0x282;
} UnkStruct_8039A510;

extern "C" {
extern const f32 lbl_805431E8; /* 3.0f */

extern const char lbl_80475768[]; /* string pool of the original file */
extern const char lbl_80543244[7]; /* " cocco" */
extern const char lbl_8054324C[8]; /* " coccos" */
extern const char lbl_80543254[7]; /* " baddy" */
extern const char lbl_8054325C[6]; /* " time" */
extern const char lbl_80543264[7]; /* " times" */
extern const char lbl_8054326C[8]; /* " system" */
extern const char lbl_80543274[7]; /* " thief" */
extern const char lbl_8054327C[6]; /* " mole" */
extern const char lbl_80543284[7]; /* " moles" */
extern const char lbl_8054328C[8]; /* " return" */

char* fn_8006D950(char* dst, const char* src); /* strcat */
}

extern "C" void fn_80398700(UnkStruct_8039A510* self, u8 kind, s32 count) {
    const char* strings = lbl_80475768;
    f32 scale = self->unk_0x048 / self->mFont->getCellWidth();
    char text[15];
    char* p = text;
    s32 i;

    text[0] = '\0';
    text[1] = '\0';
    text[2] = '\0';
    text[3] = '\0';
    text[4] = '\0';
    text[5] = '\0';
    text[6] = '\0';
    text[7] = '\0';
    text[8] = '\0';
    text[9] = '\0';
    text[10] = '\0';
    text[11] = '\0';
    text[12] = '\0';
    text[13] = '\0';
    text[14] = '\0';

    switch (kind) {
        case 0:
            break;
        case 1:
            if (count == 1) {
                fn_8006D950(p, strings + 0x788);
            } else {
                fn_8006D950(p, strings + 0x794);
            }
            break;
        case 2:
            if (count == 1) {
                fn_8006D950(p, lbl_80543244);
            } else {
                fn_8006D950(p, lbl_8054324C);
            }
            break;
        case 3:
            if (count == 1) {
                fn_8006D950(p, lbl_80543254);
            } else {
                fn_8006D950(p, strings + 0x7A0);
            }
            break;
        case 4:
            if (count == 1) {
                fn_8006D950(p, lbl_8054325C);
            } else {
                fn_8006D950(p, lbl_80543264);
            }
            break;
        case 5:
            if (count == 1) {
                fn_8006D950(p, lbl_8054326C);
            } else {
                fn_8006D950(p, strings + 0x7AC);
            }
            break;
        case 6:
            if (count == 1) {
                fn_8006D950(p, lbl_80543274);
            } else {
                fn_8006D950(p, strings + 0x7B8);
            }
            break;
        case 7:
            if (count == 1) {
                fn_8006D950(p, lbl_8054327C);
            } else {
                fn_8006D950(p, lbl_80543284);
            }
            break;
        case 8:
            if (count == 1) {
                fn_8006D950(p, lbl_8054328C);
            } else {
                fn_8006D950(p, strings + 0x7C4);
            }
            break;
        case 9:
            if (count == 1) {
                fn_8006D950(p, strings + 0x7D0);
            } else {
                fn_8006D950(p, strings + 0x7E0);
            }
            break;
    }

    i = 0;
    while (*p != '\0') {
        self->unk_0x04C[self->unk_0x201] += scale * (self->unk_0x044 * self->mFont->getWidth(*p));
        self->unk_0x0F4[self->unk_0x201] += lbl_805431E8;
        self->unk_0x22D[self->unk_0x201]++;
        p++;
        i++;
        if (i >= 15) {
            break;
        }
    }
}
