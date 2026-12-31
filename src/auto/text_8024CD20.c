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
}; // size 0xC

struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
};

class UnkPlayer;

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const Vec3f lbl_8046AE78[4]; // offset for each direction
extern const f32 lbl_80540034;      // 0.0f

s32 fn_8022CAF8(s32 player); /* mode of a player */
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
bool fn_8022F514(s32 player);
s32 fn_80234004(s32 player);
bool fn_8025F448(UnkPlayer* player);
}

class UnkPlayer {
public:
    s32 getIndex() const { return mIndex; }
    s32 getLeader() const { return mLeader; }

    bool isState(s32 state) const {
        bool result = false;
        if (mState == state || unk_0x1244 == state) {
            result = true;
        }
        return result;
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

    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0x454 - 0x3E0];
    /* 0x0454 */ bool unk_0x454;
    /* 0x0455 */ u8 unk_0x455[0xCE8 - 0x455];
    /* 0x0CE8 */ bool unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0xD3C - 0xCE9];
    /* 0x0D3C */ s32 unk_0xD3C;
    /* 0x0D40 */ u8 unk_0xD40[0xD44 - 0xD40];
    /* 0x0D44 */ s32 unk_0xD44;
    /* 0x0D48 */ u8 unk_0xD48[0xD4E - 0xD48];
    /* 0x0D4E */ u8 unk_0xD4E;
    /* 0x0D50 */ s32 unk_0xD50;
    /* 0x0D54 */ u8 unk_0xD54[0xD60 - 0xD54];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
    /* 0x0D64 */ u8 unk_0xD64[0x120C - 0xD64];
    /* 0x120C */ s32 mMode;
    /* 0x1210 */ u8 unk_0x1210[0x1224 - 0x1210];
    /* 0x1224 */ s32 mTurn;
    /* 0x1228 */ u8 unk_0x1228[0x1240 - 0x1228];
    /* 0x1240 */ s32 mState;
    /* 0x1244 */ s32 unk_0x1244;
};

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline bool UnkRect_contains(const UnkRect* rect, const Vec3f* pos) {
    UnkRect box;
    bool result;

    box.right = pos->x;
    box.bottom = pos->y;
    box.left = pos->x;
    box.top = pos->y;

    if (box.left <= rect->left) {
        box.left = rect->left;
    }
    if (box.top <= rect->top) {
        box.top = rect->top;
    }
    if (box.right >= rect->right) {
        box.right = rect->right;
    }
    if (box.bottom >= rect->bottom) {
        box.bottom = rect->bottom;
    }
    result = false;
    if (box.right >= box.left && box.bottom >= box.top) {
        result = true;
    }
    return result;
}

extern "C" void fn_8024CD20(UnkPlayer* player, UnkRect* rect, s32 layer, s32 arg3, u8 arg4, u8 arg5) {
    if (player->unk_0xD50 > 0) {
        return;
    }
    if (player->unk_0xD44 >= 0 && player->unk_0xD44 != arg3) {
        return;
    }
    if (player->unk_0xD3C >= 0) {
        return;
    }
    if (player->isInactive()) {
        return;
    }
    if (layer != player->mLayer) {
        return;
    }
    if (fn_8025F448(player)) {
        return;
    }
    if (player->unk_0xCE8) {
        return;
    }
    if (!player->unk_0x454 && player->isState(0xB)) {
        return;
    }
    if (arg5 == 1 && player->mDirection != 3) {
        return;
    }

    Vec3f pos = lbl_8046AE78[player->mDirection];
    Vec3f_add(&pos, &player->mPos);
    pos.z = lbl_80540034;
    if (UnkRect_contains(rect, &pos)) {
        player->unk_0xD3C = arg3;
        player->unk_0xD4E = arg4;
    }
}
