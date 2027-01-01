// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

/* Class, slot and member names follow JSystem (inferred) */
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

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPane {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ f32 unk_0x08;
};

/* Same class as UnkSelectScreen in text_803DD3E0.c */
struct UnkSelectScreen {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ u8 unk_0x08[0x50 - 0x8];
    /* 0x50 */ UnkPane* unk_0x50;
    /* 0x54 */ UnkPane* unk_0x54;
    /* 0x58 */ UnkPane* unk_0x58;
    /* 0x5C */ u8 unk_0x5C[0x80 - 0x5C];
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ s32 unk_0x84;
    /* 0x88 */ s32 mMoveFrame;
    /* 0x8C */ s32 mColorFrame;
    /* 0x90 */ u8 unk_0x90[0xA2 - 0x90];
    /* 0xA2 */ u8 mCursorAlpha;
};

extern "C" {
extern const f32 lbl_805435E8; /* 1.0f */
extern const f32 lbl_805435F8;
extern const f32 lbl_805435FC;
extern const f32 lbl_80543600;
extern const f32 lbl_80543604;

void fn_80402E08(UnkPane* self, f32 x, f32 y);
}

#pragma exceptions reset
#pragma cplusplus reset
