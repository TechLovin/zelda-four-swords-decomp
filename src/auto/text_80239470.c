// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkPlayer {
    u8 unk_0x0[0xCAC];
    u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    s32 unk_0x0;
    UnkPlayer* unk_0x4[4];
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

u8 fn_802728AC(UnkPlayer* player, f32* rect, s32 arg2, s32 arg3);

s32 fn_80239470(f32* rect, s32 arg1, s32 arg2) {
    s32 result;
    s32 i;

    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    result = -1;
    for (i = 0; i < 4; i++) {
        if (isPlayerActive(i) && fn_802728AC(lbl_8053AC90->unk_0x4[i], rect, arg1, arg2) && result < 0) {
            result = i;
        }
    }
    return result;
}
