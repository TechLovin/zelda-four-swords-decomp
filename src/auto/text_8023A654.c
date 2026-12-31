/* Functions from 0x8023A654 to 0x8023A6CC, found by decomp-toolkit. */
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    u8 unk_0x0[0xB9F];
    u8 unk_0xB9F;
    u8 unk_0xBA0[0xCAC - 0xBA0];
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

void fn_8023A654(s32 index) {
    if (lbl_8053AC90 != NULL && isPlayerActive(index)) {
        lbl_8053AC90->unk_0x4[index]->unk_0xB9F = 1;
    }
}
