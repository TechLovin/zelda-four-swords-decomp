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
    JUTColor() { set(0xFFFFFFFF); }
    JUTColor(u32 color) { set(color); }
    void set(u32 color) { *(u32*)&r = color; }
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

    void show() { mVisible = true; }

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x04];
    /* 0xB0 */ bool mVisible;
};

class J2DTextBox : public J2DPane {
public:
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual void unkVirtual_0xA8();
    /* 0xAC */ virtual bool setBlackWhite(JUTColor black, JUTColor white);
};

/* A layout pane and its movement (see fn_80402940) and fade (see fn_80402628). */
struct UnkPaneMove {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x22 - 0x8];
    /* 0x22 */ s16 mFrame;
    /* 0x24 */ u8 unk_0x24[2];
    /* 0x26 */ s16 mFadeFrame;
    /* 0x28 */ u8 mAlpha;
};

/* Same class as in text_80443D5C.c, text_80444590.c and text_804445E0.c */
struct UnkStruct_804446F0 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ UnkPaneMove* mPane;
    /* 0x0C */ UnkPaneMove* mFadePane;
    /* 0x10 */ UnkPaneMove* unk_0x10[6];
    /* 0x28 */ UnkPaneMove* unk_0x28[2];
    /* 0x30 */ JUTColor unk_0x30;
    /* 0x34 */ JUTColor unk_0x34;
    /* 0x38 */ JUTColor unk_0x38;
    /* 0x3C */ JUTColor unk_0x3C;
    /* 0x40 */ f32 unk_0x40;
    /* 0x44 */ s32 mValue; /* number shown in the messages */
    /* 0x48 */ s32 unk_0x48;
    /* 0x4C */ u8 unk_0x4C;
    /* 0x4D */ u8 mState;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;

    u32 getRandom() {
        mRandomSeed = mRandomSeed * 0x19660D + 0x3C6EF35F;
        return mRandomSeed;
    }
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80543D70; // 11.0f
extern const f32 lbl_80543D74; // 1.0f
extern const f32 lbl_80543D78; // 0.0f
extern const f32 lbl_80543D84;

char* fn_8009F0D0(J2DPane* self); /* J2DTextBox::getStringPtr */
void fn_80402E08(UnkPaneMove* self, f32 x, f32 y);
void fn_80443B0C(UnkStruct_804446F0* self, char* buffer, s32 index, s32 value);
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((self->getRandom() >> 9) | 0x3F800000) - lbl_80543D74;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_804446F0(UnkStruct_804446F0* self, s32 value) {
    self->mValue = value;
    fn_80443B0C(self, fn_8009F0D0(self->mScreen->search('Tmm01')), 0x241, value);
    fn_80443B0C(self, fn_8009F0D0(self->mScreen->search('Tmm02')), 0x241, value);
    fn_80443B0C(self, fn_8009F0D0(self->mScreen->search('Tmm03')), 0x242, value);
    fn_80443B0C(self, fn_8009F0D0(self->mScreen->search('Tmm04')), 0x242, value);
    fn_80443B0C(self, fn_8009F0D0(self->mScreen->search('Tmm05')), 0x243, value);
    fn_80443B0C(self, fn_8009F0D0(self->mScreen->search('Tmm06')), 0x243, value);

    fn_80402E08(self->mPane, lbl_80543D78, lbl_80543D84);
    self->mPane->mFrame = 0;
    self->mFadePane->mPane->setAlpha(0);
    self->mFadePane->mFadeFrame = 0;
    self->unk_0x10[0]->mPane->show();
    self->unk_0x10[1]->mPane->show();
    self->unk_0x48 = (s32)(lbl_80543D70 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 10;
    self->unk_0x4C = 0;

    ((J2DTextBox*)self->mScreen->search('Tmm03'))->setBlackWhite(self->unk_0x30, self->unk_0x34);
    ((J2DTextBox*)self->mScreen->search('Tmm05'))->setBlackWhite(self->unk_0x38, self->unk_0x3C);

    for (s32 i = 0; i < 6; i++) {
        fn_80402E08(self->unk_0x10[i], lbl_80543D78, self->unk_0x40);
    }
    for (s32 i = 0; i < 2; i++) {
        fn_80402E08(self->unk_0x28[i], lbl_80543D78, self->unk_0x40);
    }
    self->mState = 0;
}
#pragma cplusplus reset
