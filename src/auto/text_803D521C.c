// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on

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
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();
};

class J2DPicture : public J2DPane {
public:
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual void unkVirtual_0xA8();
    /* 0xAC */ virtual void unkVirtual_0xAC();
    /* 0xB0 */ virtual void unkVirtual_0xB0();
    /* 0xB4 */ virtual void unkVirtual_0xB4();
    /* 0xB8 */ virtual void unkVirtual_0xB8();
    /* 0xBC */ virtual void unkVirtual_0xBC();
    /* 0xC0 */ virtual void unkVirtual_0xC0();
    /* 0xC4 */ virtual void unkVirtual_0xC4();
    /* 0xC8 */ virtual void unkVirtual_0xC8();
    /* 0xCC */ virtual void unkVirtual_0xCC();
    /* 0xD0 */ virtual void unkVirtual_0xD0();
    /* 0xD4 */ virtual void unkVirtual_0xD4();
    /* 0xD8 */ virtual void unkVirtual_0xD8();
    /* 0xDC */ virtual void unkVirtual_0xDC();
    /* 0xE0 */ virtual void unkVirtual_0xE0();
    /* 0xE4 */ virtual void unkVirtual_0xE4();
    /* 0xE8 */ virtual void unkVirtual_0xE8();
    /* 0xEC */ virtual void draw(f32 x, f32 y, f32 width, f32 height, bool mirrorX, bool mirrorY, bool rotate90);
};

class J2DGrafContext;

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPaneAnm {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 mInitPosX;
    /* 0x0C */ u8 unk_0x0C[0x28 - 0xC];
    /* 0x28 */ u8 mInitAlpha;
};

struct UnkStruct_804316EC;
struct UnkStruct_80440EE8;

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ J2DGrafContext* mGrafContext;
};

/* same object as in text_803D5554.c */
class UnkClass_803D5090 {
public:
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ J2DPane* mScreen;
    /* 0x0008 */ J2DPicture* unk_0x08;
    /* 0x000C */ u8 unk_0x000C[0x1C - 0xC];
    /* 0x001C */ UnkPaneAnm* unk_0x1C[2]; /* the two choices */
    /* 0x0024 */ UnkPaneAnm* unk_0x24;
    /* 0x0028 */ UnkPaneAnm* unk_0x28; /* cursor pane */
    /* 0x002C */ u8 unk_0x002C[0x80 - 0x2C];
    /* 0x0080 */ s16 mAlphaFrame; /* frame of the cursor's blinking */
    /* 0x0082 */ s16 mMoveFrame; /* frame of the selected pane's bounce */
    /* 0x0084 */ u8 unk_0x0084[0x216F - 0x84];
    /* 0x216F */ u8 unk_0x216F;
    /* 0x2170 */ u8 mCursor;
    /* 0x2171 */ u8 mShownCursor;
    /* 0x2172 */ u8 unk_0x2172;
    /* 0x2173 */ u8 mWindowAlpha;
    /* 0x2174 */ u8 mWindowState;
    /* 0x2175 */ u8 unk_0x2175;
    /* 0x2176 */ u8 unk_0x2176;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_804316EC* lbl_8053AEC0;
extern UnkStruct_80440EE8* lbl_8053AED8;
extern const f32 lbl_805434C0; /* 0.0f */
extern const f32 lbl_805434CC; /* 1.0f */
extern const f32 lbl_805434FC; /* 5.0f */
extern const f32 lbl_80543500; /* 25.0f */
extern const f32 lbl_80543504; /* 900.0f */
extern const f32 lbl_80543508; /* -1.0f */
extern const f32 lbl_8054350C; /* 611.0f */
extern const f32 lbl_80543510; /* 451.0f */

void fn_8009D340(J2DPane* screen, f32 x, f32 y, const J2DGrafContext* grafContext); /* J2DScreen::draw (inferred) */
void fn_8013B490(UnkStruct_8053AB10* self);
void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
void fn_804316EC(UnkStruct_804316EC*);
void fn_80440EE8(UnkStruct_80440EE8*);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803D521C(UnkClass_803D5090* self) {
    fn_8013B490(lbl_8053AB10);

    if (self->unk_0x216F == 3) {
        f32 offset = lbl_805434C0;
        f32 alpha;

        if (self->mMoveFrame > 0) {
            if (self->mMoveFrame == 1) {
                self->mAlphaFrame = 30;
            }

            s32 moveFrame = self->mMoveFrame;
            s32 frame = 10 - moveFrame;
            if (moveFrame < 5) {
                frame = moveFrame;
            }
            offset = lbl_805434FC * (f32)(frame * frame) / lbl_80543500;

            if (moveFrame < 10) {
                self->mMoveFrame++;
            } else {
                self->mMoveFrame = 0;
            }
        }

        self->mAlphaFrame++;
        if (self->mAlphaFrame >= 60) {
            self->mAlphaFrame = 0;
        }

        if (self->mAlphaFrame < 30) {
            f32 ratio = (f32)(self->mAlphaFrame * self->mAlphaFrame) / lbl_80543504;
            alpha = ratio * self->unk_0x28->mInitAlpha;
        } else {
            s32 alphaFrame = self->mAlphaFrame - 30;
            f32 ratio = lbl_805434CC - (f32)(alphaFrame * alphaFrame) / lbl_80543504;
            alpha = ratio * self->unk_0x28->mInitAlpha;
        }
        self->unk_0x28->mPane->setAlpha(alpha);
        self->mScreen->search('Paccur01')->setAlpha(alpha);

        if (self->mShownCursor == 0) {
            fn_80402E08(self->unk_0x28, lbl_805434C0, offset);
            fn_80402E08(self->unk_0x1C[0], lbl_805434C0, offset);
            fn_80402E08(self->unk_0x1C[1], lbl_805434C0, lbl_805434C0);
        } else {
            fn_80402E08(self->unk_0x28, self->unk_0x1C[1]->mInitPosX - self->unk_0x1C[0]->mInitPosX, offset);
            fn_80402E08(self->unk_0x1C[0], lbl_805434C0, lbl_805434C0);
            fn_80402E08(self->unk_0x1C[1], lbl_805434C0, offset);
        }

        if (lbl_805434C0 == offset && self->mShownCursor != self->mCursor) {
            self->mShownCursor = self->mCursor;
        }
    }

    fn_8009D340(self->mScreen, lbl_805434C0, lbl_805434C0, lbl_8053AB10->mGrafContext);
    if (self->mWindowState != 0) {
        self->unk_0x08->setAlpha(self->mWindowAlpha);
        self->unk_0x08->draw(lbl_80543508, lbl_80543508, lbl_8054350C, lbl_80543510, false, false, false);
        fn_804316EC(lbl_8053AEC0);
    }
    if (self->unk_0x2176 != 0) {
        fn_80440EE8(lbl_8053AED8);
    }
}
#pragma cplusplus reset
