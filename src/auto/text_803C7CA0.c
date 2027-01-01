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
    /* 0x08 */ f32 mInitPosX;
    /* 0x0C */ u8 unk_0x0C[0x26 - 0xC];
    /* 0x26 */ s16 unk_0x26;
    /* 0x28 */ u8 mInitAlpha;
};

/* same object as in text_803CE370.c */
struct UnkStruct_803CE370 {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ J2DPane* mScreen;
    /* 0x00C */ u8 unk_0x00C[0x24 - 0xC];
    /* 0x024 */ UnkPaneAnm* unk_0x024[2];
    /* 0x02C */ u8 unk_0x02C[0x34 - 0x2C];
    /* 0x034 */ UnkPaneAnm* unk_0x034; /* cursor pane */
    /* 0x038 */ u8 unk_0x038[0x80 - 0x38];
    /* 0x080 */ s32 unk_0x080;
    /* 0x084 */ u8 unk_0x084[0xDA - 0x84];
    /* 0x0DA */ s16 unk_0x0DA; /* frame of the selected pane's bounce */
    /* 0x0DC */ u8 unk_0x0DC[0x110 - 0xDC];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111[0x114 - 0x111];
    /* 0x114 */ u8 mCursor;
};

extern "C" {
extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AF80;
extern const f32 lbl_80543458; /* 0.0f */
extern const f32 lbl_805434A4; /* 5.0f */
extern const f32 lbl_805434A8;

u32 fn_80309C4C(void* self, u32 mask, s32 count);
void fn_803C02CC(UnkStruct_803CE370* self);
void fn_803C1054(UnkStruct_803CE370* self);
void fn_804023D0(UnkPaneAnm* self, J2DPane* pane, u8 alpha);
BOOL fn_8040245C(UnkPaneAnm* self, s16 duration, u8 startAlpha, u8 endAlpha, u8 easing);
void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}
#pragma cplusplus reset
