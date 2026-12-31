// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkPlayer UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;

void fn_8024CD20(UnkPlayer* player, UnkRect* rect, s32 arg2, s32 arg3, u8 arg4, u8 arg5);

void fn_8022FF8C(s32 index, UnkRect* rect, s32 arg2, s32 arg3, u8 arg4, u8 arg5) {
    if (lbl_8053AC90 != NULL) {
        fn_8024CD20(lbl_8053AC90->unk_0x4[index], rect, arg2, arg3, arg4, arg5);
    }
}
