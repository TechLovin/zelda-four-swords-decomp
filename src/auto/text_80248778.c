// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
extern "C" s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */

class UnkPlayer {
public:
    s32 getIndex() const { return mIndex; }
    s32 getLeader() const { return mLeader; }

    /* position of this player behind the leader, 0 for the leader */
    s32 getOrder() const {
        s32 leader = getLeader();
        if (leader < 0) {
            return 0;
        }
        s32 index = getIndex();
        s32 num = 0;
        for (s32 i = 0; i < index; i++) {
            if (leader == fn_8022F3DC(i)) {
                num++;
            }
        }
        return num + 1;
    }

    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0xD60 - 0x8];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
};

extern "C" s32 fn_80248778(UnkPlayer* player) {
    return player->getOrder();
}
#pragma cplusplus reset
