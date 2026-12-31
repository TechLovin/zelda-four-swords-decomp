// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma use_lmw_stmw on
#pragma exceptions on
#pragma cplusplus on

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_8022CAF8(s32 player); /* mode of a player */
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
bool fn_8022F514(s32 player);
s32 fn_80234004(s32 player);
}

static inline bool isPlayerActive(s32 index) {
    u8 bit = 1 << index;
    return (lbl_8053AAF8->unk_0x82 & bit) != 0;
}

class UnkPlayer {
public:
    s32 getIndex() const { return mIndex; }
    s32 getLeader() const { return mLeader; }

    /* number of players in this player's group */
    s32 getGroupNum() const {
        s32 num = 0;
        s32 index = mIndex;
        for (s32 i = 0; i < 4; i++) {
            if (i == index) {
                num++;
            } else if (fn_8022F514(i)) {
                if (getLeader() >= 0) {
                    if (getLeader() == fn_8022F3DC(i)) {
                        num++;
                    }
                } else if (getIndex() == fn_8022F3DC(i)) {
                    num++;
                }
            } else if (i == getLeader()) {
                num++;
            }
        }
        return num;
    }

    s32 getMode() const {
        if (getGroupNum() <= 1) {
            return 5;
        }
        if (mLeader >= 0) {
            return fn_8022CAF8(mLeader);
        }
        return mMode;
    }

    s32 getTurn() const {
        if (mLeader >= 0) {
            return fn_80234004(mLeader);
        }
        return mTurn;
    }

    /* position of this player behind the leader, 0 for the leader */
    s32 getOrder() const {
        s32 leader = mLeader;
        if (leader < 0) {
            return 0;
        }
        s32 num = 0;
        s32 index = mIndex;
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
    /* 0x0D64 */ u8 unk_0xD64[0x120C - 0xD64];
    /* 0x120C */ s32 mMode;
    /* 0x1210 */ u8 unk_0x1210[0x1224 - 0x1210];
    /* 0x1224 */ s32 mTurn;
};

/* number of players in this player's group */
static inline s32 getGroupNum(const UnkPlayer* player) {
    s32 leader;
    s32 self;
    s32 index;
    s32 num;
    s32 i;

    num = 0;
    index = player->mIndex;
    for (i = 0; i < 4; i++) {
        if (i == index) {
            num++;
        } else if (fn_8022F514(i)) {
            leader = player->mLeader;
            if (leader >= 0) {
                if (leader == fn_8022F3DC(i)) {
                    num++;
                }
            } else {
                self = player->mIndex;
                if (self == fn_8022F3DC(i)) {
                    num++;
                }
            }
        } else if (i == player->mLeader) {
            num++;
        }
    }
    return num;
}

static inline s32 getMode(const UnkPlayer* player) {
    if (getGroupNum(player) <= 1) {
        return 5;
    }
    if (player->mLeader >= 0) {
        return fn_8022CAF8(player->mLeader);
    }
    return player->mMode;
}

static inline s32 getTurn(const UnkPlayer* player) {
    s32 turn;

    if (player->mLeader >= 0) {
        turn = fn_80234004(player->mLeader);
    } else {
        turn = player->mTurn;
    }
    return turn;
}

static inline s32 getIndex(const UnkPlayer* player) {
    return player->mIndex;
}

/* position of this player behind the leader, 0 for the leader */
static inline s32 getOrder(const UnkPlayer* player) {
    s32 num;
    s32 i;
    s32 leader;
    s32 index;

    if (player->mLeader < 0) {
        return 0;
    }
    leader = player->mLeader;
    num = 0;
    index = player->mIndex;
    for (i = 0; i < index; i++) {
        if (leader == fn_8022F3DC(i)) {
            num++;
        }
    }
    return num + 1;
}

static inline bool isOutOfTurn(const UnkPlayer* player) {
    return getTurn(player) != getOrder(player);
}

extern "C" bool fn_80240670(UnkPlayer* self) {
    if (!isPlayerActive(self->mIndex) && self->mLeader < 0) {
        return true;
    }
    if (getMode(self) == 4) {
        return getTurn(self) != getOrder(self);
    }
    return self->mLeader >= 0;
}
