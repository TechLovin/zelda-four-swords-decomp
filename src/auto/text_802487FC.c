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
    /* 0x0D64 */ u8 unk_0xD64[0x120C - 0xD64];
    /* 0x120C */ s32 mMode;
} UnkPlayer;

s32 fn_8022CAF8(s32 index); /* mode of a player */
s32 fn_8022F3DC(s32 index); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 index);  /* whether a player follows another */

/* Number of players in this player's group, itself included (same body as fn_80248970). */
static inline s32 getGroupNum(UnkPlayer* player) {
    s32 leader;
    s32 self;
    s32 count;
    s32 i;
    s32 index;

    index = player->mIndex;
    count = 0;
    for (i = 0; i < 4; i++) {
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

/* Mode of the player's group, 5 when the player is alone (same body as fn_802486A0). */
static inline s32 getMode(UnkPlayer* player) {
    if (getGroupNum(player) <= 1) {
        return 5;
    }
    if (player->mLeader >= 0) {
        return fn_8022CAF8(player->mLeader);
    }
    return player->mMode;
}

/* Number of players in the group, 1 in mode 4. */
s32 fn_802487FC(UnkPlayer* player) {
    s32 leader;
    s32 self;
    s32 count;
    s32 i;
    s32 index;

    if (getMode(player) == 4) {
        return 1;
    }

    index = player->mIndex;
    count = 0;
    for (i = 0; i < 4; i++) {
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
