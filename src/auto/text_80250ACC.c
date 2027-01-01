// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma use_lmw_stmw on
#pragma exceptions on
#pragma cplusplus on

extern "C" {
s32 fn_8022CAF8(s32 player); /* mode of a player */
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
bool fn_8022F514(s32 player);
s32 fn_80234004(s32 player);
}

struct UnkBF0 {
    /* 0x00 */ u8 unk_0x0[0xA0];
    /* 0xA0 */ s32 unk_0xA0;
};

class UnkPlayer {
public:
    s32 getIndex() const { return mIndex; }
    s32 getLeader() const { return mLeader; }

    /* number of players in this player's group */
    s32 getGroupNum() const {
        s32 num = 0;
        for (s32 i = 0; i < 4; i++) {
            if (i == getIndex()) {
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
        if (getLeader() < 0) {
            return 0;
        }
        s32 num = 0;
        for (s32 i = 0; i < getIndex(); i++) {
            if (getLeader() == fn_8022F3DC(i)) {
                num++;
            }
        }
        return num + 1;
    }

    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0xBF0 - 0x8];
    /* 0x0BF0 */ UnkBF0* unk_0xBF0;
    /* 0x0BF4 */ u8 unk_0xBF4[0xD60 - 0xBF4];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
    /* 0x0D64 */ u8 unk_0xD64[0x120C - 0xD64];
    /* 0x120C */ s32 mMode;
    /* 0x1210 */ u8 unk_0x1210[0x1224 - 0x1210];
    /* 0x1224 */ s32 mTurn;
};

extern "C" BOOL fn_80250ACC(UnkPlayer* self) {
    if (self->getMode() == 4 && self->getTurn() != self->getOrder()) {
        return FALSE;
    }
    if (self->getMode() == 5 && self->mLeader >= 0) {
        return FALSE;
    }
    if (self->mLeader >= 0) {
        if (self->unk_0xBF0->unk_0xA0 >= 0x12) {
            return TRUE;
        }
    } else if (self->unk_0xBF0->unk_0xA0 >= 0x14) {
        return TRUE;
    }
    return FALSE;
}
