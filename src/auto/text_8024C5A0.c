// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma use_lmw_stmw on
#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct UnkActor {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ Vec3f mPos;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_8022CAF8(s32 player); /* mode of a player */
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
bool fn_8022F514(s32 player);
s32 fn_80234004(s32 player);
}

/* Same class as in text_8024C828.c */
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

    /* fn_8024C828, inlined here */
    bool isTarget(s32 id) const {
        if (isInactive()) {
            return false;
        }
        if (unk_0x1216 == 1) {
            return false;
        }
        if (unk_0xD4C == 1) {
            return false;
        }
        if (unk_0xD44 != id) {
            return false;
        }
        return true;
    }

    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0xD44 - 0x3B8];
    /* 0x0D44 */ s32 unk_0xD44; /* actor id */
    /* 0x0D48 */ u8 unk_0xD48[0xD4C - 0xD48];
    /* 0x0D4C */ u8 unk_0xD4C;
    /* 0x0D4D */ u8 unk_0xD4D[0xD60 - 0xD4D];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
    /* 0x0D64 */ u8 unk_0xD64[0x120C - 0xD64];
    /* 0x120C */ s32 mMode;
    /* 0x1210 */ u8 unk_0x1210[0x1216 - 0x1210];
    /* 0x1216 */ u8 unk_0x1216;
    /* 0x1217 */ u8 unk_0x1217[0x1224 - 0x1217];
    /* 0x1224 */ s32 mTurn;
};

extern "C" bool fn_8024C5A0(UnkPlayer* self, s32 id) {
    if (!self->isTarget(id)) {
        return false;
    }

    self->unk_0xD4C = 1;
    UnkActor* actor = (UnkActor*)fn_801F666C(fn_801F856C(), id);
    if (actor == 0 || actor->mPos.x < self->mPos.x) {
        fn_801F9484(fn_801F856C(), 'PEFF', self->mLayer, &self->mPos, (self->mIndex & 3) | 0x18, -1, -1);
    } else {
        fn_801F9484(fn_801F856C(), 'PEFF', self->mLayer, &self->mPos, (self->mIndex & 3) | 0x1C, -1, -1);
    }
    return true;
}
