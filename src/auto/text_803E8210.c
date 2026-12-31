// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPaneMove UnkPaneMove;

typedef struct UnkStruct_803E8210 {
    /* 0x000 */ u8 unk_0x0[0x64];
    /* 0x064 */ UnkPaneMove* unk_0x64;
    /* 0x068 */ UnkPaneMove* unk_0x68[4];
    /* 0x078 */ UnkPaneMove* unk_0x78;
    /* 0x07C */ u8 unk_0x7C[0x1BC - 0x7C];
    /* 0x1BC */ s32 unk_0x1BC;
    /* 0x1C0 */ u8 unk_0x1C0[0x1D4 - 0x1C0];
    /* 0x1D4 */ s32 mState;
    /* 0x1D8 */ s32 mPrevState;
    /* 0x1DC */ u8 unk_0x1DC[0x260 - 0x1DC];
    /* 0x260 */ s16 mTimer;
} UnkStruct_803E8210;

extern const f32 lbl_80543664;
extern const f32 lbl_8054368C;
extern const f32 lbl_80543690;

/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);

