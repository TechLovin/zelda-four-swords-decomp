// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma use_lmw_stmw on
#pragma exceptions on
#pragma cplusplus on
struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; /* by layer */

    u8 getUnk131DF(s32 layer) const { return unk_0x131DF[layer]; }
};

extern "C" {
extern void* lbl_8053AD30; /* global instance */

s32 fn_8022CAF8(s32 player); /* mode of a player */
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
bool fn_8022F514(s32 player);
s32 fn_80234004(s32 player);
UnkScene* fn_802D6A9C(void);
u32 fn_80309D6C(void* self, s32 port, u32 mask);
s32 fn_8030AAF4(s32 player);
}

class UnkPlayer {
public:
    s32 getIndex() const { return mIndex; }
    s32 getLeader() const { return mLeader; }
    s32 getLayer() const { return mLayer; }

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

    bool isInputEnabled() const {
        if (!isControllable()) {
            return false;
        }
        if ((getMode() == 4 && getTurn() != getOrder()) || !unk_0x11EA) {
            return false;
        }
        return true;
    }

    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0x3B4 - 0x8];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0xC80 - 0x3B8];
    /* 0x0C80 */ bool unk_0xC80;
    /* 0x0C81 */ u8 unk_0xC81[0xCA0 - 0xC81];
    /* 0x0CA0 */ bool unk_0xCA0;
    /* 0x0CA1 */ u8 unk_0xCA1[0xCE9 - 0xCA1];
    /* 0x0CE9 */ bool unk_0xCE9;
    /* 0x0CEA */ u8 unk_0xCEA[0xCEE - 0xCEA];
    /* 0x0CEE */ bool unk_0xCEE;
    /* 0x0CEF */ u8 unk_0xCEF[0xD60 - 0xCEF];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
    /* 0x0D64 */ u8 unk_0xD64[0x11EA - 0xD64];
    /* 0x11EA */ bool unk_0x11EA;
    /* 0x11EC */ s32 unk_0x11EC; /* player index */
    /* 0x11F0 */ u8 unk_0x11F0[0x120C - 0x11F0];
    /* 0x120C */ s32 mMode;
    /* 0x1210 */ u8 unk_0x1210[0x1215 - 0x1210];
    /* 0x1215 */ bool unk_0x1215;
    /* 0x1216 */ u8 unk_0x1216[0x1224 - 0x1216];
    /* 0x1224 */ s32 mTurn;
};

extern "C" bool fn_80245238(UnkPlayer* self) {
    if (!self->isInputEnabled()) {
        return false;
    }
    if (fn_80309D6C(lbl_8053AD30, fn_8030AAF4(self->unk_0x11EC), 0x100) != 0) {
        return true;
    }
    if (fn_80309D6C(lbl_8053AD30, fn_8030AAF4(self->unk_0x11EC), 0x20) != 0) {
        return true;
    }
    if (fn_802D6A9C()->getUnk131DF(self->getLayer()) &&
        fn_80309D6C(lbl_8053AD30, fn_8030AAF4(self->unk_0x11EC), 0x200) != 0) {
        return true;
    }
    return false;
}
#pragma cplusplus reset
