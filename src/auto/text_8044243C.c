// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
class JKRArchive;
class JUTFont;
class J2DScreen;
class UnkPane;

/* Class, slot and parameter names follow JSystem (inferred) */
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
};

class J2DTextBox : public J2DPane {
public:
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
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void setFont(JUTFont* font);
};

extern "C" {
extern void* lbl_804AF86C[];      /* UnkPane vtable */
extern void* lbl_804B19F0[];      /* Manager80442368 vtable */
extern const char lbl_8048FAF0[]; /* "gba_connect_error_window.blo" */
extern const f32 lbl_80543D40;    /* 0.0f */
extern const f32 lbl_80543D44;

void* fn_80084370(u32 size);                                                         /* operator new */
bool fn_8009C69C(J2DScreen* self, const char* name, u32 flags, JKRArchive* archive); /* J2DScreen::setPriority */
void fn_80402E08(UnkPane* self, f32 x, f32 y);
void fn_80402F04(UnkPane* self, J2DPane* pane);
}

class J2DScreen {
public:
    J2DScreen(); /* fn_8009C4EC */

    J2DPane* search(u64 tag) { return ((J2DPane*)this)->search(tag); }

    /* 0x000 */ u8 unk_0x000[0x118];
}; // size 0x118

class UnkPane {
public:
    UnkPane() { mVtable = lbl_804AF86C; }

    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 unk_0x08[6];
    /* 0x20 */ s16 unk_0x20[4];
    /* 0x28 */ u8 mAlpha;
}; // size 0x2C

/* "GBA disconnected" window */
class Manager80442368 {
public:
    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DScreen* mScreen;
    /* 0x08 */ UnkPane* unk_0x08;
    /* 0x0C */ UnkPane* unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14; // player index
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
}; // size 0x20

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ JKRArchive* unk_0x20;
};

struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x154];
    /* 0x154 */ JUTFont* mFont;
};

extern "C" UnkStruct_80529DEC lbl_80529DEC;
extern "C" UnkStruct_8053AD78* lbl_8053AD78;
extern "C" Manager80442368* lbl_8053AEE0; /* the only instance */
#pragma cplusplus reset

#pragma exceptions on

#pragma cplusplus on
extern "C" Manager80442368* fn_8044243C(Manager80442368* self) {
    self->mVtable = lbl_804B19F0;
    lbl_8053AEE0 = self;

    self->mScreen = new J2DScreen();
    fn_8009C69C(self->mScreen, lbl_8048FAF0, 0x1100000, lbl_80529DEC.unk_0x20);

    JUTFont* font = lbl_8053AD78->mFont;
    ((J2DTextBox*)self->mScreen->search('Twt01'))->setFont(font);

    self->unk_0x08 = new UnkPane();
    fn_80402F04(self->unk_0x08, self->mScreen->search('Pwblk01'));

    self->unk_0x0C = new UnkPane();
    fn_80402F04(self->unk_0x0C, self->mScreen->search('Ndatag01'));

    self->unk_0x08->mPane->setAlpha(0);
    self->unk_0x08->unk_0x20[3] = 0;
    fn_80402E08(self->unk_0x0C, lbl_80543D40, lbl_80543D44);
    self->unk_0x0C->unk_0x20[1] = 0;

    self->unk_0x10 = 0x16;
    self->unk_0x14 = 0;
    self->unk_0x18 = 0;
    self->unk_0x1C = 0;
    return self;
}
#pragma cplusplus reset
