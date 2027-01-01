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

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPaneAnm {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 mInitPosX;
};

struct UnkStruct_804316EC;
struct UnkStruct_80440EE8;

/* same object as in text_803D8670.c */
struct UnkStruct_803D8670 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ u8 unk_0x08[0x20 - 0x8];
    /* 0x20 */ J2DPicture* unk_0x20;
    /* 0x24 */ UnkPaneAnm* unk_0x24[2]; /* the two choices */
    /* 0x2C */ UnkPaneAnm* unk_0x2C; /* cursor pane */
    /* 0x30 */ u8 unk_0x30[0x6C - 0x30];
    /* 0x6C */ s16 mAlphaFrame; /* frame of the cursor's blinking */
    /* 0x6E */ s16 mMoveFrame; /* frame of the selected pane's bounce */
    /* 0x70 */ u8 unk_0x70[0x78 - 0x70];
    /* 0x78 */ u8 mCursor;
    /* 0x79 */ u8 mShownCursor;
    /* 0x7A */ u8 unk_0x7A[0x7F - 0x7A];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80;
    /* 0x81 */ u8 unk_0x81; /* alpha of unk_0x20 */
};

extern "C" {
extern UnkStruct_804316EC* lbl_8053AEC0;
extern UnkStruct_80440EE8* lbl_8053AED8;
extern const f32 lbl_80543534; /* 0.0f */
extern const f32 lbl_80543548; /* 1.0f */
extern const f32 lbl_80543570; /* 5.0f */
extern const f32 lbl_80543574; /* 25.0f */
extern const f32 lbl_80543578; /* -1.0f */
extern const f32 lbl_8054357C; /* 611.0f */
extern const f32 lbl_80543580; /* 451.0f */
extern const f32 lbl_80543584; /* 156.0f */
extern const f32 lbl_80543588; /* 900.0f */

void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
void fn_804316EC(UnkStruct_804316EC*);
void fn_80440EE8(UnkStruct_80440EE8*);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803D8364(UnkStruct_803D8670* self) {
    if (self->unk_0x7F == 1 || (self->unk_0x7F == 2 || self->unk_0x7F == 3) || self->unk_0x7F == 4) {
        f32 offset = lbl_80543534;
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
            offset = lbl_80543570 * (f32)(frame * frame) / lbl_80543574;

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

        if (self->unk_0x7F == 2 || self->unk_0x7F == 3 || self->unk_0x7F == 4) {
            self->unk_0x20->setAlpha(self->unk_0x81);
            self->unk_0x20->draw(lbl_80543578, lbl_80543578, lbl_8054357C, lbl_80543580, false, false, false);
            fn_804316EC(lbl_8053AEC0);
            alpha = lbl_80543584;
        } else {
            if (self->mAlphaFrame < 30) {
                alpha = lbl_80543584 * ((f32)(self->mAlphaFrame * self->mAlphaFrame) / lbl_80543588);
            } else {
                s32 alphaFrame = self->mAlphaFrame - 30;
                alpha = lbl_80543584 * (lbl_80543548 - (f32)(alphaFrame * alphaFrame) / lbl_80543588);
            }

            if (self->mShownCursor == 0) {
                fn_80402E08(self->unk_0x2C, lbl_80543534, offset);
                fn_80402E08(self->unk_0x24[0], lbl_80543534, offset);
                fn_80402E08(self->unk_0x24[1], lbl_80543534, lbl_80543534);
            } else {
                fn_80402E08(self->unk_0x2C, self->unk_0x24[1]->mInitPosX - self->unk_0x24[0]->mInitPosX, offset);
                fn_80402E08(self->unk_0x24[0], lbl_80543534, lbl_80543534);
                fn_80402E08(self->unk_0x24[1], lbl_80543534, offset);
            }

            if (lbl_80543534 == offset && self->mShownCursor != self->mCursor) {
                self->mShownCursor = self->mCursor;
            }
        }

        self->unk_0x2C->mPane->setAlpha(alpha);
        self->mScreen->search('Paccur01')->setAlpha(alpha);
        fn_80440EE8(lbl_8053AED8);
    }
}
#pragma cplusplus reset
