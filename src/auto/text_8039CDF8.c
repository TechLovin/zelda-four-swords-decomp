// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

#define ENTRY_MAX 42
#define ICON_MAX 3
#define SYMBOL_MAX 12

/* same object as in text_8039A510.c */
typedef struct UnkStruct_8039A510 {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ u32 unk_0x03C; /* flags of lines 0-31 */
    /* 0x040 */ u32 unk_0x040; /* flags of lines 32-63 */
    /* 0x044 */ f32 unk_0x044;
    /* 0x048 */ f32 unk_0x048;
    /* 0x04C */ f32 unk_0x04C[ENTRY_MAX]; /* line widths */
    /* 0x0F4 */ f32 unk_0x0F4[ENTRY_MAX];
    /* 0x19C */ f32 unk_0x19C[ICON_MAX];
    /* 0x1A8 */ f32 unk_0x1A8[SYMBOL_MAX];
    /* 0x1D8 */ u8 unk_0x1D8[0x16];
    /* 0x1EE */ u8 unk_0x1EE[ICON_MAX];
    /* 0x1F1 */ u8 unk_0x1F1[SYMBOL_MAX];
    /* 0x1FD */ u8 unk_0x1FD[0x5];
    /* 0x202 */ s8 unk_0x202[ENTRY_MAX];
    /* 0x22C */ u8 unk_0x22C[0x58];
} UnkStruct_8039A510;

typedef struct UnkStruct_3B8 {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ u16 unk_0x28; /* flags */
} UnkStruct_3B8;

typedef struct UnkSymbol {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ u8 unk_0x8; /* 0xFF: free */
} UnkSymbol;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x68];
    /* 0x068 */ UnkSymbol* unk_0x068[SYMBOL_MAX];
    /* 0x098 */ u8 unk_0x098[0xE8 - 0x98];
    /* 0x0E8 */ f32 unk_0x0E8;
    /* 0x0EC */ f32 unk_0x0EC;
    /* 0x0F0 */ f32 unk_0x0F0;
    /* 0x0F4 */ u8 unk_0x0F4[0x15C - 0xF4];
    /* 0x15C */ s32 unk_0x15C;
    /* 0x160 */ u8 unk_0x160[0xC];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x3B8 - 0x170];
    /* 0x3B8 */ UnkStruct_3B8* unk_0x3B8;
} UnkActor;

typedef struct UnkStruct_8039D0DC {
    /* 0x000 */ u8 unk_0x000[0x38];
    /* 0x038 */ UnkStruct_8039A510 unk_0x038;
    /* 0x2BC */ u8 unk_0x2BC[0x4];
    /* 0x2C0 */ char* unk_0x2C0;
    /* 0x2C4 */ char* unk_0x2C4;
    /* 0x2C8 */ u8 unk_0x2C8[0x4];
    /* 0x2CC */ s32 unk_0x2CC; /* line */
    /* 0x2D0 */ s32 unk_0x2D0;
    /* 0x2D4 */ u8 unk_0x2D4;
    /* 0x2D5 */ u8 unk_0x2D5;
    /* 0x2D8 */ UnkActor* unk_0x2D8;
} UnkStruct_8039D0DC;

extern const char lbl_805432B8[3]; /* "  " */

extern "C" char* fn_8006D950(char* dst, const char* src); /* strcat */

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
    return self->unk_0x0F4[line] - 3.0f;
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
    return (boxWidth - lineWidth) / 2.0f + 0.5f;
}

/* line of a symbol in its page */
static inline s32 getSymbolLine(UnkStruct_8039A510* self, u8 index, s32 page) {
    s32 pageLine = self->unk_0x202[page];
    s32 line = self->unk_0x1F1[index];
    return line - pageLine - 1;
}

static inline s32 getNextSymbolLine(UnkStruct_8039D0DC* self) {
    s32 line = self->unk_0x038.unk_0x1F1[self->unk_0x2D5];
    s32 pageLine = self->unk_0x038.unk_0x202[self->unk_0x2D8->unk_0x15C];
    return line - pageLine - 1;
}

/* first line of a page */
static inline s32 getPageLine(UnkStruct_8039A510* self, s32 page) {
    return self->unk_0x202[page];
}

/* puts a symbol in the first free slot */
static inline void UnkActor_addSymbol(UnkActor* actor, f32 x, f32 y, u8 symbol) {
    s32 i;

    for (i = 0; i < SYMBOL_MAX; i++) {
        if (actor->unk_0x068[i]->unk_0x8 == 0xFF) {
            actor->unk_0x068[i]->x = x;
            actor->unk_0x068[i]->y = y;
            actor->unk_0x068[i]->unk_0x8 = symbol;
            break;
        }
    }
}

extern "C" void fn_8039CDF8(UnkStruct_8039D0DC* self, u8 symbol) {
    s32 offset;
    s32 line;

    if (self->unk_0x2CC > self->unk_0x038.unk_0x202[self->unk_0x2D8->unk_0x15C]) {
        fn_8006D950(self->unk_0x2C0, lbl_805432B8);
        fn_8006D950(self->unk_0x2C4, lbl_805432B8);
        self->unk_0x2D0 += 4;
    } else {
        self->unk_0x2D5++;
        return;
    }

    offset = 0;
    line = self->unk_0x2CC;
    if (!isLineFlagSet(&self->unk_0x038, line) &&
        (self->unk_0x2D8->unk_0x16C == 0 || !isLineFlagSet(&self->unk_0x038, line))) {
        offset = getLineOffset(self, line);
    }
    UnkActor_addSymbol(
        self->unk_0x2D8, offset + self->unk_0x038.unk_0x1A8[self->unk_0x2D5],
        getSymbolLine(&self->unk_0x038, self->unk_0x2D5, self->unk_0x2D8->unk_0x15C), symbol);
    self->unk_0x2D5++;
}
