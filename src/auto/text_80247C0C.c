// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class UnkPlayer;

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_8022AD88(void);
bool fn_8022ADFC(void);
bool fn_8022AF5C(void);
s32 fn_8022CAF8(s32 player); /* mode of a player */
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
bool fn_8022F514(s32 player);
void fn_80248004(UnkPlayer* player, s32 mode, u8 arg2);
bool fn_80251BFC(UnkPlayer* player, s32 state); /* can the player enter the state (inferred) */
bool fn_80247C0C(UnkPlayer* self);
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

    void resetTimer() {
        if (lbl_8053AAF8->unk_0x7F) {
            mTimer = 720;
        } else {
            mTimer = 360;
        }
    }

    void requestState(s32 state) {
        if (fn_80251BFC(this, state)) {
            mNextState = state;
            unk_0x124C = 1;
            unk_0x124D = 1;
            if (mLeader < 0 && unk_0xCFE == 1 && mNextState != 0) {
                unk_0xCFE = 0;
            }
        }
    }

    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0x48C - 0x8];
    /* 0x048C */ s32 mTimer;
    /* 0x0490 */ u8 unk_0x490;
    /* 0x0491 */ u8 unk_0x491[0xBC0 - 0x491];
    /* 0x0BC0 */ s32 unk_0xBC0;
    /* 0x0BC4 */ u8 unk_0xBC4[0xCFE - 0xBC4];
    /* 0x0CFE */ u8 unk_0xCFE;
    /* 0x0CFF */ u8 unk_0xCFF[0xD60 - 0xCFF];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
    /* 0x0D64 */ u8 unk_0xD64[0x120C - 0xD64];
    /* 0x120C */ s32 mMode;
    /* 0x1210 */ u8 unk_0x1210[0x1240 - 0x1210];
    /* 0x1240 */ s32 mState;
    /* 0x1244 */ s32 mNextState;
    /* 0x1248 */ u8 unk_0x1248[0x124C - 0x1248];
    /* 0x124C */ u8 unk_0x124C;
    /* 0x124D */ u8 unk_0x124D;
};

bool fn_80247C0C(UnkPlayer* self) {
    if (fn_8022AF5C()) {
        self->unk_0xBC0 = 60;
        return true;
    }
    if (fn_8022ADFC()) {
        return false;
    }
    if (self->mState == 0xB) {
        self->resetTimer();
        self->unk_0xBC0 = 60;
        return true;
    }
    if (!fn_80251BFC(self, 0xB)) {
        return false;
    }
    if (self->getMode() == 4) {
        fn_80248004(self, 5, 1);
    }
    if (self->getMode() == 4) {
        return false;
    }
    if (self->mTimer == 0) {
        self->unk_0x490 = 1;
    }
    self->resetTimer();
    if (self->mLeader < 0) {
        self->requestState(0xB);
        if (self->unk_0x490 == 1) {
            fn_8022AD88();
        }
    }
    return true;
}
