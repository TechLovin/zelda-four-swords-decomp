// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct ResTIMG;

/* Class, slot and parameter names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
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
};

/* A layout pane and its movement (see fn_80402E08). */
class UnkPane;

/* Same object as in text_803F3324.c */
struct UnkStruct_803F267C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ J2DPane* mScreen;
    /* 0x010 */ u8 unk_0x010[0x74 - 0x10];
    /* 0x074 */ UnkPane* unk_0x074;
    /* 0x078 */ u8 unk_0x078[0x15C - 0x78];
    /* 0x15C */ f32 unk_0x15C; // 'Pmbabb07': x
    /* 0x160 */ f32 unk_0x160; // y
    /* 0x164 */ f32 unk_0x164; // y offset
    /* 0x168 */ f32 unk_0x168; // y offset of the pane 0x74
    /* 0x16C */ f32 unk_0x16C[3]; // 'Pstab04', 'Phanb04', 'Prub04': x
    /* 0x178 */ f32 unk_0x178[3]; // y
    /* 0x184 */ f32 unk_0x184[3]; // x offset
    /* 0x190 */ f32 unk_0x190; // 'Plibkk03': x
    /* 0x194 */ f32 unk_0x194; // y
    /* 0x198 */ f32 unk_0x198; // x offset
    /* 0x19C */ u8 unk_0x19C[0x1AC - 0x19C];
    /* 0x1AC */ s32 unk_0x1AC;
    /* 0x1B0 */ u8 unk_0x1B0[0x1C4 - 0x1B0];
    /* 0x1C4 */ s32 mState;
    /* 0x1C8 */ s32 mPrevState;
    /* 0x1CC */ u8 unk_0x1CC[0x1D0 - 0x1CC];
    /* 0x1D0 */ s32 unk_0x1D0;
    /* 0x1D4 */ u8 unk_0x1D4[0x210 - 0x1D4];
    /* 0x210 */ s32 unk_0x210;
    /* 0x214 */ u8 unk_0x214[0x240 - 0x214];
    /* 0x240 */ s16 unk_0x240;
};

struct UnkRodata_80478A60 {
    /* 0x000 */ u8 unk_0x000[0xF30];
    /* 0xF30 */ char unk_0xF30[3][0x14]; // texture names
};

extern "C" {
extern const UnkRodata_80478A60 lbl_80478A60;
extern const f32 lbl_8054372C;
extern const f32 lbl_80543754;
extern const f32 lbl_8054375C;
extern const f32 lbl_80543760;

char* fn_8009F0D0(J2DPane* self); /* J2DTextBox::getStringPtr */
f32 fn_803832BC(char* dst, u32 messageId, s32 arg2, char* dst2, char* dst3);
void fn_80402E08(UnkPane* self, f32 x, f32 y);
void* fn_804031C4(u32 type, const char* name); /* gets a resource from the archive */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803F267C(UnkStruct_803F267C* self) {
    const UnkRodata_80478A60* rodata = &lbl_80478A60;
    char* handText = fn_8009F0D0(self->mScreen->search('Than01'));
    char* startText = fn_8009F0D0(self->mScreen->search('Tsta01'));
    char* ruleText = fn_8009F0D0(self->mScreen->search('Trule01'));

    fn_803832BC(startText, 0x11B, 0, 0, 0);
    fn_803832BC(handText, 0xAC, 0, 0, 0);
    fn_803832BC(ruleText, 0xF7, 0, 0, 0);

    if (self->unk_0x1AC == 0) {
        const ResTIMG* timg = (const ResTIMG*)fn_804031C4('TIMG', rodata->unk_0xF30[0]);
        ((J2DPicture*)self->mScreen->search('Pnop02'))->changeTexture(timg, 0);
        ((J2DPicture*)self->mScreen->search('Pnop01'))->changeTexture(timg, 0);
    } else if (self->unk_0x1AC == 1) {
        const ResTIMG* timg = (const ResTIMG*)fn_804031C4('TIMG', rodata->unk_0xF30[1]);
        ((J2DPicture*)self->mScreen->search('Pnop02'))->changeTexture(timg, 0);
        ((J2DPicture*)self->mScreen->search('Pnop01'))->changeTexture(timg, 0);
    } else {
        const ResTIMG* timg = (const ResTIMG*)fn_804031C4('TIMG', rodata->unk_0xF30[2]);
        ((J2DPicture*)self->mScreen->search('Pnop02'))->changeTexture(timg, 0);
        ((J2DPicture*)self->mScreen->search('Pnop01'))->changeTexture(timg, 0);
    }

    self->unk_0x164 = lbl_80543754;
    self->unk_0x168 = lbl_80543754;
    self->unk_0x184[0] = lbl_8054375C;
    self->unk_0x184[1] = lbl_8054375C;
    self->unk_0x184[2] = lbl_8054375C;
    self->unk_0x198 = lbl_80543760;

    self->mScreen->search('Pmbabb07')->move(self->unk_0x15C, self->unk_0x160 + self->unk_0x164);
    fn_80402E08(self->unk_0x074, lbl_8054372C, self->unk_0x168);
    self->mScreen->search('Pstab04')->move(self->unk_0x16C[0] + self->unk_0x184[0], self->unk_0x178[0]);
    self->mScreen->search('Phanb04')->move(self->unk_0x16C[1] + self->unk_0x184[1], self->unk_0x178[1]);
    self->mScreen->search('Prub04')->move(self->unk_0x16C[2] + self->unk_0x184[2], self->unk_0x178[2]);
    self->mScreen->search('Plibkk03')->move(self->unk_0x190 + self->unk_0x198, self->unk_0x194);

    self->unk_0x1D0 = 0;
    self->unk_0x240 = 0;
    self->unk_0x210 = 0;
    self->mPrevState = self->mState;
    self->mState = 7;
}
#pragma cplusplus reset
