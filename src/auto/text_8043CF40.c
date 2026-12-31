// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPaneMove UnkPaneMove;

typedef struct UnkBounds_8043CF40 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ f32 unk_0xC;
} UnkBounds_8043CF40;

typedef struct UnkStruct_8043CF40 {
    /* 0x000 */ u8 unk_0x0[0x40];
    /* 0x040 */ UnkPaneMove* mPanes[12];
    /* 0x070 */ u8 unk_0x70[0x94];
    /* 0x104 */ s16 unk_0x104;
    /* 0x106 */ u8 unk_0x106[0x5];
    /* 0x10B */ u8 unk_0x10B;
    /* 0x10C */ u8 unk_0x10C;
} UnkStruct_8043CF40;

extern const f32 lbl_80543C88; /* 0.0f */
extern const f32 lbl_80543CC4; /* 100.0f */
extern const f32 lbl_80543CC8;

/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);
