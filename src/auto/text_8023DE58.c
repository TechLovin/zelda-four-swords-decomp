/* Functions from 0x8023DE58 to 0x8023DEDC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x3B4];
    /* 0x3B4 */ s32 unk_0x3B4; // layer
    /* 0x3B8 */ u8 unk_0x3B8[0x8F4];
    /* 0xCAC */ u8 unk_0xCAC;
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

s32 fn_8023DE58(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return isPlayerActive(index) ? lbl_8053AC90->unk_0x4[index]->unk_0x3B4 : 0;
}
