// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xCAC];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;

static inline u8 isPlayerActive(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= 4) {
        return 0;
    }
    if (lbl_8053AC90->unk_0x4[index] == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x4[index]->unk_0xCAC;
}

void fn_8024CD20(UnkPlayer* player, UnkRect* rect, s32 arg2, s32 arg3, u8 arg4, u8 arg5);

void fn_8022FEB8(UnkRect* rect, s32 arg1, s32 arg2, u8 arg3, u8 arg4) {
    s32 i;

    if (lbl_8053AC90 != NULL) {
        for (i = 0; i < 4; i++) {
            if (isPlayerActive(i)) {
                fn_8024CD20(lbl_8053AC90->unk_0x4[i], rect, arg1, arg2, arg3, arg4);
            }
        }
    }
}
