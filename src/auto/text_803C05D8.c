// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* Class, slot and member names follow JSystem (inferred) */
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

    void show() { mVisible = TRUE; }
    void hide() { mVisible = FALSE; }

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x4];
    /* 0xB0 */ u8 mVisible;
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
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ J2DPane* unk_0x004; /* another screen */
    /* 0x008 */ J2DPane* mScreen;
    /* 0x00C */ u8 unk_0x00C[0x14 - 0xC];
    /* 0x014 */ UnkPaneAnm* unk_0x014[3];
    /* 0x020 */ UnkPaneAnm* unk_0x020;
    /* 0x024 */ UnkPaneAnm* unk_0x024[2];
    /* 0x02C */ u8 unk_0x02C[0x34 - 0x2C];
    /* 0x034 */ UnkPaneAnm* unk_0x034; /* cursor pane */
    /* 0x038 */ UnkPaneAnm* unk_0x038[3];
    /* 0x044 */ UnkPaneAnm* unk_0x044[3];
    /* 0x050 */ UnkPaneAnm* unk_0x050;
    /* 0x054 */ u8 unk_0x054[0xA0 - 0x54];
    /* 0x0A0 */ s32 unk_0x0A0; /* save entry, bit number in unk_0x115 */
    /* 0x0A4 */ u8 unk_0x0A4[0xA8 - 0xA4];
    /* 0x0A8 */ s32 unk_0x0A8;
    /* 0x0AC */ u8 unk_0x0AC[0xB8 - 0xAC];
    /* 0x0B8 */ s32 unk_0x0B8[8]; /* fn_803B8CAC of each index */
    /* 0x0D8 */ s16 unk_0x0D8;
    /* 0x0DA */ s16 unk_0x0DA;
    /* 0x0DC */ u8 unk_0x0DC[0x110 - 0xDC];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 mPrevState;
    /* 0x113 */ u8 unk_0x113[0x115 - 0x113];
    /* 0x115 */ u8 unk_0x115;
    /* 0x116 */ u8 unk_0x116[0x196 - 0x116];
    /* 0x196 */ u8 mPaneAlpha[9];
};

extern "C" {
extern const u64 lbl_80476938[9];  /* pane tags */
extern const u64 lbl_80476980[10]; /* pane tags */
extern const f32 lbl_80543458;
extern const f32 lbl_80543498;

char* fn_8009F0D0(J2DPane* self); /* J2DTextBox::getStringPtr */
f32 fn_803832BC(char* dst, u32 messageId, s32 arg2, char* dst2, char* dst3);
u8 fn_803B8CAC(s32 entry, s32 index);
u8 fn_803B90E4(s32 entry, s32 index);
void fn_804023D0(UnkPaneAnm* self, J2DPane* pane, u8 alpha);
void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
}

static inline void UnkStruct_803CE370_resetPaneAlphas(UnkStruct_803CE370* self) {
    for (s32 i = 0; i < 9; i++) {
        fn_804023D0(self->unk_0x020, self->unk_0x004->search(lbl_80476938[i]), self->mPaneAlpha[i]);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803C05D8(UnkStruct_803CE370* self) {
    for (s32 i = 0; i < 8; i++) {
        if (fn_803B90E4(self->unk_0x0A0, i)) {
            self->unk_0x004->search(lbl_80476980[i + 2])->mVisible = FALSE;
        } else {
            self->unk_0x004->search(lbl_80476980[i + 2])->mVisible = TRUE;
        }
    }

    self->unk_0x0A8 = self->unk_0x0A0;
    for (s32 i = 0; i < 8; i++) {
        self->unk_0x0B8[i] = fn_803B8CAC(self->unk_0x0A0, i);
    }

    self->unk_0x050->mPane->setAlpha(0);
    fn_804023D0(self->unk_0x050, self->mScreen->search('Pfcur01'), self->unk_0x050->mInitAlpha);
    fn_804023D0(self->unk_0x050, self->mScreen->search('Pfcur02'), self->unk_0x050->mInitAlpha);
    fn_804023D0(self->unk_0x050, self->mScreen->search('Pfcur03'), self->unk_0x050->mInitAlpha);
    fn_804023D0(self->unk_0x050, self->mScreen->search('Pfcur04'), self->unk_0x050->mInitAlpha);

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

    self->unk_0x034->mPane->setAlpha(0);
    fn_804023D0(self->unk_0x034, self->mScreen->search('Paccur01'), self->unk_0x034->mInitAlpha);
    self->unk_0x034->unk_0x26 = 0;

    if (self->unk_0x115 & (u8)(1 << self->unk_0x0A0)) {
        self->unk_0x020->mPane->mVisible = TRUE;
        fn_80402E08(self->unk_0x020, lbl_80543498, lbl_80543458);
        self->unk_0x020->unk_0x20 = 0;
        self->unk_0x020->mPane->setAlpha(0);
        UnkStruct_803CE370_resetPaneAlphas(self);
        self->unk_0x020->unk_0x26 = 0;
    } else {
        self->unk_0x014[0]->unk_0x20 = 0;
        self->unk_0x014[0]->unk_0x26 = 0;
        self->unk_0x014[1]->unk_0x20 = 0;
        self->unk_0x014[1]->unk_0x26 = 0;
        self->unk_0x014[2]->unk_0x20 = 0;
        self->unk_0x014[2]->unk_0x26 = 0;
    }

    fn_803832BC(fn_8009F0D0(self->mScreen->search('Tstr01')), 0x11E, 0, 0, 0);
    fn_803832BC(fn_8009F0D0(self->mScreen->search('Tcop01')), 0x11F, 0, 0, 0);

    self->unk_0x024[0]->unk_0x22 = 0;
    self->unk_0x024[0]->unk_0x26 = 0;
    self->unk_0x024[1]->unk_0x22 = 0;
    self->unk_0x024[1]->unk_0x26 = 0;
    self->unk_0x0D8 = 0;
    self->unk_0x0DA = 0;
    self->mPrevState = self->mState;
    self->mState = 26;
}
#pragma cplusplus reset
