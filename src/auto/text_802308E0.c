// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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

u8 fn_8022E438(s32 index, s32 otherIndex);
u8 fn_8024E060(UnkPlayer* player);
u8 fn_8024DCD0(UnkPlayer* player);

u8 fn_802308E0(s32 index) {
    s32 i;
    s32 j;

    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (isPlayerActive(i) && fn_8022E438(index, i) && !fn_8024E060(lbl_8053AC90->unk_0x4[i])) {
            return 0;
        }
    }
    for (j = 0; j < 4; j++) {
        if (isPlayerActive(j) && fn_8022E438(index, j) && !fn_8024DCD0(lbl_8053AC90->unk_0x4[j])) {
            return 0;
        }
    }
    return 1;
}
