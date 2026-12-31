// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0xD60 - 0x8];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
} UnkPlayer;

s32 fn_8022F3DC(s32 index); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 index);  /* whether a player follows another */

static inline s32 UnkPlayer_getIndex(const UnkPlayer* player) {
    return player->mIndex;
}

#pragma cplusplus on
/* Number of players in this player's group, itself included. */
extern "C" s32 fn_80248970(UnkPlayer* player) {
    s32 index = player->mIndex;
    s32 leader;
    s32 self;
    s32 count = 0;

    for (s32 i = 0; i < 4; i++) {
        if (i == index) {
            count++;
        } else if (fn_8022F514(i)) {
            leader = player->mLeader;
            if (leader >= 0) {
                if (leader == fn_8022F3DC(i)) {
                    count++;
                }
            } else {
                self = player->mIndex;
                if (self == fn_8022F3DC(i)) {
                    count++;
                }
            }
        } else if (i == player->mLeader) {
            count++;
        }
    }
    return count;
}
#pragma cplusplus reset
