// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J2DPane J2DPane;

/* Slot and member names follow JSystem (inferred) */
typedef struct J2DPaneVtbl {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void (*setAlpha)(J2DPane* self, u8 alpha);
    /* 0x28 */ u8 unk_0x28[0x3C - 0x28];
    /* 0x3C */ J2DPane* (*search)(J2DPane* self, u64 tag);
} J2DPaneVtbl;

struct J2DPane {
    /* 0x00 */ J2DPaneVtbl* vtbl;
};

/* A layout pane and its movement (see fn_80402E08). */
typedef struct UnkPane {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ f32 unk_0x08;
} UnkPane;

/* Same class as UnkSelectScreen in text_803DD3E0.c */
typedef struct UnkSelectScreen {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ u8 unk_0x08[0x50 - 0x8];
    /* 0x50 */ UnkPane* unk_0x50;
    /* 0x54 */ UnkPane* unk_0x54;
    /* 0x58 */ UnkPane* unk_0x58;
    /* 0x5C */ u8 unk_0x5C[0x80 - 0x5C];
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ s32 unk_0x84;
    /* 0x88 */ s32 mMoveFrame;
    /* 0x8C */ s32 mColorFrame;
    /* 0x90 */ u8 unk_0x90[0xA2 - 0x90];
    /* 0xA2 */ u8 mCursorAlpha;
} UnkSelectScreen;

extern const f32 lbl_805435E8; /* 1.0f */
extern const f32 lbl_805435F8;
extern const f32 lbl_805435FC;
extern const f32 lbl_80543600;
extern const f32 lbl_80543604;

void fn_80402E08(UnkPane* self, f32 x, f32 y);

static inline void setPaneAlpha(J2DPane* screen, u64 tag, u8 alpha) {
    J2DPane* pane = screen->vtbl->search(screen, tag);

    pane->vtbl->setAlpha(pane, alpha);
}

static inline void setCursorAlpha(UnkSelectScreen* self, f32 ratio) {
    J2DPane* pane;

    pane = self->mScreen->vtbl->search(self->mScreen, 'Paccur01');
    pane->vtbl->setAlpha(pane, self->mCursorAlpha * ratio);
    pane = self->mScreen->vtbl->search(self->mScreen, 'Paccur02');
    pane->vtbl->setAlpha(pane, self->mCursorAlpha * ratio);
}

#pragma cplusplus off
#pragma exceptions on
void fn_803DD1A4(UnkSelectScreen* self) {
    f32 ratio;
    f32 offset;
    s32 frame;
    s32 moveFrame;

    if (self->mColorFrame < 30) {
        ratio = (f32)(self->mColorFrame * self->mColorFrame) / lbl_805435F8;
    } else {
        ratio = lbl_805435E8 - (f32)((self->mColorFrame - 30) * (self->mColorFrame - 30)) / lbl_805435F8;
    }

    moveFrame = self->mMoveFrame;
    frame = 10 - moveFrame;
    if (moveFrame < 5) {
        frame = moveFrame;
    }
    offset = lbl_805435FC * (f32)(frame * frame) / lbl_80543600;

    if (self->unk_0x80 == 0) {
        fn_80402E08(self->unk_0x50, lbl_80543604, offset);
        fn_80402E08(self->unk_0x54, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x58, lbl_80543604, offset);
    } else {
        fn_80402E08(self->unk_0x50, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x54, lbl_80543604, offset);
        fn_80402E08(self->unk_0x58, self->unk_0x54->unk_0x08 - self->unk_0x50->unk_0x08, offset);
    }

    setCursorAlpha(self, ratio);
}
#pragma exceptions reset
#pragma cplusplus reset
