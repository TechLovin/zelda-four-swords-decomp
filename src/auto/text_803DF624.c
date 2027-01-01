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
struct UnkMoviePlayer;
struct UnkStruct_80440EE8;

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ J2DGrafContext* mGrafContext;
};

/* Same class as UnkStruct_8053ADD0 in text_803DF810.c */
class UnkStruct_8053ADD0 {
public:
    typedef void (UnkStruct_8053ADD0::*StateFunc)();

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* unk_0x04; // screen drawn over the movie
    /* 0x08 */ J2DPane* unk_0x08; // screen drawn behind the movie
    /* 0x0C */ u8 unk_0x0C[0x10 - 0xC];
    /* 0x10 */ J2DPicture* mFadePicture;
    /* 0x14 */ u8 unk_0x14[0x64 - 0x14];
    /* 0x64 */ UnkMoviePlayer* mMoviePlayer;
    /* 0x68 */ u8 unk_0x68[0x7C - 0x68];
    /* 0x7C */ f32 mFadeAlpha;
    /* 0x80 */ u8 unk_0x80[0x84 - 0x80];
    /* 0x84 */ s32 mState;
    /* 0x88 */ u8 unk_0x88[0x94 - 0x88];
    /* 0x94 */ s32 unk_0x94;
    /* 0x98 */ u8 unk_0x98[0xA0 - 0x98];
    /* 0xA0 */ u8 mMovieState;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x1A0];
    /* 0x1A0 */ s32 unk_0x1A0;
}; // only the start is known

extern "C" {
extern UnkStruct_8053ADD0::StateFunc lbl_804B0628[8];
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8053ADD0* lbl_8053ADD0; // the only instance
extern UnkStruct_80440EE8* lbl_8053AED8;
extern const f32 lbl_80543604;
extern const f32 lbl_80543634;
extern const f32 lbl_80543638;

void fn_8009D340(J2DPane* screen, f32 x, f32 y, const J2DGrafContext* grafContext); /* J2DScreen::draw (inferred) */
void fn_8013B490(UnkStruct_8053AB10*);
BOOL fn_80427D2C(UnkMoviePlayer* self, s32 x, s32 y, s32 width, s32 height);
void fn_80440EE8(UnkStruct_80440EE8*);
}

extern "C" void fn_803DF624(UnkStruct_8053ADD0* self) {
    (lbl_8053ADD0->*lbl_804B0628[self->mState])();

    fn_8013B490(lbl_8053AB10);
    fn_8009D340(self->unk_0x08, lbl_80543604, lbl_80543604, lbl_8053AB10->mGrafContext);
    if (self->mMovieState == 2) {
        fn_80427D2C(self->mMoviePlayer, 50, 159, -356, -283);
    }
    fn_8013B490(lbl_8053AB10);
    fn_8009D340(self->unk_0x04, lbl_80543604, lbl_80543604, lbl_8053AB10->mGrafContext);
    fn_80440EE8(lbl_8053AED8);

    if (self->mState == 5) {
        self->mFadePicture->setAlpha(self->mFadeAlpha);
        self->mFadePicture->draw(lbl_80543604, lbl_80543604, lbl_80543634, lbl_80543638, false, false, false);
    } else if (self->mState == 6) {
        self->mFadePicture->draw(lbl_80543604, lbl_80543604, lbl_80543634, lbl_80543638, false, false, false);
    } else if (self->mState == 7) {
        self->mFadePicture->setAlpha(self->mFadeAlpha);
        self->mFadePicture->draw(lbl_80543604, lbl_80543604, lbl_80543634, lbl_80543638, false, false, false);
    }

    if (self->unk_0x94 != 0) {
        if (lbl_80529DEC.unk_0x1A0 > 0) {
            lbl_80529DEC.unk_0x1A0--;
        } else {
            lbl_80529DEC.unk_0x1A0 = 0;
        }
        self->unk_0x94 = lbl_80529DEC.unk_0x1A0;
    }
}

#pragma exceptions reset
#pragma cplusplus reset
