// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u32 mStartColor; // RGBA8
    /* 0x240 */ u32 mColor;      // RGBA8
    /* 0x244 */ f32 mRed;
    /* 0x248 */ f32 mGreen;
    /* 0x24C */ f32 mBlue;
    /* 0x250 */ f32 mAlpha;
    /* 0x254 */ f32 mRedStep;
    /* 0x258 */ f32 mGreenStep;
    /* 0x25C */ f32 mBlueStep;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ UnkBox unk_0x26C;
} UnkActor;

extern const f32 lbl_805426B8; /* 0.0f */
extern const f32 lbl_80542708; /* 0.4f */
extern const f32 lbl_8054270C;

UnkScene* fn_802D6A9C(void);
void fn_8018330C(u32* color);
