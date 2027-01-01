// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x014[0x3B4 - 0x14];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0x3F8 - 0x3E0];
    /* 0x3F8 */ u8 mFrameTimer;
    /* 0x3F9 */ u8 mFrame;
} UnkPlayer;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ Vec3f mPrevPos;
    /* 0x24 */ u8 unk_0x24[0x3C - 0x24];
    /* 0x3C */ Vec3f unk_0x3C;
} UnkActor;

extern const Vec3f lbl_8046BDD8[4]; // offset per direction
extern const u8 lbl_8046C098[4][8]; // walk frames per direction
extern const f32 lbl_805403B8;      // 0.1f

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
u8 fn_802265DC(const Vec3f* pos, s32 layer, s32 arg2);
u8 fn_802684A4(UnkPlayer* player, const Vec3f* pos, s32 layer);
u8 fn_80250090(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
s32 fn_8024FF84(UnkPlayer* player);
f32 fn_80047090(const Vec3f* v); /* PSVECMag */
void fn_8024F0E8(UnkPlayer* player, s32 arg1);
u8 fn_802456FC(UnkPlayer* player);
u8 fn_80244630(UnkPlayer* player);
void fn_80268B3C(UnkPlayer* player);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline f32 getMoveDistance(const UnkActor* actor) {
    Vec3f temp;
    Vec3f diff;

    Vec3f_copy(&temp, &actor->mPos);
    Vec3f_subFrom(&temp, &actor->mPrevPos);
    Vec3f_copy(&diff, &temp);
    return fn_80047090(&diff);
}

void fn_80284E04(UnkPlayer* player) {
    const Vec3f* offset = &lbl_8046BDD8[player->mDirection];
    Vec3f pos;
    u16 type;
    UnkActor* actor;
    s32 id;

    pos.x = offset->x;
    pos.y = offset->y;
    pos.z = offset->z;
    Vec3f_add(&pos, &player->mPos);

    type = fn_8022461C(&pos, player->mLayer);
    if ((!fn_802265DC(&pos, player->mLayer, 1) || type == 0xE || type == 0x39 || type == 0xD) &&
        !fn_802684A4(player, &pos, player->mLayer) && !fn_80250090(player)) {
        fn_80251AEC(player, 0);
    } else {
        id = fn_8024FF84(player);
        actor = fn_801F666C(fn_801F856C(), id);
        if (actor != NULL && getMoveDistance(actor) >= lbl_805403B8) {
            Vec3f_add(&player->mPos, &actor->unk_0x3C);

            player->mFrameTimer++;
            if (player->mFrameTimer >= 0x80) {
                player->mFrameTimer = 0;
            }
            if (player->mFrameTimer >= 0x40) {
                player->mFrame = lbl_8046C098[player->mDirection][(player->mFrameTimer - 0x40) / 8];
            } else {
                player->mFrame = lbl_8046C098[player->mDirection][player->mFrameTimer / 8];
            }
            if (player->mFrameTimer == 0x10) {
                fn_8024F0E8(player, 0x10012);
            }
        } else if (fn_802456FC(player) && !fn_80244630(player)) {
            fn_80251AEC(player, 0x1A);
        } else {
            fn_80251AEC(player, 0xD);
        }
    }
    fn_80268B3C(player);
}
