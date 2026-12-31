// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 mLeft;
    /* 0x4 */ f32 mTop;
    /* 0x8 */ f32 mRight;
    /* 0xC */ f32 mBottom;
} UnkRect;

typedef struct UnkActor_80379BD8 {
    /* 0x000 */ u8 pad_0x00[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 pad_0x14[0x3C - 0x14];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 pad_0x48[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x60;
    /* 0x070 */ u8 pad_0x70[0x80 - 0x70];
    /* 0x080 */ UnkRect unk_0x80;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 pad_0x94[0x230 - 0x94];
    /* 0x230 */ s32 mType;
    /* 0x234 */ s32 unk_0x234;
} UnkActor_80379BD8;

extern const UnkRect lbl_804752C0[4]; // boxes of type 0, by direction
extern const UnkRect lbl_80475300[4]; // boxes of type 1, by direction
extern const f32 lbl_80543038;        // 0.0f
extern const f32 lbl_8054303C;        // 8.0f
