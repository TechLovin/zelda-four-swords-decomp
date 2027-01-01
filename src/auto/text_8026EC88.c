// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x3B4];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0xD94 - 0x3E0];
    /* 0xD94 */ s32 unk_0xD94; /* id of the held actor */
} UnkPlayer;

typedef struct UnkStruct_8026EC88 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ UnkPlayer* mPlayer;
    /* 0x08 */ Vec3f mPos;
    /* 0x14 */ u8 unk_0x14[0x1C - 0x14];
    /* 0x1C */ s32 mDirection;
    /* 0x20 */ u8 unk_0x20[0x38 - 0x20];
    /* 0x38 */ u8 unk_0x38[4]; /* per direction */
    /* 0x3C */ u8 unk_0x3C[0xAC - 0x3C];
    /* 0xAC */ s32 unk_0xAC;
} UnkStruct_8026EC88;

extern const Vec3f lbl_8046B998[4]; /* one tile (16.0f) in each direction */
extern const f32 lbl_80540228;      /* 0.0f */

void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
s32 fn_80240868(UnkPlayer* player);
s32 fn_8024FF84(UnkPlayer* player);
u8 fn_80250D30(UnkPlayer* player);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void getDirectionOffset(Vec3f* out, s32 direction) {
    const Vec3f* offset = &lbl_8046B998[direction];

    f32 x = offset->x;
    f32 y = offset->y;
    f32 z = offset->z;

    Vec3f_set(out, x, y, z);
}

static inline s32 getPlayerDirection(const UnkPlayer* player) {
    return player->mDirection;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline u8 isFreeTile(const Vec3f* pos, s32 layer) {
    u16 type = fn_8022461C(pos, layer);

    if (type == 0 || type == 2 || type == 0x50) {
        return TRUE;
    }
    return FALSE;
}

static inline u8 canPlaceBlock(UnkStruct_8026EC88* self) {
    if (fn_80250D30(self->mPlayer) && self->mDirection == getPlayerDirection(self->mPlayer) &&
        fn_8024FF84(self->mPlayer) < 0) {
        Vec3f pos;
        Vec3f offset;

        Vec3f_copy(&pos, &self->mPos);
        getDirectionOffset(&offset, self->mPlayer->mDirection);
        Vec3f_add(&pos, &offset);
        return isFreeTile(&pos, self->mPlayer->mLayer);
    }
    return FALSE;
}

static inline s32 createBlock(UnkPlayer* player, const Vec3f* pos, s32 index) {
    s32 direction = player->mDirection;
    void* manager = fn_801F856C();

    return fn_801F9484(manager, 'BLCK', player->mLayer, pos, ((direction & 3) << 2) | (((index + 1) & 7) << 4), -1, -1);
}

static inline void* getActor(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}

void fn_8026EC88(UnkStruct_8026EC88* self, s32 index) {
    self->unk_0xAC = 1;
    if (index != fn_80240868(self->mPlayer)) {
        self->unk_0x38[self->mDirection] = 1;
    } else if (canPlaceBlock(self)) {
        Vec3f pos;
        s32 id;
        s32 direction;
        UnkPlayer* player;
        void* manager;

        Vec3f_copy(&pos, &self->mPos);
        pos.z = lbl_80540228;
        player = self->mPlayer;
        direction = player->mDirection;
        manager = fn_801F856C();
        id = fn_801F9484(manager, 'BLCK', player->mLayer, &pos, ((direction & 3) << 2) | (((index + 1) & 7) << 4), -1, -1);
        if (fn_8022461C(&pos, self->mPlayer->mLayer) != 0x50 && getActor(id) != NULL) {
            self->mPlayer->unk_0xD94 = id;
        }
    } else {
        self->unk_0x38[self->mDirection] = 1;
    }
}
