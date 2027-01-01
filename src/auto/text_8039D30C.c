/* Functions from 0x8039D30C to 0x8039D770, found by decomp-toolkit. */
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

#define ENTRY_MAX 42
#define ICON_MAX 3
#define ICON_TAG -2
#define LINE_LENGTH 28

/* same object as in text_8039A510.c */
typedef struct UnkStruct_8039A510 {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ u32 unk_0x03C; /* flags of lines 0-31 */
    /* 0x040 */ u32 unk_0x040; /* flags of lines 32-63 */
    /* 0x044 */ u8 unk_0x044[0x1EE - 0x44];
    /* 0x1EE */ u8 unk_0x1EE[ICON_MAX]; /* icon lines */
    /* 0x1F1 */ u8 unk_0x1F1[0x1FE - 0x1F1];
    /* 0x1FE */ s8 unk_0x1FE[ICON_MAX]; /* icon columns */
    /* 0x201 */ u8 unk_0x201;
    /* 0x202 */ s8 unk_0x202[ENTRY_MAX]; /* first line of each page */
    /* 0x22C */ u8 unk_0x22C;
    /* 0x22D */ s8 unk_0x22D[ENTRY_MAX]; /* characters per line */
    /* 0x257 */ u8 unk_0x257[0x284 - 0x257];
} UnkStruct_8039A510; // size 0x284

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x15C];
    /* 0x15C */ s32 unk_0x15C; /* page */
    /* 0x160 */ u8 unk_0x160[0xC];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x1A1 - 0x170];
    /* 0x1A1 */ u8 unk_0x1A1;
    /* 0x1A2 */ u8 unk_0x1A2[0x3B2 - 0x1A2];
    /* 0x3B2 */ u8 unk_0x3B2[ICON_MAX];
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
    /* 0x2D4 */ u8 unk_0x2D4;  /* next icon */
    /* 0x2D5 */ u8 unk_0x2D5;
    /* 0x2D8 */ UnkActor* unk_0x2D8;
} UnkStruct_8039D0DC;

static inline BOOL isLineFlagSet(UnkStruct_8039A510* self, s32 line) {
    if (line < 32) {
        return ((u64)self->unk_0x03C & (1 << line)) != 0 ? TRUE : FALSE;
    } else if (line < 64) {
        return ((u64)self->unk_0x040 & (1 << (line - 32))) != 0 ? TRUE : FALSE;
    }
    return FALSE;
}

static inline s8 getIconLine(UnkStruct_8039A510* self, s32 icon) {
    return self->unk_0x1EE[icon];
}

/* first line of a page */
static inline s32 getPageLine(UnkStruct_8039A510* self, s32 page) {
    return self->unk_0x202[page];
}

static inline BOOL isFirstLine(s32 pageLine, u8 line) {
    return line - pageLine - 1 == 0;
}

static inline s32 getNextIconColumn(UnkStruct_8039D0DC* self, s32 offset) {
    s32 column = offset;
    column += self->unk_0x038.unk_0x1FE[self->unk_0x2D4];
    return column;
}

/* code of the next icon's line in its page */
static inline s32 getNextIconLineCode(UnkStruct_8039D0DC* self, s32 base) {
    return self->unk_0x038.unk_0x1EE[self->unk_0x2D4] + base -
           self->unk_0x038.unk_0x202[self->unk_0x2D8->unk_0x15C];
}

static inline BOOL isNextIconOnFirstLineA(UnkStruct_8039D0DC* self) {
    s32 pageLine = getPageLine(&self->unk_0x038, self->unk_0x2D8->unk_0x15C);
    u8 line = getIconLine(&self->unk_0x038, self->unk_0x2D4);
    return line - pageLine - 1 == 0;
}

static inline BOOL isNextIconOnFirstLineB(UnkStruct_8039D0DC* self) {
    u8 line = getIconLine(&self->unk_0x038, self->unk_0x2D4);
    s32 pageLine = getPageLine(&self->unk_0x038, self->unk_0x2D8->unk_0x15C);
    return line - pageLine - 1 == 0;
}

static inline BOOL isFirstLineC(u8 line, s8 pageLine) {
    return line - pageLine - 1 == 0;
}

static inline BOOL isFirstLineD(u8 line, s32 pageLine) {
    return line - (pageLine + 1) == 0;
}

static inline BOOL isFirstLineE(u8 line, s32 pageLine) {
    s32 row = line;
    row -= pageLine;
    return row - 1 == 0;
}

static inline s8 getPageLineF(UnkStruct_8039A510* self, s32 page) {
    return self->unk_0x202[page];
}

