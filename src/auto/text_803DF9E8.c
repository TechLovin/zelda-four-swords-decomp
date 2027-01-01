// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);

    void show() { mVisible = true; }
    void hide() { mVisible = false; }

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x04];
    /* 0xB0 */ bool mVisible;
};

/* A layout pane and its movement (see fn_80402E08). */
class UnkPane {
public:
    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x20 - 0x08];
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 mMoveTimer;
};

/* Same class as UnkSelectScreen in text_803DD3E0.c and text_803DD1A4.c */
struct UnkSelectScreen {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ J2DPane* unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x14 - 0xC];
    /* 0x14 */ UnkPane* unk_0x14;
    /* 0x18 */ UnkPane* unk_0x18;
    /* 0x1C */ UnkPane* unk_0x1C;
    /* 0x20 */ UnkPane* unk_0x20;
    /* 0x24 */ UnkPane* unk_0x24;
    /* 0x28 */ UnkPane* unk_0x28;
    /* 0x2C */ UnkPane* unk_0x2C;
    /* 0x30 */ UnkPane* unk_0x30;
    /* 0x34 */ UnkPane* unk_0x34[2];
    /* 0x3C */ u8 unk_0x3C[0x40 - 0x3C];
    /* 0x40 */ UnkPane* unk_0x40;
    /* 0x44 */ UnkPane* unk_0x44[2];
    /* 0x4C */ u8 unk_0x4C[0x50 - 0x4C];
    /* 0x50 */ UnkPane* unk_0x50;
    /* 0x54 */ UnkPane* unk_0x54;
    /* 0x58 */ UnkPane* unk_0x58;
    /* 0x5C */ UnkPane* unk_0x5C;
    /* 0x60 */ u8 unk_0x60[0x68 - 0x60];
    /* 0x68 */ s32 unk_0x68;
    /* 0x6C */ u8 unk_0x6C[0x78 - 0x6C];
    /* 0x78 */ f32 unk_0x78;
    /* 0x7C */ f32 unk_0x7C;
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ s32 unk_0x84;
    /* 0x88 */ s32 mMoveFrame;
    /* 0x8C */ s32 mColorFrame;
    /* 0x90 */ s32 unk_0x90;
    /* 0x94 */ u8 unk_0x94[0x98 - 0x94];
    /* 0x98 */ s16 unk_0x98;
    /* 0x9A */ s16 unk_0x9A;
    /* 0x9C */ s16 unk_0x9C;
    /* 0x9E */ u8 mSelected;
    /* 0x9F */ u8 unk_0x9F[0xA1 - 0x9F];
    /* 0xA1 */ u8 unk_0xA1;
    /* 0xA2 */ u8 mCursorAlpha;
};

extern "C" {
extern const f32 lbl_80543604;
extern const f32 lbl_80543614;
extern const f32 lbl_8054361C;
extern const f32 lbl_8054362C;

void fn_80402E08(UnkPane* self, f32 x, f32 y);
}

extern "C" void fn_803DF9E8(UnkSelectScreen* self) {
    s32 i;

    self->mMoveFrame = 0;
    self->mColorFrame = 0;
    self->unk_0x90 = 0;
    self->unk_0x9C = 0;
    self->unk_0x7C = lbl_80543604;
    self->unk_0x78 = lbl_80543604;
    self->unk_0x9A = 0;
    self->unk_0x98 = 60;
    self->unk_0xA1 = 0;

    for (i = 0; i < 2; i++) {
        self->unk_0x34[i]->mPane->show();
        fn_80402E08(self->unk_0x34[i], lbl_80543614, lbl_80543604);
        self->unk_0x34[i]->unk_0x20 = 0;
        self->unk_0x44[i]->mPane->show();
        fn_80402E08(self->unk_0x44[i], lbl_80543614, lbl_80543604);
        self->unk_0x44[i]->unk_0x20 = 0;
    }

    self->unk_0x30->mPane->show();
    fn_80402E08(self->unk_0x30, lbl_80543604, lbl_8054361C);
    self->unk_0x30->mMoveTimer = 0;
    fn_80402E08(self->unk_0x5C, lbl_80543604, lbl_8054362C);
    self->unk_0x5C->mMoveTimer = 0;

    self->unk_0x40->mPane->hide();
    self->unk_0x14->mPane->hide();
    self->unk_0x18->mPane->hide();
    self->unk_0x1C->mPane->hide();
    self->unk_0x20->mPane->hide();
    self->unk_0x24->mPane->hide();
    self->unk_0x28->mPane->hide();
    self->unk_0x2C->mPane->hide();
    self->unk_0x50->mPane->hide();
    self->unk_0x54->mPane->hide();
    self->unk_0x58->mPane->hide();

    self->unk_0x08->search('Pim01')->setAlpha(0);
    self->unk_0x08->search('Pim02')->setAlpha(0);
    self->unk_0x08->search('Pim11')->setAlpha(0);
    self->unk_0x08->search('Pim12')->setAlpha(0);

    self->unk_0x84 = 0;
    self->unk_0x68 = 2;
}
