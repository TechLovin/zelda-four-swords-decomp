/* Functions from 0x80230B70 to 0x80230C6C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    u8 unk_0x0[0x3DC];
    s32 unk_0x3DC;
    u8 unk_0x3E0[0x8];
    s32 unk_0x3E8;
    u8 unk_0x3EC[0x8C0];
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

s32 fn_80230B70(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 2;
    }
    if (!isPlayerActive(index)) {
        return 2;
    }
    return lbl_8053AC90->unk_0x4[index]->unk_0x3E8;
}

void fn_80230BF4(s32 index, s32 value) {
    if (lbl_8053AC90 != NULL && isPlayerActive(index)) {
        UnkPlayer* player = lbl_8053AC90->unk_0x4[index];
        player->unk_0x3E8 = value;
        player->unk_0x3DC = value;
    }
}

