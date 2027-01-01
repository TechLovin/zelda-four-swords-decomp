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

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
};

/* same object as in text_803CE370.c */
struct UnkStruct_803CE370 {
    /* 0x000 */ u8 unk_0x000[0x8];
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
    /* 0x054 */ u8 unk_0x054[0x84 - 0x54];
    /* 0x084 */ u32 mMessageId;
    /* 0x088 */ u8 unk_0x088[0xA4 - 0x88];
    /* 0x0A4 */ s32 unk_0x0A4; /* bit number in unk_0x115 */
    /* 0x0A8 */ u8 unk_0x0A8[0xB0 - 0xA8];
    /* 0x0B0 */ s32 mTimer;
    /* 0x0B4 */ u8 unk_0x0B4[0xD8 - 0xB4];
    /* 0x0D8 */ s16 unk_0x0D8;
    /* 0x0DA */ s16 unk_0x0DA;
    /* 0x0DC */ u8 unk_0x0DC[0x110 - 0xDC];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 mPrevState;
    /* 0x113 */ u8 unk_0x113[0x115 - 0x113];
    /* 0x115 */ u8 unk_0x115;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80543458;
extern const f32 lbl_80543494;

char* fn_8009F0D0(J2DPane* self); /* J2DTextBox::getStringPtr */
f32 fn_803832BC(char* dst, u32 messageId, s32 arg2, char* dst2, char* dst3);
void fn_803CE4CC(UnkStruct_803CE370* self);
void fn_804023D0(UnkPaneAnm* self, J2DPane* pane, u8 alpha);
void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803BF698(UnkStruct_803CE370* self) {
    fn_803CE4CC(self);

    u32 messageId = 0x117;
    if (lbl_8053AAF8->unk_0x7F) {
        messageId = 0x116;
    }
    self->mMessageId = messageId;
    fn_803832BC(fn_8009F0D0(self->mScreen->search('Tft01')), self->mMessageId, 0, 0, 0);
    if (self->mMessageId == 0x60 || self->mMessageId == 0x64) {
        self->mTimer = 90;
    }

    fn_80402E08(self->unk_0x050, lbl_80543494, lbl_80543458);
    self->unk_0x050->unk_0x20 = 0;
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

    if (self->unk_0x115 & (u8)(1 << self->unk_0x0A4)) {
        self->unk_0x020->unk_0x20 = 0;
        self->unk_0x020->unk_0x26 = 0;
    } else {
        self->unk_0x014[0]->unk_0x20 = 0;
        self->unk_0x014[0]->unk_0x26 = 0;
        self->unk_0x014[1]->unk_0x20 = 0;
        self->unk_0x014[1]->unk_0x26 = 0;
        self->unk_0x014[2]->unk_0x20 = 0;
        self->unk_0x014[2]->unk_0x26 = 0;
    }

    self->unk_0x024[0]->unk_0x22 = 0;
    self->unk_0x024[0]->unk_0x26 = 0;
    self->unk_0x024[1]->unk_0x22 = 0;
    self->unk_0x024[1]->unk_0x26 = 0;
    self->unk_0x0D8 = 0;
    self->unk_0x0DA = 0;
    self->mPrevState = self->mState;
    self->mState = 39;
}
#pragma cplusplus reset
