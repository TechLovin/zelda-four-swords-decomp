// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x3DC];
    /* 0x3DC */ s32 unk_0x3DC; // direction
    /* 0x3E0 */ u8 unk_0x3E0[0xCAC - 0x3E0];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    s32 unk_0x0;
    UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;

s32 fn_8024FF6C(UnkPlayer* player);
u8 fn_8024FFC8(UnkPlayer* player, s32 arg1);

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

/* fn_8022D7F8 */
static inline s32 getPlayerUnkDA4(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_8024FF6C(lbl_8053AC90->unk_0x4[index]);
}

/* fn_80238A68: number of players with this value, 0 if their directions differ */
static inline s32 countPlayersSameDirection(s32 arg0) {
    s32 direction = -1;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (isPlayerActive(i) && arg0 == getPlayerUnkDA4(i)) {
            if (direction != -1 && direction != lbl_8053AC90->unk_0x4[i]->unk_0x3DC) {
                return 0;
            }
            count++;
            direction = lbl_8053AC90->unk_0x4[i]->unk_0x3DC;
        }
    }
    return count;
}

s32 fn_8023885C(s32 arg0) {
    s32 i;

    if (countPlayersSameDirection(arg0) <= 0) {
        return -1;
    }
    for (i = 0; i < 4; i++) {
        if (isPlayerActive(i) && fn_8024FFC8(lbl_8053AC90->unk_0x4[i], arg0)) {
            return lbl_8053AC90->unk_0x4[i]->unk_0x3DC;
        }
    }
    return -1;
}
