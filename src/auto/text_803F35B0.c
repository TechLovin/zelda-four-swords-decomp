// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

struct TBox2 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

/* Class, slot and parameter names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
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
};

class J2DGrafContext;

/* A layout pane and its movement (see fn_80402E08). */
class UnkPane;

class UnkClass_80440C6C;

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ J2DGrafContext* mGrafContext;
};

/* Same object as in text_803F3324.c, same kind of screen as in text_803E4650.c */
struct UnkStruct_803F35B0 {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ J2DPane* mScreen;
    /* 0x014 */ u8 unk_0x014[0x64 - 0x14];
    /* 0x064 */ UnkPane* unk_0x064[4];
    /* 0x074 */ u8 unk_0x074[0x1A0 - 0x74];
    /* 0x1A0 */ f32 unk_0x1A0; // y of the panes moved by mMoveFrame
    /* 0x1A4 */ u8 unk_0x1A4[0x1AC - 0x1A4];
    /* 0x1AC */ s32 unk_0x1AC;
    /* 0x1B0 */ s32 unk_0x1B0[4];
    /* 0x1C0 */ u8 unk_0x1C0[0x1C4 - 0x1C0];
    /* 0x1C4 */ s32 mState;
    /* 0x1C8 */ u8 unk_0x1C8[0x1D0 - 0x1C8];
    /* 0x1D0 */ s32 mAlphaFrame[4];
    /* 0x1E0 */ u8 unk_0x1E0[0x240 - 0x1E0];
    /* 0x240 */ s16 mMoveFrame[4];
    /* 0x248 */ u8 unk_0x248[0x25A - 0x248];
    /* 0x25A */ u8 mCursorAlpha;
};

struct UnkRodata_80478A60 {
    /* 0x000 */ u8 unk_0x000[0x978];
    /* 0x978 */ u64 unk_0x978[4]; // pane tags
    /* 0x998 */ u64 unk_0x998[4];
    /* 0x9B8 */ u64 unk_0x9B8[4];
};

extern "C" {
extern const UnkRodata_80478A60 lbl_80478A60;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_80440C6C* lbl_8053AED8; /* the current instance */
extern const f32 lbl_8054372C; /* 0.0f */
extern const f32 lbl_80543730; /* 1.0f */
extern const f32 lbl_8054377C; /* 900.0f */
extern const f32 lbl_80543780; /* 160.0f */
extern const f32 lbl_80543784; /* 5.0f */
extern const f32 lbl_80543788; /* 25.0f */

TBox2* fn_80095FB4(J2DPane* self); /* J2DPane::getGlbBounds */
void fn_8009D340(J2DPane* screen, f32 x, f32 y, const J2DGrafContext* grafContext); /* J2DScreen::draw (inferred) */
void fn_80402E08(UnkPane* self, f32 x, f32 y);
void fn_80440EE8(UnkClass_80440C6C* self);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803F35B0(UnkStruct_803F35B0* self) {
    const u64* barTags = lbl_80478A60.unk_0x978;
    const u64* cursorTags = lbl_80478A60.unk_0x998;
    const u64* cursorTags2 = lbl_80478A60.unk_0x9B8;

    for (s32 i = 0; i < 4; i++) {
        f32 ratio;

        if (self->mAlphaFrame[i] < 30) {
            ratio = (f32)(self->mAlphaFrame[i] * self->mAlphaFrame[i]) / lbl_8054377C;
        } else {
            s32 alphaFrame = self->mAlphaFrame[i] - 30;
            ratio = lbl_80543730 - (f32)(alphaFrame * alphaFrame) / lbl_8054377C;
        }

        if (i <= self->unk_0x1AC + 1) {
            if (self->unk_0x1B0[i] < 4) {
                self->mScreen->search(barTags[i])->setAlpha(lbl_80543780 * ratio);
            }
            if (self->unk_0x1B0[i] == 3) {
                self->mScreen->search(cursorTags[i])->setAlpha(ratio * self->mCursorAlpha);
                self->mScreen->search(cursorTags2[i])->setAlpha(ratio * self->mCursorAlpha);
            }
        }

        if (self->mState != 10) {
            f32 x;
            f32 offset;
            s32 frame;
            s32 moveFrame = self->mMoveFrame[i];

            frame = 10 - moveFrame;
            if (moveFrame < 5) {
                frame = moveFrame;
            }
            offset = lbl_80543784 * (f32)(frame * frame) / lbl_80543788;

            x = fn_80095FB4(self->mScreen->search(cursorTags[i]))->x0;
            self->mScreen->search(cursorTags[i])->move(x, self->unk_0x1A0 + offset);
            if (self->unk_0x1B0[i] >= 3) {
                fn_80402E08(self->unk_0x064[i], lbl_8054372C, offset);
            }
        }
    }

    fn_8009D340(self->mScreen, lbl_8054372C, lbl_8054372C, lbl_8053AB10->mGrafContext);
    fn_80440EE8(lbl_8053AED8);
}
#pragma cplusplus reset
