// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x32C];
    /* 0x32C */ Vec3f unk_0x32C;
    /* 0x338 */ u8 unk_0x338[0x3DC - 0x338];
    /* 0x3DC */ s32 unk_0x3DC;
    /* 0x3E0 */ u8 unk_0x3E0[0x450 - 0x3E0];
    /* 0x450 */ u16 unk_0x450;
    /* 0x452 */ u16 unk_0x452;
    /* 0x454 */ u8 unk_0x454[0xCA2 - 0x454];
    /* 0xCA2 */ u8 unk_0xCA2;
} UnkPlayer;

void fn_8024B2E0(UnkPlayer* player);

typedef struct Vec3fPair {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
} Vec3fPair;

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z = src->z;
    __vec2x32float__ xy = ((const Vec3fPair*)src)->xy;

    ((Vec3fPair*)dst)->xy = xy;
    dst->z = z;
}

s32 fn_8024D99C(UnkPlayer* player, const Vec3f* arg1, u8 arg2) {
    Vec3f_copy(&player->unk_0x32C, arg1);
    player->unk_0x452++;
    if (player->unk_0x452 >= 0x18) {
        player->unk_0x452 = 0;
    }
    if (player->unk_0x3DC == 0) {
        player->unk_0x450 = 0;
    } else if (player->unk_0x3DC == 1) {
        player->unk_0x450 = 8;
    } else if (player->unk_0x3DC == 2) {
        player->unk_0x450 = 0x10;
    } else {
        player->unk_0x450 = 0x18;
    }
    player->unk_0x450 += (u8)(player->unk_0x452 / 3);
    player->unk_0xCA2 = arg2;
    fn_8024B2E0(player);
    return 1;
}
