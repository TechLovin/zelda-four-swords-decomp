// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma use_lmw_stmw on
#pragma exceptions on
#pragma cplusplus on

#define TRAIL_LENGTH 49

struct Vec3f {
    void set(const Vec3f& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkDirection {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
};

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
extern const f32 lbl_80540034; // 0.0f
extern const f32 lbl_80540088; // 56.0f

s32 fn_8022CAF8(s32 player); /* mode of a player */
s32 fn_8022EA0C(s32 player); /* the player whose turn it is in this player's group */
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
bool fn_8022F514(s32 player);
s32 fn_80234004(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_80248004(UnkPlayer* player, s32 mode, u8 arg2);
void fn_8024B2E0(UnkPlayer* player);
bool fn_80251BFC(UnkPlayer* player, s32 state); /* can the player enter the state (inferred) */
bool fn_8025F448(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);
}

static inline bool hasFlag(u32 flags, u32 mask) { return (flags & mask) != 0; }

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

    bool isActive() const { return hasFlag(lbl_8053AAF8->unk_0x82, (u8)(1 << mIndex)); }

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

    /* same code as fn_8024BAEC */
    void resetTrail() {
        if (unk_0x1216) {
            return;
        }
        if (unk_0x454) {
            fn_8024B2E0(this);
            return;
        }
        for (s32 i = 0; i < TRAIL_LENGTH; i++) {
            mTrail[i].set(mPos);
            if (mPos.z > lbl_80540034) {
                unk_0x284[i] = TRUE;
            } else {
                unk_0x284[i] = FALSE;
            }
        }
    }

    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2C - 0x14];
    /* 0x002C */ Vec3f unk_0x2C;
    /* 0x0038 */ Vec3f mTrail[TRAIL_LENGTH];
    /* 0x0284 */ u8 unk_0x284[TRAIL_LENGTH]; /* whether each trail position has z > 0 */
    /* 0x02B5 */ u8 unk_0x2B5[0x398 - 0x2B5];
    /* 0x0398 */ Vec3f unk_0x398; /* start of the move */
    /* 0x03A4 */ Vec3f unk_0x3A4; /* end of the move */
    /* 0x03B0 */ u8 unk_0x3B0[0x3B4 - 0x3B0];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x454 - 0x3B8];
    /* 0x0454 */ u8 unk_0x454;
    /* 0x0455 */ u8 unk_0x455[0xCFE - 0x455];
    /* 0x0CFE */ u8 unk_0xCFE;
    /* 0x0CFF */ u8 unk_0xCFF[0xD60 - 0xCFF];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
    /* 0x0D64 */ u8 unk_0xD64[0x120C - 0xD64];
    /* 0x120C */ s32 mMode;
    /* 0x1210 */ u8 unk_0x1210[0x1216 - 0x1210];
    /* 0x1216 */ u8 unk_0x1216;
    /* 0x1217 */ u8 unk_0x1217[0x1224 - 0x1217];
    /* 0x1224 */ s32 mTurn;
    /* 0x1228 */ u8 unk_0x1228[0x1244 - 0x1228];
    /* 0x1244 */ s32 mNextState;
    /* 0x1248 */ u8 unk_0x1248[0x124C - 0x1248];
    /* 0x124C */ u8 unk_0x124C;
    /* 0x124D */ u8 unk_0x124D;
};

extern "C" void fn_802520C0(UnkPlayer* self, const UnkDirection* direction) {
    if (fn_8025F448(self)) {
        return;
    }

    bool active = self->isActive();
    if (active) {
        if (self->isInactive()) {
            self->mPos.set(*fn_8023E724(fn_8022EA0C(self->mIndex)));
            self->mLayer = fn_8023DE58(fn_8022EA0C(self->mIndex));
            self->unk_0x2C.set(self->mPos);
        }
        self->unk_0x1216 = 0;
        fn_80248004(self, 5, 0);
        self->unk_0x1216 = 0;
        self->resetTrail();
    } else {
        self->mPos.set(*fn_8023E724(self->mLeader));
        self->mLayer = fn_8023DE58(self->mLeader);
        self->unk_0x2C.set(self->mPos);
    }

    if (self->setNextState(0x1B)) {
        self->unk_0x398.set(self->mPos);
        self->unk_0x398.z = lbl_80540034;
        self->unk_0x3A4.set(self->mPos);
        self->unk_0x3A4.z = lbl_80540034;

        if (direction->x == 1 && direction->y == 0) {
            const UnkBox& box = fn_802D6A9C()->unk_0xCC;
            self->unk_0x3A4.x = lbl_80540088 + box.left;
        } else if (direction->x == -1 && direction->y == 0) {
            const UnkBox& box = fn_802D6A9C()->unk_0xCC;
            self->unk_0x3A4.x = box.right - lbl_80540088;
        } else if (direction->x == 0 && direction->y == 1) {
            const UnkBox& box = fn_802D6A9C()->unk_0xCC;
            self->unk_0x3A4.y = lbl_80540088 + box.top;
        } else if (direction->x == 0 && direction->y == -1) {
            const UnkBox& box = fn_802D6A9C()->unk_0xCC;
            self->unk_0x3A4.y = box.bottom - lbl_80540088;
        }
    }
}
