// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct ResTIMG;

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

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ J2DGrafContext* mGrafContext;
};

/* Same class as UnkClass_80440C6C (text_80440C6C.c) */
class UnkClass_80440C6C {
public:
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mScreen;
};

class UnkClass_803EDA2C {
public:
    typedef void (UnkClass_803EDA2C::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x14];
    /* 0x014 */ J2DPane* mScreen;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ J2DPicture* mFadePicture;
    /* 0x064 */ u8 unk_0x064[0x1D4 - 0x64];
    /* 0x1D4 */ s32 mState;
    /* 0x1D8 */ s32 unk_0x1D8; // the state drawn while mState is 15
    /* 0x1DC */ s32 unk_0x1DC; // index of the function run when the fade-out ends
    /* 0x1E0 */ u8 unk_0x1E0[0x26D - 0x1E0];
    /* 0x26D */ u8 mFadeAlpha;
    /* 0x26E */ u8 mFadeState; // 0: none, 1: alpha rising, 2: alpha falling
};

extern "C" {
extern UnkClass_803EDA2C::StateFunc lbl_804B0754[];
extern UnkClass_803EDA2C::StateFunc lbl_804B0A24[];
extern const char lbl_80478920[]; /* "kk_kettei_01.bti" */
extern const char lbl_80478934[];
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_80440C6C* lbl_8053AED8; /* the current instance */
extern const f32 lbl_80543664;
extern const f32 lbl_80543684;
extern const f32 lbl_80543688;

void fn_8009D340(J2DPane* screen, f32 x, f32 y, const J2DGrafContext* grafContext); /* J2DScreen::draw (inferred) */
void fn_8013B490(UnkStruct_8053AB10*);
void* fn_804030C4(u32 type, const char* name); /* gets a resource from the archive */
void fn_80440CE4(UnkClass_80440C6C* self, const ResTIMG* img);
void fn_80440D78(UnkClass_80440C6C* self, const ResTIMG* timg);
}

extern "C" void fn_803EDA2C(UnkClass_803EDA2C* self) {
    fn_8013B490(lbl_8053AB10);
    fn_8009D340(self->mScreen, lbl_80543664, lbl_80543664, lbl_8053AB10->mGrafContext);

    if (self->mState != 15) {
        (self->*lbl_804B0A24[self->mState])();
    } else {
        (self->*lbl_804B0A24[self->unk_0x1D8])();
    }

    if (self->mFadeState != 0) {
        switch (self->mFadeState) {
        case 1:
            if (self->mFadeAlpha >= 245) {
                if (self->unk_0x1DC == 9) {
                    fn_80440D78(lbl_8053AED8, (const ResTIMG*)fn_804030C4('TIMG', lbl_80478920));
                    fn_80440CE4(lbl_8053AED8, (const ResTIMG*)fn_804030C4('TIMG', lbl_80478934));
                }
                self->mFadeAlpha = 255;
                self->mFadeState = 2;
                (self->*lbl_804B0754[self->unk_0x1DC])();
            } else {
                self->mFadeAlpha += 10;
            }
            break;
        case 2:
            if (self->mFadeAlpha <= 10) {
                self->mFadeAlpha = 0;
                self->mFadeState = 0;
            } else {
                self->mFadeAlpha -= 10;
            }
            break;
        }

        fn_8013B490(lbl_8053AB10);
        self->mFadePicture->setAlpha(self->mFadeAlpha);
        self->mFadePicture->draw(lbl_80543664, lbl_80543664, lbl_80543684, lbl_80543688, false, false, false);
    }
}

#pragma exceptions reset
#pragma cplusplus reset
