// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801EB950 {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ f32 unk_0x1C;
    /* 0x20 */ f32 unk_0x20;
    /* 0x24 */ f32 unk_0x24;
    /* 0x28 */ f32 unk_0x28;
    /* 0x2C */ f32 unk_0x2C;
    /* 0x30 */ s16 unk_0x30;
    /* 0x34 */ s32 unk_0x34[7];
    /* 0x50 */ s32 unk_0x50;
    /* 0x54 */ f32 unk_0x54;
    /* 0x58 */ f32 unk_0x58;
    /* 0x5C */ u8 unk_0x5C;
    /* 0x5E */ s16 unk_0x5E;
} UnkStruct_801EB950;

extern const f32 lbl_8053F678;
extern const f32 lbl_8053F69C;
extern const f32 lbl_8053F6A0;
extern const f32 lbl_8053F6A4;
extern const f32 lbl_8053F6A8;
extern const f32 lbl_8053F6AC;
extern const f32 lbl_8053F6B0;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
