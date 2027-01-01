// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
struct ResTIMG;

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
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();

    void hide() { mVisible = false; }

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x04];
    /* 0xB0 */ bool mVisible;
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
};

class UnkPane;

/* Same object as in text_804495B8.c */
class UnkGeldmanScreen {
public:
    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ UnkPane* unk_0x08;
    /* 0x0C */ UnkPane* unk_0x0C[4];
    /* 0x1C */ UnkPane* unk_0x1C[4];
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x2F */ u8 unk_0x2F;
    /* 0x30 */ u8 unk_0x30;
    /* 0x31 */ u8 unk_0x31;
    /* 0x32 */ u8 unk_0x32; /* flags: bits 0-3 = one per player, bit 4 = lbl_80490B00 panes */
};

extern "C" {
extern const u64 lbl_80490940[4][2][7]; /* pane tags: player, side */
extern const u64 lbl_80490B00[13];      /* pane tags */
extern const char* lbl_804B1C68[10];    /* texture names */

void* fn_804030C4(u32 type, const char* name); /* gets a resource from the archive */
}
#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma exceptions on

#pragma cplusplus on
extern "C" void fn_804490B8(UnkGeldmanScreen* self) {
    const ResTIMG* timg;

    for (s32 i = 0; i < 4; i++) {
        self->unk_0x32 &= ~(u8)(1 << i);
        timg = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1C68[0]);
        ((J2DPicture*)self->mScreen->search(lbl_80490940[i][1][2]))->changeTexture(timg, 0);
        ((J2DPicture*)self->mScreen->search(lbl_80490940[i][1][3]))->changeTexture(timg, 0);
        ((J2DPicture*)self->mScreen->search(lbl_80490940[i][1][4]))->changeTexture(timg, 0);
        ((J2DPicture*)self->mScreen->search(lbl_80490940[i][1][5]))->changeTexture(timg, 0);
    }

    self->unk_0x32 &= ~0x10;
    timg = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1C68[0]);
    ((J2DPicture*)self->mScreen->search(lbl_80490B00[4]))->changeTexture(timg, 0);
    ((J2DPicture*)self->mScreen->search(lbl_80490B00[5]))->changeTexture(timg, 0);
    ((J2DPicture*)self->mScreen->search(lbl_80490B00[6]))->changeTexture(timg, 0);
    ((J2DPicture*)self->mScreen->search(lbl_80490B00[7]))->changeTexture(timg, 0);
    ((J2DPicture*)self->mScreen->search(lbl_80490B00[8]))->changeTexture(timg, 0);
    ((J2DPicture*)self->mScreen->search(lbl_80490B00[9]))->changeTexture(timg, 0);
    ((J2DPicture*)self->mScreen->search(lbl_80490B00[10]))->changeTexture(timg, 0);
    ((J2DPicture*)self->mScreen->search(lbl_80490B00[11]))->changeTexture(timg, 0);

    for (s32 i = 0; i < 4; i++) {
        self->mScreen->search(lbl_80490940[i][0][6])->mVisible = false;
        self->mScreen->search(lbl_80490940[i][1][6])->mVisible = false;
    }
    self->mScreen->search(lbl_80490B00[12])->hide();
}
#pragma cplusplus reset
