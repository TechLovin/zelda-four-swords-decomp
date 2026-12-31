// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
typedef struct UnkPlayer {
    u8 unk_0x0[0xCAC];
    bool unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    s32 unk_0x0;
    UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern "C" {
extern UnkPlayerManager* lbl_8053AC90;

s32 fn_80240644(UnkPlayer* player);  // leader of a player
bool fn_80240808(UnkPlayer* player); // has a leader
}

static inline bool isPlayerActive(s32 index) {
    if (!lbl_8053AC90) {
        return false;
    }
    if (index < 0) {
        return false;
    }
    if (index >= 4) {
        return false;
    }
    if (!lbl_8053AC90->unk_0x4[index]) {
        return false;
    }
    return lbl_8053AC90->unk_0x4[index]->unk_0xCAC;
}

// does the player have a leader
static inline bool hasLeader(s32 index) {
    if (!lbl_8053AC90) {
        return false;
    }
    if (!isPlayerActive(index)) {
        return false;
    }
    return fn_80240808(lbl_8053AC90->unk_0x4[index]);
}

// leader of a player, -1 if none
static inline s32 getLeader(s32 index) {
    if (!lbl_8053AC90) {
        return -1;
    }
    if (!isPlayerActive(index)) {
        return -1;
    }
    return fn_80240644(lbl_8053AC90->unk_0x4[index]);
}

// are two players the same, or in the same group (one leads the other, or they share a leader)
extern "C" bool fn_8022E438(s32 index, s32 otherIndex) {
    if (!lbl_8053AC90) {
        return false;
    }
    if (index < 0) {
        return false;
    }
    if (index >= 4) {
        return false;
    }
    if (otherIndex < 0) {
        return false;
    }
    if (otherIndex >= 4) {
        return false;
    }
    if (!isPlayerActive(index)) {
        return false;
    }
    if (!isPlayerActive(otherIndex)) {
        return false;
    }
    if (index == otherIndex) {
        return true;
    }
    if (hasLeader(index)) {
        if (otherIndex == getLeader(index)) {
            return true;
        }
        if (getLeader(index) == getLeader(otherIndex)) {
            return true;
        }
        return false;
    }
    if (hasLeader(otherIndex)) {
        return index == getLeader(otherIndex);
    }
    return false;
}
#pragma cplusplus reset
