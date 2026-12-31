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

struct GXRenderModeObj {
    /* 0x0 */ s32 viTVmode;
    /* 0x4 */ u16 fbWidth;
    /* 0x6 */ u16 efbHeight;
}; /* only the start is known */

struct JUTVideo {
    /* 0x0 */ void* vtable;
    /* 0x4 */ GXRenderModeObj* mRenderMode;
}; /* only the start is known */

/* JGeometry::TVec2<f32> */
struct TVec2 {
    void set(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }

    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
};

/* JGeometry::TBox2<f32> */
struct TBox2 {
    TBox2(f32 x0, f32 y0, f32 x1, f32 y1) {
        i.set(x0, y0);
        f.set(x1, y1);
    }

    /* 0x00 */ TVec2 i;
    /* 0x08 */ TVec2 f;
};

struct UnkStruct_8053AB10;

struct UnkStruct_8053ADC8 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
};

struct UnkStruct_803B7DCC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ J2DPicture* mPicture;
    /* 0x008 */ u8 unk_0x008[0x294 - 0x8];
    /* 0x294 */ u8 unk_0x294;
    /* 0x295 */ u8 unk_0x295;
    /* 0x296 */ u8 mAlpha;
};

extern "C" {
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8053ADC8* lbl_8053ADC8;
extern const f32 lbl_80543440;
extern const f32 lbl_80543450;
extern const f32 lbl_80543454;

void fn_8013B414(UnkStruct_8053AB10*, const TBox2& bounds, s32);
void fn_8013B490(UnkStruct_8053AB10*);
}

static inline int getFbWidth(const JUTVideo* video) {
    return video->mRenderMode->fbWidth;
}

static inline int getEfbHeight(const JUTVideo* video) {
    return video->mRenderMode->efbHeight;
}

extern "C" void fn_803B7E64(UnkStruct_803B7DCC* self) {
    fn_8013B490(lbl_8053AB10);
    if (self->unk_0x294 == 3 || self->unk_0x294 == 4) {
        lbl_8053ADC8->unk_0x20 = 1;
        lbl_8053ADC8->unk_0x21 = 2;
    }
    self->mPicture->setAlpha(self->mAlpha);
    self->mPicture->draw(lbl_80543440, lbl_80543440, lbl_80543450, lbl_80543454, false, false, false);
    fn_8013B414(lbl_8053AB10,
                TBox2(lbl_80543440, lbl_80543440, getFbWidth(lbl_8053A980), getEfbHeight(lbl_8053A980)), 1);
}
#pragma cplusplus reset
