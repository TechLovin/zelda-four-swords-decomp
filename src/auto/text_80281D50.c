// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x344];
    /* 0x0344 */ Vec3f unk_0x344; // velocity
    /* 0x0350 */ u8 unk_0x350[0x368 - 0x350];
    /* 0x0368 */ Vec3f unk_0x368;
    /* 0x0374 */ u8 unk_0x374[0x3DC - 0x374];
    /* 0x03DC */ s32 unk_0x3DC; // direction
    /* 0x03E0 */ u8 unk_0x3E0[0x3E8 - 0x3E0];
    /* 0x03E8 */ s32 unk_0x3E8; // direction
    /* 0x03EC */ u8 unk_0x3EC[0x458 - 0x3EC];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0x11D8 - 0x459];
    /* 0x11D8 */ u8 unk_0x11D8;
} UnkPlayer;

extern const Vec3f lbl_8046BE78[4]; // velocity for each direction
extern const f32 lbl_80540360; /* 0.0f */

s32 fn_80230CFC(s32 index);
s32 fn_80240644(UnkPlayer* player); // leader of a player
u8 fn_80240670(UnkPlayer* player);
u32 fn_80246B10(UnkPlayer* player, u32 mask);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);

static inline void setDirection(UnkPlayer* player, s32 direction) {
    player->unk_0x3DC = direction;
    player->unk_0x3E8 = direction;
}

void fn_80281D50(UnkPlayer* player) {
    const Vec3f* velocity;

    player->unk_0x458 = 0;
    if (fn_80240670(player)) {
        setDirection(player, fn_80230CFC(fn_80240644(player)));
    } else if (fn_80246B10(player, 2)) {
        setDirection(player, 0);
    } else if (fn_80246B10(player, 1)) {
        setDirection(player, 1);
    } else if (fn_80246B10(player, 8)) {
        setDirection(player, 3);
    } else if (fn_80246B10(player, 4)) {
        setDirection(player, 2);
    }
    velocity = &lbl_8046BE78[player->unk_0x3DC];
    player->unk_0x344.x = velocity->x;
    player->unk_0x344.y = velocity->y;
    player->unk_0x344.z = velocity->z;
    fn_8024F0E8(player, 0x1000C);
    player->unk_0x368.x = lbl_80540360;
    player->unk_0x368.y = lbl_80540360;
    player->unk_0x368.z = lbl_80540360;
    player->unk_0x11D8 = 0;
}
