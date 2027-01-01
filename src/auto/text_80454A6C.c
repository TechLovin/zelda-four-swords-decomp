// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct ResTIMG;

/* Class, slot and member names follow JSystem (inferred) */
struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

struct JUTColor : public GXColor {
    JUTColor(u8 red, u8 green, u8 blue, u8 alpha) { set(red, green, blue, alpha); }
    void set(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};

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
};

class J2DPicture : public J2DPane {
public:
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
    /* 0xEC */ virtual void unkVirtual_0xEC();
    /* 0xF0 */ virtual void unkVirtual_0xF0();
    /* 0xF4 */ virtual void unkVirtual_0xF4();
    /* 0xF8 */ virtual void unkVirtual_0xF8();
    /* 0xFC */ virtual void unkVirtual_0xFC();
    /* 0x100 */ virtual void unkVirtual_0x100();
    /* 0x104 */ virtual void unkVirtual_0x104();
    /* 0x108 */ virtual void unkVirtual_0x108();
    /* 0x10C */ virtual const ResTIMG* changeTexture(const char* name, u8 index);
    /* 0x110 */ virtual const ResTIMG* changeTexture(const ResTIMG* img, u8 index);
    /* 0x114 */ virtual void unkVirtual_0x114();
    /* 0x118 */ virtual void unkVirtual_0x118();
    /* 0x11C */ virtual void unkVirtual_0x11C();
    /* 0x120 */ virtual void unkVirtual_0x120();
    /* 0x124 */ virtual void unkVirtual_0x124();
    /* 0x128 */ virtual void setBlack(JUTColor black);
    /* 0x12C */ virtual void setWhite(JUTColor white);
};

/* A layout pane and its movement (see fn_80402E08). */
class UnkPane {
public:
    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x22 - 0x08];
    /* 0x22 */ s16 mMoveTimer;
    /* 0x24 */ s16 mScaleTimer;
    /* 0x26 */ s16 mAlphaTimer;
};

struct UnkSelectWindow;

class UnkClass_80454A6C {
public:
    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ UnkPane* unk_0x08;
    /* 0x0C */ UnkPane* unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0x1C - 0x10];
    /* 0x1C */ s16 mCursor;
    /* 0x1E */ s16 unk_0x1E;
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ u8 unk_0x22[0x58 - 0x22];
    /* 0x58 */ s32 unk_0x58;
};

extern "C" {
extern const u64 lbl_80491470[3];   /* pane tags: Pcntn01, Psc01, Psg01 */
extern const char lbl_80491488[19]; /* "kk_pCselect_01.bti" */
extern UnkSelectWindow* lbl_8053AEC0;
extern const f32 lbl_80543E40; /* -480.0f */
extern const f32 lbl_80543E44; /* 0.0f */

void fn_80402E08(UnkPane* self, f32 x, f32 y);
void* fn_80403084(u32 type, const char* name); /* gets a resource from the archive */
void fn_804310CC(UnkSelectWindow* self);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80454A6C(UnkClass_80454A6C* self) {
    fn_804310CC(lbl_8053AEC0);
    self->mCursor = 0;
    self->unk_0x1E = 2;
    self->unk_0x20 = 0;

    self->unk_0x08->mPane->setAlpha(0);
    self->unk_0x08->mAlphaTimer = 0;
    fn_80402E08(self->unk_0x0C, lbl_80543E44, lbl_80543E40);
    self->unk_0x0C->mMoveTimer = 0;

    const ResTIMG* timg = (const ResTIMG*)fn_80403084('TIMG', lbl_80491488);
    ((J2DPicture*)self->mScreen->search('Psc01'))->changeTexture(timg, 0);

    for (s32 i = 0; i < 3; i++) {
        if (i == self->mCursor) {
            ((J2DPicture*)self->mScreen->search(lbl_80491470[i]))->setWhite(JUTColor(255, 237, 160, 255));
            ((J2DPicture*)self->mScreen->search(lbl_80491470[i]))->setBlack(JUTColor(39, 16, 0, 0));
        } else {
            ((J2DPicture*)self->mScreen->search(lbl_80491470[i]))->setWhite(JUTColor(167, 76, 42, 255));
            ((J2DPicture*)self->mScreen->search(lbl_80491470[i]))->setBlack(JUTColor(0, 0, 0, 0));
        }
    }

    self->unk_0x58 = 9;
}
#pragma cplusplus reset
