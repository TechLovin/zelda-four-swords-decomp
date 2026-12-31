// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J2DPane {
    /* 0x00 */ u8 unk_0x00[0xB0];
    /* 0xB0 */ u8 mVisible;
} J2DPane;

/* A layout pane and its movement (see fn_80402E08). */
typedef struct UnkPane {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
} UnkPane;

typedef struct UnkSelectScreen {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ UnkPane* unk_0x30;
    /* 0x34 */ UnkPane* unk_0x34;
    /* 0x38 */ UnkPane* unk_0x38;
    /* 0x3C */ u8 unk_0x3C[0x4];
    /* 0x40 */ UnkPane* unk_0x40;
    /* 0x44 */ UnkPane* unk_0x44;
    /* 0x48 */ UnkPane* unk_0x48;
    /* 0x4C */ u8 unk_0x4C[0x38];
    /* 0x84 */ s32 unk_0x84;
    /* 0x88 */ s32 mMoveFrame;
    /* 0x8C */ s32 mColorFrame;
    /* 0x90 */ u8 unk_0x90[0xE];
    /* 0x9E */ u8 mSelected;
} UnkSelectScreen;

extern const f32 lbl_805435E8; /* 1.0f */
extern const f32 lbl_805435F8;
extern const f32 lbl_805435FC;
extern const f32 lbl_80543600;
extern const f32 lbl_80543604;
extern const f32 lbl_80543608;

void fn_803DAC58(UnkSelectScreen* self, u8 selected, f32 ratio);
void fn_80402E08(UnkPane* self, f32 x, f32 y);

void fn_803DD3E0(UnkSelectScreen* self) {
    f32 ratio;
    f32 offset;
    s32 frame;
    s32 moveFrame;

    if (self->mSelected == 3 || self->unk_0x84 != 1) {
        if (self->mColorFrame < 30) {
            ratio = (f32)(self->mColorFrame * self->mColorFrame) / lbl_805435F8;
        } else {
            ratio = lbl_805435E8 - (f32)((self->mColorFrame - 30) * (self->mColorFrame - 30)) / lbl_805435F8;
        }
    } else {
        if (self->mColorFrame < 60) {
            ratio = (f32)(self->mColorFrame * self->mColorFrame) / lbl_80543608;
        } else {
            ratio = lbl_805435E8 - (f32)((self->mColorFrame - 60) * (self->mColorFrame - 60)) / lbl_80543608;
        }
    }

    moveFrame = self->mMoveFrame;
    frame = 10 - moveFrame;
    if (moveFrame < 5) {
        frame = moveFrame;
    }
    offset = lbl_805435FC * (f32)(frame * frame) / lbl_80543600;

    switch (self->mSelected) {
    case 0:
        fn_80402E08(self->unk_0x34, lbl_80543604, offset);
        fn_80402E08(self->unk_0x38, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x30, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x44, lbl_80543604, offset);
        fn_80402E08(self->unk_0x48, lbl_80543604, lbl_80543604);
        fn_803DAC58(self, self->mSelected, ratio);
        self->unk_0x40->mPane->mVisible = FALSE;
        break;
    case 1:
        fn_80402E08(self->unk_0x34, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x38, lbl_80543604, offset);
        fn_80402E08(self->unk_0x30, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x44, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x48, lbl_80543604, offset);
        fn_803DAC58(self, self->mSelected, ratio);
        self->unk_0x40->mPane->mVisible = FALSE;
        break;
    case 2:
        fn_80402E08(self->unk_0x34, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x38, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x30, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x44, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x48, lbl_80543604, lbl_80543604);
        fn_803DAC58(self, self->mSelected, ratio);
        self->unk_0x40->mPane->mVisible = FALSE;
        break;
    default:
        fn_80402E08(self->unk_0x34, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x38, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x44, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x48, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x30, lbl_80543604, offset);
        fn_80402E08(self->unk_0x40, lbl_80543604, offset);
        fn_803DAC58(self, self->mSelected, ratio);
        self->unk_0x40->mPane->mVisible = TRUE;
        break;
    }
}
