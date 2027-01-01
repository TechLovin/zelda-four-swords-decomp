// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma use_lmw_stmw on
#pragma exceptions on
#pragma cplusplus on

#define TRAIL_LENGTH 49

struct Vec3f {
    Vec3f() {}

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    f32 x;
    f32 y;
    f32 z;
};

static inline void Vec3f_Copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

class UnkPlayer;

extern "C" {
s32 fn_8022CAF8(s32 player); /* mode of a player */
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
bool fn_8022F514(s32 player);
void fn_80248004(UnkPlayer* player, s32 arg1, u8 arg2);
bool fn_80270A8C(UnkPlayer* player);
bool fn_8030B110(void* self, s32 id, const Vec3f* pos);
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

    /* fn_80241E28 */
    bool isOnScreen(s32 id, const Vec3f* pos) const {
        Vec3f copy;
        Vec3f_Copy(&copy, pos);
        return fn_8030B110(unk_0xBEC, id, &copy);
    }

    /* restart the trail of positions at a point on the ground */
    void resetTrail(const Vec3f& pos) {
        f32 x = pos.x;
        f32 y = pos.y;
        f32 z = pos.z;
        for (s32 i = 0; i < TRAIL_LENGTH; i++) {
            mTrail[i].set(x, y, z);
            mTrail[i].z = 0.0f;
            unk_0x284[i] = 0;
        }
        unk_0x1216 = 1;
    }

    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0x38 - 0x8];
    /* 0x0038 */ Vec3f mTrail[TRAIL_LENGTH]; /* trail of positions */
    /* 0x0284 */ u8 unk_0x284[TRAIL_LENGTH]; /* whether each trail position has z > 0 */
    /* 0x02B5 */ u8 unk_0x2B5[0xBEC - 0x2B5];
    /* 0x0BEC */ void* unk_0xBEC;
    /* 0x0BF0 */ u8 unk_0xBF0[0xCE8 - 0xBF0];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0xD60 - 0xCE9];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
    /* 0x0D64 */ u8 unk_0xD64[0x120C - 0xD64];
    /* 0x120C */ s32 mMode;
    /* 0x1210 */ u8 unk_0x1210[0x1216 - 0x1210];
    /* 0x1216 */ u8 unk_0x1216;
};

extern "C" void fn_802408C8(UnkPlayer* self, s32 id, const Vec3f* pos) {
    if (self->mLeader >= 0 || !self->isOnScreen(id, pos) || fn_80270A8C(self) || self->unk_0xCE8) {
        return;
    }
    fn_80248004(self, 5, 0);
    if (self->getMode() == 5) {
        f32 x = pos->x;
        f32 y = pos->y;
        f32 z = pos->z;
        for (s32 i = 0; i < TRAIL_LENGTH; i++) {
            self->mTrail[i].set(x, y, z);
            self->mTrail[i].z = 0.0f;
            self->unk_0x284[i] = 0;
        }
        self->unk_0x1216 = 1;
    }
}
