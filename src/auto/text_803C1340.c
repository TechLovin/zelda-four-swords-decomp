// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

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

class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void unk_0x14();
    /* 0x18 */ virtual void unk_0x18();
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void unk_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unk_0x28();
    /* 0x2C */ virtual void unk_0x2C();
    /* 0x30 */ virtual void unk_0x30();
    /* 0x34 */ virtual void unk_0x34();
    /* 0x38 */ virtual void unk_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

class J2DPicture : public J2DPane {
public:
    /* 0x40 */ virtual void unk_0x40();
    /* 0x44 */ virtual void unk_0x44();
    /* 0x48 */ virtual void unk_0x48();
    /* 0x4C */ virtual void unk_0x4C();
    /* 0x50 */ virtual void unk_0x50();
    /* 0x54 */ virtual void unk_0x54();
    /* 0x58 */ virtual void unk_0x58();
    /* 0x5C */ virtual void unk_0x5C();
    /* 0x60 */ virtual void unk_0x60();
    /* 0x64 */ virtual void unk_0x64();
    /* 0x68 */ virtual void unk_0x68();
    /* 0x6C */ virtual void unk_0x6C();
    /* 0x70 */ virtual void unk_0x70();
    /* 0x74 */ virtual void unk_0x74();
    /* 0x78 */ virtual void unk_0x78();
    /* 0x7C */ virtual void unk_0x7C();
    /* 0x80 */ virtual void unk_0x80();
    /* 0x84 */ virtual void unk_0x84();
    /* 0x88 */ virtual void unk_0x88();
    /* 0x8C */ virtual void unk_0x8C();
    /* 0x90 */ virtual void unk_0x90();
    /* 0x94 */ virtual void unk_0x94();
    /* 0x98 */ virtual void unk_0x98();
    /* 0x9C */ virtual void unk_0x9C();
    /* 0xA0 */ virtual void unk_0xA0();
    /* 0xA4 */ virtual void unk_0xA4();
    /* 0xA8 */ virtual void unk_0xA8();
    /* 0xAC */ virtual void unk_0xAC();
    /* 0xB0 */ virtual void unk_0xB0();
    /* 0xB4 */ virtual void unk_0xB4();
    /* 0xB8 */ virtual void unk_0xB8();
    /* 0xBC */ virtual void unk_0xBC();
    /* 0xC0 */ virtual void unk_0xC0();
    /* 0xC4 */ virtual void unk_0xC4();
    /* 0xC8 */ virtual void unk_0xC8();
    /* 0xCC */ virtual void unk_0xCC();
    /* 0xD0 */ virtual void unk_0xD0();
    /* 0xD4 */ virtual void unk_0xD4();
    /* 0xD8 */ virtual void unk_0xD8();
    /* 0xDC */ virtual void unk_0xDC();
    /* 0xE0 */ virtual void unk_0xE0();
    /* 0xE4 */ virtual void unk_0xE4();
    /* 0xE8 */ virtual void unk_0xE8();
    /* 0xEC */ virtual void unk_0xEC();
    /* 0xF0 */ virtual void unk_0xF0();
    /* 0xF4 */ virtual void unk_0xF4();
    /* 0xF8 */ virtual void unk_0xF8();
    /* 0xFC */ virtual void unk_0xFC();
    /* 0x100 */ virtual void unk_0x100();
    /* 0x104 */ virtual void unk_0x104();
    /* 0x108 */ virtual void unk_0x108();
    /* 0x10C */ virtual void unk_0x10C();
    /* 0x110 */ virtual void unk_0x110();
    /* 0x114 */ virtual void unk_0x114();
    /* 0x118 */ virtual void unk_0x118();
    /* 0x11C */ virtual void unk_0x11C();
    /* 0x120 */ virtual void unk_0x120();
    /* 0x124 */ virtual void unk_0x124();
    /* 0x128 */ virtual void unk_0x128();
    /* 0x12C */ virtual void unk_0x12C();
    /* 0x130 */ virtual bool setBlackWhite(JUTColor black, JUTColor white);
};

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPaneAnm {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x20 - 0x8];
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ u8 unk_0x24[0x26 - 0x24];
    /* 0x26 */ s16 unk_0x26;
    /* 0x28 */ u8 mInitAlpha;
};

/* same object as in text_803CE370.c */
struct UnkStruct_803CE370 {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ J2DPane* mScreen;
    /* 0x00C */ u8 unk_0x00C[0x14 - 0xC];
    /* 0x014 */ UnkPaneAnm* unk_0x014[3];
    /* 0x020 */ UnkPaneAnm* unk_0x020;
    /* 0x024 */ UnkPaneAnm* unk_0x024[4];
    /* 0x034 */ UnkPaneAnm* unk_0x034; /* cursor pane */
    /* 0x038 */ UnkPaneAnm* unk_0x038[3];
    /* 0x044 */ UnkPaneAnm* unk_0x044[3];
    /* 0x050 */ UnkPaneAnm* unk_0x050;
    /* 0x054 */ u8 unk_0x054[0x64 - 0x54];
    /* 0x064 */ f32 unk_0x064[3];
    /* 0x070 */ f32 unk_0x070[3];
    /* 0x07C */ u8 unk_0x07C[0xD8 - 0x7C];
    /* 0x0D8 */ s16 unk_0x0D8;
    /* 0x0DA */ s16 unk_0x0DA;
    /* 0x0DC */ u8 unk_0x0DC[0xE0 - 0xDC];
    /* 0x0E0 */ JUTColor mWhite; /* of the copy / delete buttons */
    /* 0x0E4 */ JUTColor mBlack;
    /* 0x0E8 */ u8 unk_0x0E8[0x110 - 0xE8];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 mPrevState;
};

