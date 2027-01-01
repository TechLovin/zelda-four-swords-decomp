// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

#define ENTRY_MAX 42

/* same object as in text_8039A510.c */
typedef struct UnkStruct_8039A510 {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ u32 unk_0x03C; /* flags of lines 0-31 */
    /* 0x040 */ u32 unk_0x040; /* flags of lines 32-63 */
    /* 0x044 */ f32 unk_0x044;
    /* 0x048 */ f32 unk_0x048;
    /* 0x04C */ f32 unk_0x04C[ENTRY_MAX]; /* line widths */
    /* 0x0F4 */ f32 unk_0x0F4[ENTRY_MAX];
    /* 0x19C */ u8 unk_0x19C[0xE8];
} UnkStruct_8039A510; // size 0x284

typedef struct UnkStruct_3B8 {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ u16 unk_0x28; /* flags */
} UnkStruct_3B8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xE8];
    /* 0x0E8 */ f32 unk_0x0E8;
    /* 0x0EC */ f32 unk_0x0EC;
    /* 0x0F0 */ f32 unk_0x0F0;
    /* 0x0F4 */ u8 unk_0x0F4[0x16C - 0xF4];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x3B8 - 0x170];
    /* 0x3B8 */ UnkStruct_3B8* unk_0x3B8;
} UnkActor;

/* same object as in text_8039CDF8.c */
typedef struct UnkStruct_8039D0DC {
    /* 0x000 */ u8 unk_0x000[0x38];
    /* 0x038 */ UnkStruct_8039A510 unk_0x038;
    /* 0x2BC */ u8 unk_0x2BC[0x4];
    /* 0x2C0 */ char* unk_0x2C0;
    /* 0x2C4 */ char* unk_0x2C4;
    /* 0x2C8 */ u8 unk_0x2C8[0x4];
    /* 0x2CC */ s32 unk_0x2CC; /* line */
    /* 0x2D0 */ s32 unk_0x2D0; /* length of the text */
    /* 0x2D4 */ u8 unk_0x2D4;
    /* 0x2D5 */ u8 unk_0x2D5;
    /* 0x2D6 */ u8 unk_0x2D6; /* the line still has to be centered */
    /* 0x2D8 */ UnkActor* unk_0x2D8;
} UnkStruct_8039D0DC;

extern "C" {
extern char lbl_8050E528[];        /* buffer for the cursor tag */
extern const f32 lbl_805431E4;     /* 0.5f */
extern const f32 lbl_805431E8;     /* 3.0f */
extern const char lbl_80543298[8]; /* "\x1BCR[%d]" */

int fn_8006B414(char* str, u32 size, const char* format, ...); /* snprintf */
char* fn_8006D950(char* dst, const char* src);                 /* strcat */
u32 strlen(const char* str);
}

static inline BOOL isLineFlagSet(UnkStruct_8039A510* self, s32 line) {
    if (line < 32) {
        return ((u64)self->unk_0x03C & (1 << line)) != 0 ? TRUE : FALSE;
    } else if (line < 64) {
        return ((u64)self->unk_0x040 & (1 << (line - 32))) != 0 ? TRUE : FALSE;
    }
    return FALSE;
}

static inline f32 getLineWidth(UnkStruct_8039A510* self, s32 line) {
    return self->unk_0x04C[line];
}

/* space between the characters of a line: none after the last one */
static inline f32 getLineSpacing(UnkStruct_8039A510* self, s32 line) {
    return self->unk_0x0F4[line] - lbl_805431E8;
}

static inline s32 getCenterOffset(f32 boxWidth, f32 lineWidth) {
    f32 space = boxWidth - lineWidth;

    return space * lbl_805431E4 + lbl_805431E4;
}

static inline s32 getLineOffset(UnkStruct_8039D0DC* self, s32 line) {
    f32 boxWidth;
    f32 lineWidth;

    if (!(self->unk_0x2D8->unk_0x3B8->unk_0x28 & 0x40)) {
        boxWidth = self->unk_0x2D8->unk_0x0E8;
        lineWidth = getLineWidth(&self->unk_0x038, line);
    } else {
        f32 spacing;
        f32 width;

        boxWidth = self->unk_0x2D8->unk_0x0F0;
        spacing = getLineSpacing(&self->unk_0x038, line);
        width = getLineWidth(&self->unk_0x038, line);
        lineWidth = width + spacing;
    }
    return getCenterOffset(boxWidth, lineWidth);
}

/* appends a one-character string to both texts */
static inline void appendCharacter(UnkStruct_8039D0DC* self, const char* text) {
    fn_8006D950(self->unk_0x2C0, text);
    fn_8006D950(self->unk_0x2C4, text);
    self->unk_0x2D0++;
}

extern "C" void fn_8039C9A0(UnkStruct_8039D0DC* self, s32 number) {
    u8 started = FALSE;
    u8 negative = FALSE;
    char text[3];
    s32 digit;
    s32 rest;

    if (number < 0) {
        number *= -1;
        negative = TRUE;
    }

    if (self->unk_0x2D6) {
        s32 line = self->unk_0x2CC;

        if (!isLineFlagSet(&self->unk_0x038, line)) {
            if (self->unk_0x2D8->unk_0x16C == 0 || !isLineFlagSet(&self->unk_0x038, line)) {
                s32 offset = getLineOffset(self, line);

                if (offset > 0) {
                    fn_8006B414(lbl_8050E528, 15, lbl_80543298, offset);
                    fn_8006D950(self->unk_0x2C0, lbl_8050E528);
                    fn_8006D950(self->unk_0x2C4, lbl_8050E528);
                    self->unk_0x2D0 += strlen(lbl_8050E528);
                }
            }
            self->unk_0x2D6 = FALSE;
        }
    }

    text[0] = text[1] = text[2] = '\0';
    if (negative) {
        text[0] = '-';
        appendCharacter(self, text);
    }

    digit = number / 10000;
    rest = number % 10000;
    if (digit != 0) {
        text[0] = digit + '0';
        started = TRUE;
        appendCharacter(self, text);
    }

    digit = rest / 1000;
    rest %= 1000;
    if (digit != 0 || started) {
        text[0] = digit + '0';
        started = TRUE;
        appendCharacter(self, text);
    }

    digit = rest / 100;
    rest %= 100;
    if (digit != 0 || started) {
        text[0] = digit + '0';
        started = TRUE;
        appendCharacter(self, text);
    }

    digit = rest / 10;
    rest %= 10;
    if (digit != 0 || started) {
        text[0] = digit + '0';
        appendCharacter(self, text);
    }

    text[0] = rest + '0';
    appendCharacter(self, text);
}
