// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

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
u8 fn_80240808(UnkPlayer* player);  // has a leader
s32 fn_80247B9C(UnkPlayer* player);

inline u8 fn_8023F984(UnkPlayer* player) {
    return player->unk_0xCAC;
}

// is the player active
inline u8 fn_8023F264(s32 index) {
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
    return fn_8023F984(lbl_8053AC90->unk_0x4[index]);
}

// does the player have a leader
inline u8 fn_8022F514(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!fn_8023F264(index)) {
        return 0;
    }
    return fn_80240808(lbl_8053AC90->unk_0x4[index]);
}

// leader of a player, -1 if none
inline s32 fn_8022F3DC(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return -1;
    }
    if (!fn_8023F264(index)) {
        return -1;
    }
    return fn_80240644(lbl_8053AC90->unk_0x4[index]);
}

#pragma exceptions on
s32 fn_8023BEA8(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!fn_8023F264(index)) {
        return 0;
    }
    if (fn_8022F514(index)) {
        return fn_8023BEA8(fn_8022F3DC(index));
    }
    return fn_80247B9C(lbl_8053AC90->unk_0x4[index]);
}
#pragma exceptions reset
