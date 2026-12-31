// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0xD60 - 0x8];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
} UnkPlayer;

s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */

/* position of this player behind the leader, 0 for the leader */
s32 fn_80248778(UnkPlayer* player) {
    s32 index;
    s32 leader = player->mLeader;
    s32 num;
    s32 i;

    if (leader < 0) {
        return 0;
    }
    index = player->mIndex;
    num = 0;
    for (i = 0; i < index; i++) {
        if (leader == fn_8022F3DC(i)) {
            num++;
        }
    }
    return num + 1;
}
