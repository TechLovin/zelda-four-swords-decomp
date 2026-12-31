// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Rectf {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rectf;

/* Probably the same class as in text_8030BD3C.c. */
typedef struct UnkClass_804AA8D8 {
    /* 0x000 */ u8 unk_0x0[0x290];
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ s32 unk_0x294;
} UnkClass_804AA8D8;

void fn_8030AE84(UnkClass_804AA8D8* self, Rectf* rect) {
    rect->left = self->unk_0x290;
    rect->top = self->unk_0x294;
    rect->right = self->unk_0x290 + 240;
    rect->bottom = self->unk_0x294 + 160;
}
