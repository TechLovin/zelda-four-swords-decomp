// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

#define ENTRY_MAX 42
#define CHANNEL_MAX 15
#define ICON_MAX 3

/* same object as in text_8039A510.c */
typedef struct UnkStruct_8039A510 {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ u32 unk_0x03C; /* flags of lines 0-31 */
    /* 0x040 */ u32 unk_0x040; /* flags of lines 32-63 */
    /* 0x044 */ f32 unk_0x044;
    /* 0x048 */ f32 unk_0x048;
    /* 0x04C */ f32 unk_0x04C[ENTRY_MAX]; /* line widths */
    /* 0x0F4 */ f32 unk_0x0F4[ENTRY_MAX];
    /* 0x19C */ f32 unk_0x19C[CHANNEL_MAX];
    /* 0x1D8 */ u8 unk_0x1D8[0x16];
    /* 0x1EE */ u8 unk_0x1EE[CHANNEL_MAX];
    /* 0x1FD */ u8 unk_0x1FD[0x5];
    /* 0x202 */ s8 unk_0x202[ENTRY_MAX];
    /* 0x22C */ u8 unk_0x22C[0x58];
} UnkStruct_8039A510;

typedef struct UnkStruct_3B8 {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ u16 unk_0x28; /* flags */
} UnkStruct_3B8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xE8];
    /* 0x0E8 */ f32 unk_0x0E8;
    /* 0x0EC */ f32 unk_0x0EC;
    /* 0x0F0 */ f32 unk_0x0F0;
    /* 0x0F4 */ u8 unk_0x0F4[0x30];
    /* 0x124 */ f32 unk_0x124[ICON_MAX];
    /* 0x130 */ f32 unk_0x130[ICON_MAX];
    /* 0x13C */ u8 unk_0x13C[0x20];
    /* 0x15C */ s32 unk_0x15C;
    /* 0x160 */ u8 unk_0x160[0xC];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x242];
    /* 0x3B2 */ u8 unk_0x3B2[ICON_MAX];
    /* 0x3B8 */ UnkStruct_3B8* unk_0x3B8;
} UnkActor;

typedef struct UnkStruct_8039D0DC {
    /* 0x000 */ u8 unk_0x000[0x38];
    /* 0x038 */ UnkStruct_8039A510 unk_0x038;
    /* 0x2BC */ u8 unk_0x2BC[0x10];
    /* 0x2CC */ s32 unk_0x2CC; /* line */
    /* 0x2D0 */ s32 unk_0x2D0;
    /* 0x2D4 */ u8 unk_0x2D4;
    /* 0x2D5 */ u8 unk_0x2D5;
    /* 0x2D8 */ UnkActor* unk_0x2D8;
} UnkStruct_8039D0DC;

extern const f32 lbl_805431E4; /* 0.5f */
extern const f32 lbl_805431E8; /* 3.0f */

static inline BOOL isLineFlagSet(UnkStruct_8039A510* self, s32 line) {
    if (line < 32) {
        return ((u64)self->unk_0x03C & (1 << line)) != 0 ? TRUE : FALSE;
    } else if (line < 64) {
        return ((u64)self->unk_0x040 & (1 << (line - 32))) != 0 ? TRUE : FALSE;
    }
    return FALSE;
}

/* space between the characters of a line: none after the last one */
static inline f32 getLineSpacing(UnkStruct_8039A510* self, s32 line) {
    return self->unk_0x0F4[line] - lbl_805431E8;
}

static inline s32 getCenterOffset(f32 boxWidth, f32 lineWidth) {
    return (boxWidth - lineWidth) * lbl_805431E4 + lbl_805431E4;
}

static inline void UnkActor_setIconPos(UnkActor* actor, s32 index, f32 x, s32 y) {
    actor->unk_0x124[index] = x;
    actor->unk_0x130[index] = y;
}

static inline s32 getLineOffset(UnkStruct_8039D0DC* self, s32 line) {
    f32 boxWidth;
    f32 lineWidth;

    if (!(self->unk_0x2D8->unk_0x3B8->unk_0x28 & 0x40)) {
        boxWidth = self->unk_0x2D8->unk_0x0E8;
        lineWidth = self->unk_0x038.unk_0x04C[line];
    } else {
        boxWidth = self->unk_0x2D8->unk_0x0F0;
        lineWidth = self->unk_0x038.unk_0x04C[line] + getLineSpacing(&self->unk_0x038, line);
    }
    return getCenterOffset(boxWidth, lineWidth);
}

static inline void setIconPos(UnkStruct_8039D0DC* self, s32 offset) {
    UnkActor_setIconPos(
        self->unk_0x2D8, self->unk_0x2D4, offset + self->unk_0x038.unk_0x19C[self->unk_0x2D4],
        self->unk_0x038.unk_0x1EE[self->unk_0x2D4] - self->unk_0x038.unk_0x202[self->unk_0x2D8->unk_0x15C] - 1);
}

extern "C" void fn_8039D0DC(UnkStruct_8039D0DC* self, u8 arg1) {
    s32 offset = 0;
    s32 line = self->unk_0x2CC;

    if (!isLineFlagSet(&self->unk_0x038, line) &&
        (self->unk_0x2D8->unk_0x16C == 0 || !isLineFlagSet(&self->unk_0x038, line))) {
        f32 boxWidth;
        f32 lineWidth;

        if (!(self->unk_0x2D8->unk_0x3B8->unk_0x28 & 0x40)) {
            boxWidth = self->unk_0x2D8->unk_0x0E8;
            lineWidth = self->unk_0x038.unk_0x04C[line];
        } else {
            boxWidth = self->unk_0x2D8->unk_0x0F0;
            lineWidth = self->unk_0x038.unk_0x04C[line] + getLineSpacing(&self->unk_0x038, line);
        }
        offset = 0.5f + 0.5f * (boxWidth - lineWidth);
    }
    s32 first = self->unk_0x038.unk_0x202[self->unk_0x2D8->unk_0x15C];
    s32 y = self->unk_0x038.unk_0x1EE[self->unk_0x2D4] - first - 1;
    UnkActor_setIconPos(self->unk_0x2D8, self->unk_0x2D4, offset + self->unk_0x038.unk_0x19C[self->unk_0x2D4], y);
    self->unk_0x2D8->unk_0x3B2[self->unk_0x2D4] = arg1;
    self->unk_0x2D4++;
}
