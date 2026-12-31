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

void fn_8024FFB4(UnkPlayer* player, s32 arg1);
u8 fn_80250030(UnkPlayer* player, s32 arg1);

void fn_80238E08(s32 arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (isPlayerActive(i) && fn_80250030(lbl_8053AC90->unk_0x4[i], arg0)) {
            fn_8024FFB4(lbl_8053AC90->unk_0x4[i], arg0);
        }
    }
}
