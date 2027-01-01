/* Functions from 0x8039C258 to 0x8039C630, found by decomp-toolkit. */
#include "common.h"

#pragma exceptions on

#define GLYPH_SPACE 0x1420

/* same object as in text_8039CDF8.c */
typedef struct UnkStruct_8039D0DC {
    /* 0x000 */ u8 unk_0x000[0x2C0];
    /* 0x2C0 */ char* unk_0x2C0;
    /* 0x2C4 */ char* unk_0x2C4;
    /* 0x2C8 */ u8 unk_0x2C8[0x8];
    /* 0x2D0 */ s32 unk_0x2D0; /* length of the text */
} UnkStruct_8039D0DC;

typedef struct GlyphEntry {
    /* 0x0 */ u16 mCode; /* Shift-JIS, 0xFFFF: end of the table */
    /* 0x2 */ u16 mGlyph;
} GlyphEntry;

extern const GlyphEntry lbl_80475830[];

static inline u16 getGlyph(u16 code) {
    s32 i;

    for (i = 0; lbl_80475830[i].mCode != 0xFFFF; i++) {
        if (code == lbl_80475830[i].mCode) {
            return lbl_80475830[i].mGlyph;
        }
    }
    return GLYPH_SPACE;
}

static inline void addCharacter(UnkStruct_8039D0DC* self, u16 code) {
    u16 glyph = getGlyph(code);

    self->unk_0x2C0[self->unk_0x2D0++] = glyph >> 8;
    self->unk_0x2C0[self->unk_0x2D0++] = glyph;
}

void fn_8039C258(UnkStruct_8039D0DC* self, s32 number) {
    u8 started = FALSE;
    s32 digit;
    s32 code;

    if (number < 0) {
        number *= -1;
        addCharacter(self, '-');
    }

    digit = number / 10000;
    number %= 10000;
    if (digit != 0) {
        code = digit + '0';
        started = TRUE;
        addCharacter(self, code);
    }

    digit = number / 1000;
    number %= 1000;
    if (digit != 0 || started) {
        code = digit + '0';
        started = TRUE;
        addCharacter(self, code);
    }

    digit = number / 100;
    number %= 100;
    if (digit != 0 || started) {
        code = digit + '0';
        started = TRUE;
        addCharacter(self, code);
    }

    digit = number / 10;
    number %= 10;
    if (digit != 0 || started) {
        code = digit + '0';
        addCharacter(self, code);
    }

    code = number + '0';
    addCharacter(self, code);
}
