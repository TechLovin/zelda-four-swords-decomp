// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xCAC];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
    /* 0x14 */ u8 unk_0x14[0x5D];
    /* 0x71 */ u8 unk_0x71;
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

void fn_8024D98C(UnkPlayer* player);
void fn_80248DD8(UnkPlayer* player);

void fn_8022B064(void) {
    s32 i;

    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x71 = 1;
        for (i = 0; i < 4; i++) {
            if (isPlayerActive(i)) {
                fn_8024D98C(lbl_8053AC90->unk_0x4[i]);
                fn_80248DD8(lbl_8053AC90->unk_0x4[i]);
            }
        }
    }
}
