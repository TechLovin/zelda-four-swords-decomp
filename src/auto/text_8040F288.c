// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPaneMove {
    /* 0x00 */ u8 unk_0x0[0x26];
    /* 0x26 */ s16 unk_0x26;
} UnkPaneMove;

typedef struct UnkStruct_8040F288 {
    /* 0x000 */ u8 unk_0x0[0x278];
    /* 0x278 */ UnkPaneMove* unk_0x278[15];
    /* 0x2B4 */ u8 unk_0x2B4[0x350 - 0x2B4];
    /* 0x350 */ s32 unk_0x350; // state
    /* 0x354 */ s32 unk_0x354;
    /* 0x358 */ s32 unk_0x358; // frame counter
    /* 0x35C */ u8 unk_0x35C[0x39C - 0x35C];
    /* 0x39C */ f32 unk_0x39C;
    /* 0x3A0 */ u8 unk_0x3A0[0x65D - 0x3A0];
    /* 0x65D */ u8 unk_0x65D;
} UnkStruct_8040F288;

extern const f32 lbl_80543898; /* 0.0f */
extern const f32 lbl_80543914; /* 90.0f */
extern const f32 lbl_80543944; /* -250.0f */
extern const f32 lbl_80543984; /* 250.0f */

