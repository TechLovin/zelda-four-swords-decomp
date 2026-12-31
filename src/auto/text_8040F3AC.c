// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPaneMove UnkPaneMove;

typedef struct UnkStruct_8040F3AC {
    /* 0x000 */ u8 unk_0x0[0x11C];
    /* 0x11C */ UnkPaneMove* unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x228 - 0x120];
    /* 0x228 */ UnkPaneMove* unk_0x228[2][2];
    /* 0x238 */ UnkPaneMove* unk_0x238;
    /* 0x23C */ UnkPaneMove* unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x350 - 0x240];
    /* 0x350 */ s32 unk_0x350;
} UnkStruct_8040F3AC;

extern const f32 lbl_80543898; /* 0.0f */
extern const f32 lbl_805438A0;
extern const f32 lbl_805438C0;

/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);
