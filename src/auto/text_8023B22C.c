/* Functions from 0x8023B22C to 0x8023B484, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xB00];
    /* 0xB00 */ s32 unk_0xB00[3]; /* actor ids, indexed by unk_0xB7C */
    /* 0xB0C */ s32 unk_0xB0C[3]; /* actor ids, indexed by unk_0xB80 */
    /* 0xB18 */ s32 unk_0xB18;
    /* 0xB1C */ u8 unk_0xB1C[0xB78 - 0xB1C];
    /* 0xB78 */ u8 unk_0xB78;
    /* 0xB7C */ s32 unk_0xB7C;
    /* 0xB80 */ s32 unk_0xB80;
    /* 0xB84 */ u8 unk_0xB84[0xCAC - 0xB84];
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

s32 fn_8023B22C(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return -1;
    }
    if (isPlayerActive(index)) {
        return lbl_8053AC90->unk_0x4[index]->unk_0xB18;
    }
    return -1;
}

s32 fn_8023B2B0(s32 index) {
    UnkPlayer* player;

    if (lbl_8053AC90 == NULL) {
        return -1;
    }
    if (!isPlayerActive(index)) {
        return -1;
    }
    player = lbl_8053AC90->unk_0x4[index];
    if (player->unk_0xB7C < 0 || player->unk_0xB7C >= 3) {
        return -1;
    }
    return player->unk_0xB00[player->unk_0xB7C];
}

s32 fn_8023B358(s32 index) {
    UnkPlayer* player;

    if (lbl_8053AC90 == NULL) {
        return -1;
    }
    if (!isPlayerActive(index)) {
        return -1;
    }
    player = lbl_8053AC90->unk_0x4[index];
    if (player->unk_0xB80 < 0 || player->unk_0xB80 >= 3) {
        return -1;
    }
    return player->unk_0xB0C[player->unk_0xB80];
}

u8 fn_8023B400(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (isPlayerActive(index)) {
        return lbl_8053AC90->unk_0x4[index]->unk_0xB78;
    }
    return 0;
}

