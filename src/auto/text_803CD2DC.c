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
    /* 0x10 */ virtual void unk_0x10();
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

struct TBox2 {
    /* 0x00 */ f32 x0;
    /* 0x04 */ f32 y0;
    /* 0x08 */ f32 x1;
    /* 0x0C */ f32 y1;
};

extern "C" TBox2* fn_80095FB4(J2DPane* self); /* J2DPane::getGlbBounds */

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPaneAnm {
    f32 getGlobalPosY() { return fn_80095FB4(mPane)->y0; }
    f32 getInitPosY() { return mInitPosY; }

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 mInitPosX;
    /* 0x0C */ f32 mInitPosY;
    /* 0x10 */ u8 unk_0x10[0x26 - 0x10];
    /* 0x26 */ s16 unk_0x26;
    /* 0x28 */ u8 mInitAlpha;
};

/* same object as in text_803CE370.c */
struct UnkStruct_803CE370 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ J2DPane* unk_0x004;
    /* 0x008 */ J2DPane* mScreen;
    /* 0x00C */ u8 unk_0x00C[0x44 - 0xC];
    /* 0x044 */ UnkPaneAnm* unk_0x044[3]; /* one per save file */
    /* 0x050 */ UnkPaneAnm* unk_0x050;    /* cursor pane */
    /* 0x054 */ u8 unk_0x054[0x84 - 0x54];
    /* 0x084 */ u32 mMessageId;
    /* 0x088 */ u8 unk_0x088[0xA0 - 0x88];
    /* 0x0A0 */ s32 unk_0x0A0;
    /* 0x0A4 */ s32 unk_0x0A4; /* selected save file */
    /* 0x0A8 */ u8 unk_0x0A8[0xB0 - 0xA8];
    /* 0x0B0 */ s32 mTimer;
    /* 0x0B4 */ u8 unk_0x0B4[0xDA - 0xB4];
    /* 0x0DA */ s16 unk_0x0DA;
    /* 0x0DC */ u8 unk_0x0DC[0x110 - 0xDC];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111[0x114 - 0x111];
    /* 0x114 */ u8 mCursor;
    /* 0x115 */ u8 unk_0x115; /* one bit per save file */
    /* 0x116 */ u8 unk_0x116;
    /* 0x117 */ u8 unk_0x117[0x1A3 - 0x117];
    /* 0x1A3 */ u8 unk_0x1A3;
    /* 0x1A4 */ u8 unk_0x1A4[0x1A8 - 0x1A4];
    /* 0x1A8 */ s32 unk_0x1A8;
};

extern "C" {
extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AEC0;
extern void* lbl_8053AF80;

char* fn_8009F0D0(J2DPane* self); /* J2DTextBox::getStringPtr */
u32 fn_80309A9C(void* self, u32 mask, s32 playerCount);
u32 fn_80309C4C(void* self, u32 mask, s32 playerCount);
f32 fn_803832BC(char* dst, u32 messageId, s32 arg2, char* dst2, char* dst3);
void fn_803BF9C4(UnkStruct_803CE370* self);
void fn_803C1734(UnkStruct_803CE370* self);
void fn_804023D0(UnkPaneAnm* self, J2DPane* pane, u8 alpha);
BOOL fn_8040245C(UnkPaneAnm* self, s16 duration, u8 startAlpha, u8 endAlpha, u8 easing);
void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
void fn_804310BC(void* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}
#pragma cplusplus reset
