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

/* Same kind of screen as in text_803E4344.c */
struct UnkStruct_803E4650 {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ J2DPane* mScreen;
    /* 0x014 */ u8 unk_0x014[0x68 - 0x14];
    /* 0x068 */ UnkPane* unk_0x068[4];
    /* 0x078 */ u8 unk_0x078[0x1B0 - 0x78];
    /* 0x1B0 */ f32 unk_0x1B0; // y of the panes moved by unk_0x254
    /* 0x1B4 */ u8 unk_0x1B4[0x1BC - 0x1B4];
    /* 0x1BC */ s32 unk_0x1BC; // last index in use
    /* 0x1C0 */ s32 unk_0x1C0[4];
    /* 0x1D0 */ u8 unk_0x1D0[0x1D4 - 0x1D0];
    /* 0x1D4 */ s32 mState;
    /* 0x1D8 */ u8 unk_0x1D8[0x1E0 - 0x1D8];
    /* 0x1E0 */ s32 mAlphaFrame[4];
    /* 0x1F0 */ u8 unk_0x1F0[0x254 - 0x1F0];
    /* 0x254 */ s16 mMoveFrame[4];
    /* 0x25C */ u8 unk_0x25C[0x26A - 0x25C];
    /* 0x26A */ u8 mCursorAlpha;
};

struct UnkRodata_80477970 {
    /* 0x000 */ u8 unk_0x000[0x9C0];
    /* 0x9C0 */ u64 unk_0x9C0[4]; // pane tags
    /* 0x9E0 */ u64 unk_0x9E0[4];
    /* 0xA00 */ u64 unk_0xA00[4];
};

extern "C" {
extern const UnkRodata_80477970 lbl_80477970;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_80440C6C* lbl_8053AED8; /* the current instance */
extern const f32 lbl_80543664; /* 0.0f */
extern const f32 lbl_80543668; /* 1.0f */
extern const f32 lbl_805436B4; /* 900.0f */
extern const f32 lbl_805436B8;
extern const f32 lbl_805436BC;
extern const f32 lbl_805436C0;

TBox2* fn_80095FB4(J2DPane* self); /* J2DPane::getGlbBounds */
void fn_8009D340(J2DPane* screen, f32 x, f32 y, const J2DGrafContext* grafContext); /* J2DScreen::draw (inferred) */
void fn_80402E08(UnkPane* self, f32 x, f32 y);
void fn_80440EE8(UnkClass_80440C6C* self);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803E4650(UnkStruct_803E4650* self) {
    const u64* barTags = lbl_80477970.unk_0x9C0;
    const u64* cursorTags = lbl_80477970.unk_0x9E0;
    const u64* cursorTags2 = lbl_80477970.unk_0xA00;

    for (s32 i = 0; i < 4; i++) {
        f32 ratio;

        if (self->mAlphaFrame[i] < 30) {
            ratio = (f32)(self->mAlphaFrame[i] * self->mAlphaFrame[i]) / lbl_805436B4;
        } else {
            s32 alphaFrame = self->mAlphaFrame[i] - 30;
            ratio = lbl_80543668 - (f32)(alphaFrame * alphaFrame) / lbl_805436B4;
        }

        if (i <= self->unk_0x1BC) {
            if (self->unk_0x1C0[i] < 4) {
                self->mScreen->search(barTags[i])->setAlpha(lbl_805436B8 * ratio);
            }
            if (self->unk_0x1C0[i] == 3) {
                self->mScreen->search(cursorTags[i])->setAlpha(ratio * self->mCursorAlpha);
                self->mScreen->search(cursorTags2[i])->setAlpha(ratio * self->mCursorAlpha);
            }
        }

        if (self->mState != 12) {
            f32 x;
            f32 offset;
            s32 frame;
            s32 moveFrame;

            moveFrame = self->mMoveFrame[i];
            frame = 10 - moveFrame;
            if (moveFrame < 5) {
                frame = moveFrame;
            }
            offset = lbl_805436BC * (f32)(frame * frame) / lbl_805436C0;

            x = fn_80095FB4(self->mScreen->search(cursorTags[i]))->x0;
            self->mScreen->search(cursorTags[i])->move(x, self->unk_0x1B0 + offset);
            if (self->unk_0x1C0[i] >= 3) {
                fn_80402E08(self->unk_0x068[i], lbl_80543664, offset);
            }
        }
    }

    fn_8009D340(self->mScreen, lbl_80543664, lbl_80543664, lbl_8053AB10->mGrafContext);
    fn_80440EE8(lbl_8053AED8);
}
#pragma cplusplus reset
