// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size = 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; // mParams bits 0-7
    /* 0x238 */ s32 mColumns;  // mParams bits 8-15, plus 1
    /* 0x23C */ s32 mRows;     // mParams bits 16-23, plus 1
    /* 0x240 */ u8 unk_0x240;  // mParams bit 24
    /* 0x241 */ u8 unk_0x241;  // mParams bit 25
    /* 0x242 */ u8 unk_0x242;  // mParams bit 26
    /* 0x243 */ u8 unk_0x243;
    /* 0x244 */ s32 unk_0x244;
} UnkActor;

extern const f32 lbl_80540D84;

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void UnkActor_setHalfSize(UnkActor* self, f32 halfWidth, f32 halfHeight) {
    halfHeight -= lbl_80540D84;
    halfWidth -= lbl_80540D84;
    UnkRect_set(&self->mRect, -halfWidth, -halfHeight, halfWidth, halfHeight);
}

void fn_802C9F48(UnkActor* self) {
    f32 halfHeight;
    f32 halfWidth;

    self->unk_0x234 = self->mParams & 0xFF;
    self->mColumns = ((self->mParams >> 8) & 0xFF) + 1;
    self->mRows = ((self->mParams >> 16) & 0xFF) + 1;

    if (self->mParams & 0x1000000) {
        self->unk_0x240 = TRUE;
    } else {
        self->unk_0x240 = FALSE;
    }

    if (self->mParams & 0x2000000) {
        self->unk_0x241 = TRUE;
    } else {
        self->unk_0x241 = FALSE;
    }

    halfHeight = ((self->mRows * 8) >> 1) - 8.0f;
    halfWidth = ((self->mColumns * 8) >> 1) - 8.0f;
    UnkRect_set(&self->mRect, -halfWidth, -halfHeight, halfWidth, halfHeight);

    if (self->mParams & 0x4000000) {
        self->unk_0x242 = TRUE;
        self->mState = 4;
    } else {
        self->unk_0x242 = FALSE;
        self->mState = 0;
    }
    self->unk_0x244 = 0xFF;
}
