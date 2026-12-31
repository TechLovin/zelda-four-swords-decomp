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
    /* 0x3C */ virtual void unkVirtual_0x3C();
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

struct UnkStruct_8053AB10;

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x237 - 0x120];
    /* 0x237 */ u8 unk_0x237;
    /* 0x238 */ u8 unk_0x238[0x354 - 0x238];
}; // size 0x354

struct UnkStruct_803B31AC {
    /* 0x000 */ u8 unk_0x000[0x170];
    /* 0x170 */ J2DPicture* mPicture;
    /* 0x174 */ u8 unk_0x174[0x4C2 - 0x174];
    /* 0x4C2 */ u8 mAlpha;
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805433C8; /* 0.0f */
extern const f32 lbl_805433D8; /* 800.0f */
extern const f32 lbl_805433DC; /* 640.0f */

void fn_8013B490(UnkStruct_8053AB10*);
}

extern "C" void fn_803B31AC(UnkStruct_803B31AC* self) {
    if ((lbl_80529DEC.unk_0x118 == 0 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 1 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 2 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 3 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 4 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 5 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 6 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 7 && lbl_80529DEC.unk_0x11C == 1) ||
        (lbl_80529DEC.unk_0x118 == 8 && lbl_80529DEC.unk_0x11C == 3) ||
        (lbl_80529DEC.unk_0x118 == 10 && lbl_80529DEC.unk_0x11C == 2) ||
        lbl_80529DEC.unk_0x237 == 8) {
        return;
    }
    fn_8013B490(lbl_8053AB10);
    self->mPicture->setAlpha(self->mAlpha);
    self->mPicture->draw(lbl_805433C8, lbl_805433C8, lbl_805433D8, lbl_805433DC, false, false, false);
}