extern "C" {
extern const f32 lbl_80543458;
extern const f32 lbl_80543494;

void fn_804023D0(UnkPaneAnm* self, J2DPane* pane, u8 alpha);
void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803C1340(UnkStruct_803CE370* self) {
    fn_80402E08(self->unk_0x050, lbl_80543494, lbl_80543458);
    self->unk_0x050->unk_0x20 = 0;
    self->unk_0x050->mPane->setAlpha(0);
    fn_804023D0(self->unk_0x050, self->mScreen->search('Pfcur01'), self->unk_0x050->mInitAlpha);
    fn_804023D0(self->unk_0x050, self->mScreen->search('Pfcur02'), self->unk_0x050->mInitAlpha);
    fn_804023D0(self->unk_0x050, self->mScreen->search('Pfcur03'), self->unk_0x050->mInitAlpha);
    fn_804023D0(self->unk_0x050, self->mScreen->search('Pfcur04'), self->unk_0x050->mInitAlpha);

    ((J2DPicture*)self->mScreen->search('Pcopb01'))->setBlackWhite(self->mBlack, self->mWhite);
    ((J2DPicture*)self->mScreen->search('Pcopb02'))->setBlackWhite(self->mBlack, self->mWhite);
    ((J2DPicture*)self->mScreen->search('Pdelb01'))->setBlackWhite(self->mBlack, self->mWhite);
    ((J2DPicture*)self->mScreen->search('Pdelb02'))->setBlackWhite(self->mBlack, self->mWhite);

    self->unk_0x038[0]->unk_0x20 = 0;
    self->unk_0x038[0]->unk_0x22 = 0;
    self->unk_0x038[0]->unk_0x26 = 0;
    self->unk_0x044[0]->unk_0x20 = 0;
    self->unk_0x044[0]->unk_0x22 = 0;
    self->unk_0x044[0]->unk_0x26 = 0;
    self->unk_0x038[1]->unk_0x20 = 0;
    self->unk_0x038[1]->unk_0x22 = 0;
    self->unk_0x038[1]->unk_0x26 = 0;
    self->unk_0x044[1]->unk_0x20 = 0;
    self->unk_0x044[1]->unk_0x22 = 0;
    self->unk_0x044[1]->unk_0x26 = 0;
    self->unk_0x038[2]->unk_0x20 = 0;
    self->unk_0x038[2]->unk_0x22 = 0;
    self->unk_0x038[2]->unk_0x26 = 0;
    self->unk_0x044[2]->unk_0x20 = 0;
    self->unk_0x044[2]->unk_0x22 = 0;
    self->unk_0x044[2]->unk_0x26 = 0;

    self->unk_0x014[0]->unk_0x20 = 0;
    self->unk_0x014[0]->unk_0x26 = 0;
    self->unk_0x014[1]->unk_0x20 = 0;
    self->unk_0x014[1]->unk_0x26 = 0;
    self->unk_0x014[2]->unk_0x20 = 0;
    self->unk_0x014[2]->unk_0x26 = 0;

    self->unk_0x034->mPane->setAlpha(0);
    fn_804023D0(self->unk_0x034, self->mScreen->search('Paccur01'), self->unk_0x034->mInitAlpha);
    self->unk_0x034->unk_0x26 = 0;

    self->unk_0x024[0]->unk_0x22 = 0;
    self->unk_0x024[0]->unk_0x26 = 0;
    self->unk_0x024[1]->unk_0x22 = 0;
    self->unk_0x024[1]->unk_0x26 = 0;
    self->unk_0x024[2]->unk_0x22 = 0;
    self->unk_0x024[2]->unk_0x26 = 0;
    self->unk_0x024[3]->unk_0x22 = 0;
    self->unk_0x024[3]->unk_0x26 = 0;

    self->unk_0x070[0] = lbl_80543458;
    self->unk_0x064[0] = lbl_80543458;
    self->unk_0x070[1] = lbl_80543458;
    self->unk_0x064[1] = lbl_80543458;
    self->unk_0x070[2] = lbl_80543458;
    self->unk_0x064[2] = lbl_80543458;
    self->unk_0x0D8 = 0;
    self->unk_0x0DA = 0;
    self->mPrevState = self->mState;
    self->mState = 20;
}
#pragma cplusplus reset