static inline BOOL isFirstLineF(s8 line, s8 pageLine) {
    return (u8)line - pageLine - 1 == 0;
}

static inline u8 getPageLineG(UnkStruct_8039A510* self, s32 page) {
    return self->unk_0x202[page];
}

static inline BOOL isFirstLineG(u8 line, s8 pageLine) {
    return line - pageLine - 1 == 0;
}

static inline BOOL isFirstLineH(u8 line, s32 pageLine) {
    return -pageLine + line - 1 == 0;
}

/* appends the position of the next icon: each icon has its own range of codes */
static inline void addIconPos(UnkStruct_8039D0DC* self, s32 offset, s32 base) {
    self->unk_0x2C0[self->unk_0x2D0++] = ICON_TAG;
    self->unk_0x2C0[self->unk_0x2D0++] = getNextIconColumn(self, offset) + base;
    self->unk_0x2C0[self->unk_0x2D0++] = ICON_TAG;
    if (self->unk_0x2D8->unk_0x1A1 && isFirstLine(getPageLine(&self->unk_0x038, self->unk_0x2D8->unk_0x15C),
                                                  getIconLine(&self->unk_0x038, self->unk_0x2D4))) {
        self->unk_0x2C0[self->unk_0x2D0++] = getNextIconLineCode(self, base + 0x20);
    } else {
        self->unk_0x2C0[self->unk_0x2D0++] = getNextIconLineCode(self, base + 0x1F);
    }
}

extern "C" void fn_8039D30C(UnkStruct_8039D0DC* self, u8 arg1) {
    s32 offset = 0;
    s32 line = self->unk_0x2CC;

    if (!isLineFlagSet(&self->unk_0x038, line) &&
        (self->unk_0x2D8->unk_0x16C == 0 || !isLineFlagSet(&self->unk_0x038, line))) {
        offset = (LINE_LENGTH - self->unk_0x038.unk_0x22D[line]) / 2;
    }

    switch (self->unk_0x2D4) {
        case 0:
            self->unk_0x2C0[self->unk_0x2D0++] = ICON_TAG;
            self->unk_0x2C0[self->unk_0x2D0++] = getNextIconColumn(self, offset);
            self->unk_0x2C0[self->unk_0x2D0++] = ICON_TAG;
            if (self->unk_0x2D8->unk_0x1A1 &&
                isFirstLineD(getIconLine(&self->unk_0x038, self->unk_0x2D4),
                             getPageLine(&self->unk_0x038, self->unk_0x2D8->unk_0x15C))) {
                self->unk_0x2C0[self->unk_0x2D0++] = getNextIconLineCode(self, 0x20);
            } else {
                self->unk_0x2C0[self->unk_0x2D0++] = getNextIconLineCode(self, 0x1F);
            }
            break;
        case 1:
            self->unk_0x2C0[self->unk_0x2D0++] = ICON_TAG;
            self->unk_0x2C0[self->unk_0x2D0++] = getNextIconColumn(self, offset) + 0x40;
            self->unk_0x2C0[self->unk_0x2D0++] = ICON_TAG;
            if (self->unk_0x2D8->unk_0x1A1 &&
                isFirstLineE(self->unk_0x038.unk_0x1EE[self->unk_0x2D4],
                             getPageLine(&self->unk_0x038, self->unk_0x2D8->unk_0x15C))) {
                self->unk_0x2C0[self->unk_0x2D0++] = getNextIconLineCode(self, 0x60);
            } else {
                self->unk_0x2C0[self->unk_0x2D0++] = getNextIconLineCode(self, 0x5F);
            }
            break;
        case 2:
            self->unk_0x2C0[self->unk_0x2D0++] = ICON_TAG;
            self->unk_0x2C0[self->unk_0x2D0++] = getNextIconColumn(self, offset) + 0x80;
            self->unk_0x2C0[self->unk_0x2D0++] = ICON_TAG;
            if (self->unk_0x2D8->unk_0x1A1 &&
                isFirstLineE(getIconLine(&self->unk_0x038, self->unk_0x2D4),
                             getPageLine(&self->unk_0x038, self->unk_0x2D8->unk_0x15C))) {
                self->unk_0x2C0[self->unk_0x2D0++] = getNextIconLineCode(self, 0xA0);
            } else {
                self->unk_0x2C0[self->unk_0x2D0++] = getNextIconLineCode(self, 0x9F);
            }
            break;
    }

    self->unk_0x2D8->unk_0x3B2[self->unk_0x2D4] = arg1;
    self->unk_0x2D4++;
}
