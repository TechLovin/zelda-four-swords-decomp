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

// The arguments are passed on to fn_80274238: rect points to four floats, arg3 to two floats.
u8 fn_80273C30(UnkPlayer* player, f32* rect, s32 layer, f32* arg3, s32 arg4);

s32 fn_8023BA68(f32* rect, s32 layer, f32* arg2, s32 arg3) {
    s32 i;

    if (lbl_8053AC90 == NULL) {
        return -1;
    }
    for (i = 0; i < 4; i++) {
        if (isPlayerActive(i) && fn_80273C30(lbl_8053AC90->unk_0x4[i], rect, layer, arg2, arg3)) {
            return i;
        }
    }
    return -1;
}
