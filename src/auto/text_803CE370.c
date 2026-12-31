// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void unk_0x10();
    /* 0x14 */ virtual void unk_0x14();
    /* 0x18 */ virtual void unk_0x18();
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void unk_0x20();
    /* 0x24 */ virtual void unk_0x24();
    /* 0x28 */ virtual void unk_0x28();
    /* 0x2C */ virtual void unk_0x2C();
    /* 0x30 */ virtual void unk_0x30();
    /* 0x34 */ virtual void unk_0x34();
    /* 0x38 */ virtual void unk_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

struct TBox2 {
    /* 0x00 */ f32 x0;
    /* 0x04 */ f32 y0;
    /* 0x08 */ f32 x1;
    /* 0x0C */ f32 y1;
};

extern "C" TBox2* fn_80095FB4(J2DPane* self); /* J2DPane::getGlbBounds */

struct UnkPaneAnm {
    f32 getGlobalPosX() { return fn_80095FB4(mPane)->x0; }
    f32 getInitPosX() { return unk_0x08; }

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x20 - 0xC];
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ u8 unk_0x22[0x26 - 0x22];
    /* 0x26 */ s16 unk_0x26;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
};

struct UnkStruct_803CE370 {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ J2DPane* mScreen;
    /* 0x00C */ u8 unk_0x00C[0x20 - 0xC];
    /* 0x020 */ UnkPaneAnm* unk_0x020;
    /* 0x024 */ u8 unk_0x024[0x80 - 0x24];
    /* 0x080 */ s32 unk_0x080;
    /* 0x084 */ u32 mMessageId;
    /* 0x088 */ u8 unk_0x088[0xB0 - 0x88];
    /* 0x0B0 */ s32 mTimer;
    /* 0x0B4 */ u8 unk_0x0B4[0x110 - 0xB4];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 mPrevState;
    /* 0x113 */ u8 unk_0x113[0x117 - 0x113];
    /* 0x117 */ u8 unk_0x117;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30;
extern void* lbl_8053AF80;
extern const f32 lbl_80543498;

TBox2* fn_80095FB4(J2DPane* self); /* J2DPane::getGlbBounds */
char* fn_8009F0D0(J2DPane* self);  /* J2DTextBox::getStringPtr */
u32 fn_80309C4C(void* self, u32 buttons, s32 arg2);
f32 fn_803832BC(char* dst, u32 messageId, s32 arg2, char* dst2, char* dst3);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

extern "C" void fn_803CE370(UnkStruct_803CE370* self) {
    if (self->mTimer > 0) {
        self->mTimer--;
    }
    if (fn_80309C4C(lbl_8053AD30, 0x1300, 1) || self->mTimer == 0) {
        self->mTimer = -1;
        self->unk_0x080 = 0;
        u32 messageId = 0x117;
        if (lbl_8053AAF8->unk_0x7F) {
            messageId = 0x116;
        }
        self->mMessageId = messageId;
        fn_803832BC(fn_8009F0D0(self->mScreen->search('Tft01')), self->mMessageId, 0, 0, 0);
        if (self->mMessageId == 0x60 || self->mMessageId == 0x64) {
            self->mTimer = 90;
        }
        if (fn_80095FB4(self->unk_0x020->mPane)->x0 - self->unk_0x020->getInitPosX() < lbl_80543498) {
            self->unk_0x020->unk_0x20 = 0;
            self->unk_0x020->unk_0x26 = 0;
            self->unk_0x117 = 1;
        }
        self->mPrevState = self->mState;
        self->mState = 1;
        fn_80458880(lbl_8053AF80, 11, -1);
    }
}
