// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class JKRArchive;
class JUTFont;
class J2DScreen;

/* Class, slot and member names follow JSystem (inferred) */
struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

struct JUTColor : public GXColor {
    JUTColor(u32 color) { set(color); }
    void set(u32 color) { *(u32*)&r = color; }
};

struct TBox2 {
    f32 getWidth() const { return x1 - x0; }
    f32 getHeight() const { return y1 - y0; }

    /* 0x00 */ f32 x0;
    /* 0x04 */ f32 y0;
    /* 0x08 */ f32 x1;
    /* 0x0C */ f32 y1;
};

class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void resize(f32 width, f32 height);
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

    /* 0x04 */ u8 unk_0x04[0x20 - 0x04];
    /* 0x20 */ TBox2 mBounds;
};

class J2DTextBox : public J2DPane {
public:
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void setFont(JUTFont* font);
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
    /* 0xEC */ virtual void unkVirtual_0xEC();
    /* 0xF0 */ virtual void unkVirtual_0xF0();
    /* 0xF4 */ virtual void unkVirtual_0xF4();
    /* 0xF8 */ virtual void unkVirtual_0xF8();
    /* 0xFC */ virtual void unkVirtual_0xFC();
    /* 0x100 */ virtual void unkVirtual_0x100();
    /* 0x104 */ virtual void unkVirtual_0x104();
    /* 0x108 */ virtual void unkVirtual_0x108();
    /* 0x10C */ virtual void unkVirtual_0x10C();
    /* 0x110 */ virtual void unkVirtual_0x110();
    /* 0x114 */ virtual void unkVirtual_0x114();
    /* 0x118 */ virtual void unkVirtual_0x118();
    /* 0x11C */ virtual void unkVirtual_0x11C();
    /* 0x120 */ virtual void unkVirtual_0x120();
    /* 0x124 */ virtual void unkVirtual_0x124();
    /* 0x128 */ virtual void unkVirtual_0x128();
    /* 0x12C */ virtual void unkVirtual_0x12C();
    /* 0x130 */ virtual bool setBlackWhite(JUTColor black, JUTColor white);
};

/* full layout in text_8038DA00.c */
struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x154];
    /* 0x154 */ JUTFont* mFont;
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ JKRArchive* unk_0x10;
};

/* Prologue screen, same object as in text_8044C038.c (destructor fn_8044C1CC) */
struct UnkPrologueScreen {
    /* 0x00 */ void* mVtable;
    /* 0x04 */ J2DScreen* mScreen;
    /* 0x08 */ J2DScreen* mTextScreen;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ u8 unk_0x18;
};

extern "C" {
extern u8 lbl_804B1D20[];         /* UnkPrologueScreen vtable */
extern const char lbl_80490FA0[]; /* "op_prologue.blo" */
extern const char lbl_80490FB0[]; /* "op_prologue_m.blo" */
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AD78* lbl_8053AD78;
extern UnkPrologueScreen* lbl_8053AF38;
extern const f32 lbl_80543DC8; /* 0.0f */
extern const f32 lbl_80543DCC; /* 308.0f */
extern const f32 lbl_80543DD0; /* 6.0f */

void* fn_80084370(u32 size);                                                         /* operator new */
J2DScreen* fn_8009C4EC(J2DScreen* self);                                             /* J2DScreen::J2DScreen */
bool fn_8009C69C(J2DScreen* self, const char* name, u32 flags, JKRArchive* archive); /* J2DScreen::setPriority */
TBox2* fn_80095FB4(J2DPane* self);                                                   /* J2DPane::getGlbBounds */
char* fn_8009F0D0(J2DPane* self);                                                    /* J2DTextBox::getStringPtr */
f32 fn_803832BC(char* dst, u32 messageId, s32 arg2, char* dst2, char* dst3);
}

class J2DScreen {
public:
    J2DScreen() { fn_8009C4EC(this); }

    J2DPane* search(u64 tag) { return ((J2DPane*)this)->search(tag); }

    /* 0x000 */ u8 unk_0x000[0x118];
}; // size 0x118
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkPrologueScreen* fn_8044C260(UnkPrologueScreen* self) {
    self->mVtable = lbl_804B1D20;
    lbl_8053AF38 = self;

    self->mScreen = new J2DScreen();
    fn_8009C69C(self->mScreen, lbl_80490FA0, 0x1100000, lbl_80529DEC.unk_0x10);
    self->mTextScreen = new J2DScreen();
    fn_8009C69C(self->mTextScreen, lbl_80490FB0, 0x1100000, lbl_80529DEC.unk_0x10);

    JUTFont* font = lbl_8053AD78->mFont;
    ((J2DTextBox*)self->mTextScreen->search('Tp01'))->setFont(font);
    font = lbl_8053AD78->mFont;
    ((J2DTextBox*)self->mTextScreen->search('Tp02'))->setFont(font);

    fn_803832BC(fn_8009F0D0(self->mTextScreen->search('Tp01')), 0x14A, 0, 0, 0);
    fn_803832BC(fn_8009F0D0(self->mTextScreen->search('Tp02')), 0x14A, 0, 0, 0);

    self->unk_0x0C = lbl_80543DCC + fn_80095FB4(self->mTextScreen->search('Tp01'))->y0;
    self->unk_0x10 = lbl_80543DCC + fn_80095FB4(self->mTextScreen->search('Tp02'))->y0;

    f32 height = self->mTextScreen->search('Tp01')->mBounds.getHeight();
    J2DPane* pane = self->mTextScreen->search('Tp01');
    J2DPane* textPane = self->mTextScreen->search('Tp01');
    height = lbl_80543DD0 * height;
    textPane->resize(pane->mBounds.x1 - pane->mBounds.x0, height);
    pane = self->mTextScreen->search('Tp02');
    self->mTextScreen->search('Tp02')->resize(pane->mBounds.x1 - pane->mBounds.x0, height);

    ((J2DPicture*)self->mTextScreen->search('Pblk01'))->setBlackWhite(JUTColor(0), JUTColor(0));

    self->unk_0x18 = 0;
    self->unk_0x14 = lbl_80543DC8;
    return self;
}
#pragma cplusplus reset
