/* Functions from 0x8023B520 to 0x8023B630, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    u8 unk_0x0[0xB9B];
    u8 unk_0xB9B;
    u8 unk_0xB9C[0xCAC - 0xB9C];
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

s32 fn_8023B520(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    if (lbl_8053AC90->unk_0x4[index]->unk_0xB9B) {
        return 0x10;
    }
    return 8;
}

s32 fn_8023B5B4(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return isPlayerActive(index) ? 4 : 0;
}

