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
s32 fn_80240644(UnkPlayer* player); // leader of a player
u8 fn_80240670(UnkPlayer* player);
u8 fn_80240808(UnkPlayer* player); // has a leader
u8 fn_80247C0C(UnkPlayer* player);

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

/* Inlined copy of fn_8022F478 */
static inline u8 checkPlayer80240670(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 1;
    }
    return fn_80240670(lbl_8053AC90->unk_0x4[index]);
}

/* Inlined copy of fn_8022F514 */
static inline u8 hasLeader(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_80240808(lbl_8053AC90->unk_0x4[index]);
}

/* Inlined copy of fn_8022F3DC */
static inline s32 getLeader(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return -1;
    }
    if (!isPlayerActive(index)) {
        return -1;
    }
    return fn_80240644(lbl_8053AC90->unk_0x4[index]);
}

u8 fn_8023C830(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    if (checkPlayer80240670(index)) {
        return 0;
    }
    if (hasLeader(index)) {
        return fn_80247C0C(lbl_8053AC90->unk_0x4[getLeader(index)]);
    }
    return fn_80247C0C(lbl_8053AC90->unk_0x4[index]);
}
