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

class UnkPlayer;

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_8022CAF8(s32 player); /* mode of a player */
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
bool fn_8022F514(s32 player);
s32 fn_80234004(s32 player);
bool fn_80251BFC(UnkPlayer* player, s32 state);
bool fn_8025F448(UnkPlayer* player);
}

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
        if (mLeader < 0) {
            return 0;
        }
        s32 num = 0;
        for (s32 i = 0; i < mIndex; i++) {
            if (getLeader() == fn_8022F3DC(i)) {
                num++;
            }
        }
        return num + 1;
    }

    /* the player can't act: not its turn, or it only follows its leader */
    bool isInactive() const {
        if (!(lbl_8053AAF8->unk_0x82 & (u8)(1 << mIndex)) && mLeader < 0) {
            return true;
        }
        if (getMode() == 4) {
            return getTurn() != getOrder();
        }
        return mLeader >= 0;
    }

    bool setNextState(s32 state) {
        if (!fn_80251BFC(this, state)) {
            return false;
        }
        mNextState = state;
        unk_0x124C = 1;
        unk_0x124D = 1;
        if (mLeader < 0 && unk_0xCFE == 1 && mNextState != 0) {
            unk_0xCFE = 0;
        }
        return true;
    }

    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0xCFE - 0x8];
    /* 0x0CFE */ u8 unk_0xCFE;
    /* 0x0CFF */ u8 unk_0xCFF[0xD60 - 0xCFF];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
    /* 0x0D64 */ u8 unk_0xD64[0xD8C - 0xD64];
    /* 0x0D8C */ s32 unk_0xD8C;
    /* 0x0D90 */ u8 unk_0xD90[0x120C - 0xD90];
    /* 0x120C */ s32 mMode;
    /* 0x1210 */ u8 unk_0x1210[0x1224 - 0x1210];
    /* 0x1224 */ s32 mTurn;
    /* 0x1228 */ u8 unk_0x1228[0x1244 - 0x1228];
    /* 0x1244 */ s32 mNextState;
    /* 0x1248 */ s32 unk_0x1248;
    /* 0x124C */ u8 unk_0x124C;
    /* 0x124D */ u8 unk_0x124D;
};

extern "C" s32 fn_80242704(UnkPlayer* self, s32 arg1) {
    if (self->isInactive()) {
        return FALSE;
    }
    if (fn_8025F448(self)) {
        return FALSE;
    }
    if (self->setNextState(0x4C)) {
        self->unk_0xD8C = arg1;
        return TRUE;
    }
    return FALSE;
}
