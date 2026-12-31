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
u8 fn_8022E438(s32 index, s32 otherIndex);
u8 fn_8025F484(UnkPlayer* player);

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

u8 fn_8023EAC4(s32 index) {
    s32 i;

    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (isPlayerActive(i) && fn_8022E438(index, i) && fn_8025F484(lbl_8053AC90->unk_0x4[i])) {
            return 1;
        }
    }
    return 0;
}
