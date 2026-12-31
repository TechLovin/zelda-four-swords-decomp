// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    void copy(const Vec3f& src) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&src.x;
        f32 srcZ = src.z;

        *(__vec2x32float__*)&x = xy;
        z = srcZ;
    }

    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct UnkPlayer {
    s32 getDirection() const { return mDirection; }

    /* 0x000 */ u8 unk_0x000[0x3B4];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0xD94 - 0x3E0];
    /* 0xD94 */ s32 unk_0xD94; /* id of the held actor */
};

extern "C" {
extern const Vec3f lbl_8046B998[4]; /* one tile (16.0f) in each direction */
extern const f32 lbl_80540228;      /* 0.0f */

void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
s32 fn_8024FF84(UnkPlayer* player);
u8 fn_80250D30(UnkPlayer* player);
}

static inline void getDirectionOffset(Vec3f* out, s32 direction) {
    const Vec3f* offset = &lbl_8046B998[direction];

    f32 x = offset->x;
    f32 y = offset->y;
    f32 z = offset->z;

    out->set(x, y, z);
}

static inline bool isFreeTile(const Vec3f* pos, s32 layer) {
    u16 type = fn_8022461C(pos, layer);

    if (type == 0 || type == 2 || type == 0x50) {
        return true;
    }
    return false;
}

static inline s32 createBlock(UnkPlayer* player, const Vec3f* pos) {
    s32 direction = player->mDirection;
    void* manager = fn_801F856C();

    return fn_801F9484(manager, 'BLCK', player->mLayer, pos, (direction & 3) << 2, -1, -1);
}

struct UnkStruct_8026F388 {
    bool canPlaceBlock() const {
        if (fn_80250D30(mPlayer) && mDirection == mPlayer->getDirection() && fn_8024FF84(mPlayer) < 0) {
            Vec3f pos;
            Vec3f offset;

            pos.copy(mPos);
            getDirectionOffset(&offset, mPlayer->mDirection);
            pos.add(offset);
            return isFreeTile(&pos, mPlayer->mLayer);
        }
        return false;
    }

    void placeBlock() {
        Vec3f pos;

        pos.copy(mPos);
        pos.z = lbl_80540228;
        s32 id = createBlock(mPlayer, &pos);
        if (fn_8022461C(&pos, mPlayer->mLayer) != 0x50 && fn_801F666C(fn_801F856C(), id) != NULL) {
            mPlayer->unk_0xD94 = id;
        }
    }

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ UnkPlayer* mPlayer;
    /* 0x08 */ Vec3f mPos;
    /* 0x14 */ u8 unk_0x14[0x1C - 0x14];
    /* 0x1C */ s32 mDirection;
    /* 0x20 */ u8 unk_0x20[0x38 - 0x20];
    /* 0x38 */ u8 unk_0x38[4]; /* per direction */
    /* 0x3C */ u8 unk_0x3C[0xAC - 0x3C];
    /* 0xAC */ s32 unk_0xAC;
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8026F388(UnkStruct_8026F388* self) {
    s32 id;

    if (self->mPlayer->mDirection == 2) {
        self->unk_0xAC = 1;
        if (self->canPlaceBlock()) {
            Vec3f pos;

            pos.copy(self->mPos);
            pos.z = lbl_80540228;
            id = createBlock(self->mPlayer, &pos);
            if (fn_8022461C(&pos, self->mPlayer->mLayer) != 0x50 && fn_801F666C(fn_801F856C(), id) != NULL) {
                self->mPlayer->unk_0xD94 = id;
            }
        } else {
            self->unk_0x38[self->mDirection] = 1;
        }
    } else {
        self->unk_0x38[self->mDirection] = 1;
    }
}
#pragma cplusplus reset
