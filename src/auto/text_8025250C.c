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

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
};

class UnkPlayer;

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80540070;

s32 fn_8022CAF8(s32 player);  /* mode of a player */
s32 fn_8022EA0C(s32 player);  /* the player whose turn it is in this player's group */
s32 fn_8022F3DC(s32 player);  /* leader of a player, -1 if none */
bool fn_8022F514(s32 player);
bool fn_80233EDC(s32 player); /* fn_80240B84 of a player */
s32 fn_80234004(s32 player);
bool fn_8025F448(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);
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

    /* same test as fn_80240B84 */
    bool isState1B() const {
        if (isInactive()) {
            return fn_80233EDC(fn_8022EA0C(mIndex));
        }
        return unk_0x1240 == 0x1B || unk_0x1244 == 0x1B;
    }

    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ f32 mPosX;
    /* 0x000C */ f32 mPosY;
    /* 0x0010 */ u8 unk_0x10[0x3B0 - 0x10];
    /* 0x03B0 */ s32 unk_0x3B0;
    /* 0x03B4 */ s32 unk_0x3B4;
    /* 0x03B8 */ u8 unk_0x3B8[0x454 - 0x3B8];
    /* 0x0454 */ bool unk_0x454;
    /* 0x0455 */ u8 unk_0x455[0xD60 - 0x455];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
    /* 0x0D64 */ u8 unk_0xD64[0x120C - 0xD64];
    /* 0x120C */ s32 mMode;
    /* 0x1210 */ u8 unk_0x1210[0x1224 - 0x1210];
    /* 0x1224 */ s32 mTurn;
    /* 0x1228 */ u8 unk_0x1228[0x1240 - 0x1228];
    /* 0x1240 */ s32 unk_0x1240;
    /* 0x1244 */ s32 unk_0x1244;
};

extern "C" void fn_8025250C(UnkPlayer* self) {
    if (!self->unk_0x454 && !fn_8025F448(self) && !self->isState1B() && self->unk_0x3B0 <= 0 && self->unk_0x3B4 < 8) {
        UnkBox box = fn_802D6A9C()->unk_0xCC;

        if (self->mPosX <= lbl_80540070 + box.left) {
            self->mPosX = lbl_80540070 + box.left;
        } else if (self->mPosX >= box.right - lbl_80540070) {
            self->mPosX = box.right - lbl_80540070;
        } else if (self->mPosY <= lbl_80540070 + box.top) {
            self->mPosY = lbl_80540070 + box.top;
        } else if (self->mPosY >= box.bottom - lbl_80540070) {
            self->mPosY = box.bottom - lbl_80540070;
        }
    }
}
