/* Functions from 0x8024E018 to 0x8024E0A0, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x0000 */ u8 pad_0x0[0x2B8];
    /* 0x02B8 */ Vec3f unk_0x2B8;
    /* 0x02C4 */ u8 pad_0x2C4[0x454 - 0x2C4];
    /* 0x0454 */ u8 unk_0x454;
    /* 0x0455 */ u8 pad_0x455[0x48C - 0x455];
    /* 0x048C */ s32 unk_0x48C;
    /* 0x0490 */ u8 pad_0x490[0xCE8 - 0x490];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 pad_0xCE9[0x1216 - 0xCE9];
    /* 0x1216 */ u8 unk_0x1216;
} UnkPlayer;

Vec3f* fn_8024E018(UnkPlayer* player) {
    return &player->unk_0x2B8;
}

void fn_8024E020(UnkPlayer* __restrict player, const Vec3f* __restrict src) {
    player->unk_0x2B8.x = src->x;
    player->unk_0x2B8.y = src->y;
    player->unk_0x2B8.z = src->z;
}

BOOL fn_8024E03C(UnkPlayer* player) {
    if (player->unk_0x48C > 0) {
        player->unk_0x48C = 1;
        return TRUE;
    }
    return FALSE;
}

BOOL fn_8024E060(UnkPlayer* player) {
    if (player->unk_0x454 != 0) {
        return FALSE;
    }
    if (player->unk_0xCE8 == 1) {
        return FALSE;
    }
    return player->unk_0x1216 != 1;
}

