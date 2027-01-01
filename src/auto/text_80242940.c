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
s32 fn_8028FC2C(UnkPlayer* player);
void fn_803037D4(s32 index, u32 value);
u8 fn_8030381C(s32 index);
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

    bool isState4AOr4B() const { return mState == 0x4A || mState == 0x4B; }

    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0x3B4 - 0x8];
    /* 0x03B4 */ s32 unk_0x3B4;
    /* 0x03B8 */ u8 unk_0x3B8[0x454 - 0x3B8];
    /* 0x0454 */ bool unk_0x454;
    /* 0x0455 */ u8 unk_0x455[0xBE4 - 0x455];
    /* 0x0BE4 */ s32 unk_0xBE4; /* frames left */
    /* 0x0BE8 */ bool unk_0xBE8;
    /* 0x0BE9 */ u8 unk_0xBE9[0xD60 - 0xBE9];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
    /* 0x0D64 */ u8 unk_0xD64[0x120C - 0xD64];
    /* 0x120C */ s32 mMode;
    /* 0x1210 */ u8 unk_0x1210[0x1224 - 0x1210];
    /* 0x1224 */ s32 mTurn;
    /* 0x1228 */ u8 unk_0x1228[0x1240 - 0x1228];
    /* 0x1240 */ s32 mState;
};

extern "C" void fn_80242940(UnkPlayer* self) {
    if (!self->unk_0x454 && self->isState4AOr4B()) {
        if (self->unk_0xBE4 > 0) {
            self->unk_0xBE4--;
            if (!self->isInactive() && self->unk_0xBE4 > 0 && self->unk_0xBE4 % 60 == 0 &&
                fn_8030381C(self->mIndex)) {
                fn_803037D4(self->mIndex, 2);
            }
        }
        if (self->unk_0xBE8 && self->unk_0xBE4 <= 0 && self->unk_0x3B4 >= 8) {
            fn_8028FC2C(self);
        }
        if (self->unk_0x3B4 < 8 && self->unk_0xBE4 > 0) {
            self->unk_0xBE4 = 0;
        }
    }
}
