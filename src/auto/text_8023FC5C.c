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

class UnkPlayer {
public:
    bool isControllable() const {
        if (!unk_0xC80) {
            return false;
        }
        if (unk_0xCEE) {
            return false;
        }
        if (unk_0x1215) {
            return false;
        }
        if (!unk_0xCA0) {
            return false;
        }
        if (!unk_0xCE9) {
            return false;
        }
        return true;
    }

    /* number of players in this player's group */
    s32 getGroupNum() const {
        s32 leader;
        s32 self;
        s32 index;
        s32 num;
        s32 i;

        num = 0;
        index = mIndex;
        for (i = 0; i < 4; i++) {
            if (i == index) {
                num++;
            } else if (fn_8022F514(i)) {
                leader = mLeader;
                if (leader >= 0) {
                    if (leader == fn_8022F3DC(i)) {
                        num++;
                    }
                } else {
                    self = mIndex;
                    if (self == fn_8022F3DC(i)) {
                        num++;
                    }
                }
            } else if (i == mLeader) {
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
        s32 num;
        s32 i;
        s32 leader;
        s32 index;

        if (mLeader < 0) {
            return 0;
        }
        leader = mLeader;
        num = 0;
        index = mIndex;
        for (i = 0; i < index; i++) {
            if (leader == fn_8022F3DC(i)) {
                num++;
            }
        }
        return num + 1;
    }

    /* the player can't act: not its turn, or it only follows its leader */
    bool isInactive() {
        u8 bit = 1 << mIndex;

        if (!(lbl_8053AAF8->unk_0x82 & bit) && mLeader < 0) {
            return true;
        }
        if (getMode() == 4) {
            return getTurn() != getOrder();
        }
        return mLeader >= 0;
    }

    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0x454 - 0x8];
    /* 0x0454 */ bool unk_0x454;
    /* 0x0455 */ u8 unk_0x455[0xC80 - 0x455];
    /* 0x0C80 */ bool unk_0xC80;
    /* 0x0C81 */ u8 unk_0xC81[0xCA0 - 0xC81];
    /* 0x0CA0 */ u8 unk_0xCA0;
    /* 0x0CA1 */ u8 unk_0xCA1[0xCE9 - 0xCA1];
    /* 0x0CE9 */ bool unk_0xCE9;
    /* 0x0CEA */ u8 unk_0xCEA[0xCEE - 0xCEA];
    /* 0x0CEE */ bool unk_0xCEE;
    /* 0x0CEF */ u8 unk_0xCEF[0xCFE - 0xCEF];
    /* 0x0CFE */ u8 unk_0xCFE;
    /* 0x0CFF */ u8 unk_0xCFF[0xD60 - 0xCFF];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
    /* 0x0D64 */ u8 unk_0xD64[0x120C - 0xD64];
    /* 0x120C */ s32 mMode;
    /* 0x1210 */ u8 unk_0x1210[0x1215 - 0x1210];
    /* 0x1215 */ bool unk_0x1215;
    /* 0x1216 */ u8 unk_0x1216[0x1224 - 0x1216];
    /* 0x1224 */ s32 mTurn;
};

static inline bool isControllable(const UnkPlayer* player) {
    if (!player->unk_0xC80) {
        return false;
    }
    if (player->unk_0xCEE) {
        return false;
    }
    if (player->unk_0x1215) {
        return false;
    }
    if (!player->unk_0xCA0) {
        return false;
    }
    if (!player->unk_0xCE9) {
        return false;
    }
    return true;
}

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
    if (player->mLeader >= 0) {
        return fn_80234004(player->mLeader);
    }
    return player->mTurn;
}

/* number of players before index that follow leader */
static inline s32 getFollowerNum(s32 leader, s32 index) {
    s32 num = 0;
    s32 i;

    for (i = 0; i < index; i++) {
        if (leader == fn_8022F3DC(i)) {
            num++;
        }
    }
    return num;
}

/* position of this player behind the leader, 0 for the leader */
static inline s32 getOrder(const UnkPlayer* player) {
    if (player->mLeader < 0) {
        return 0;
    }
    return getFollowerNum(player->mLeader, player->mIndex) + 1;
}

/* the player can't act: not its turn, or it only follows its leader */
static inline bool isInactive(UnkPlayer* player) {
    u8 bit = 1 << player->mIndex;

    if (!(lbl_8053AAF8->unk_0x82 & bit) && player->mLeader < 0) {
        return true;
    }
    if (getMode(player) == 4) {
        return getTurn(player) != getOrder(player);
    }
    return player->mLeader >= 0;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" u8 fn_8023FC5C(UnkPlayer* self) {
    if (isControllable(self)) {
        if (getMode(self) == 4 && isInactive(self) && self->unk_0xCFE == 0 && !self->unk_0x454) {
            return self->unk_0xCA0 / 2u;
        }
        return self->unk_0xCA0;
    }
    return 0;
}
#pragma cplusplus reset
