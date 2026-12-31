// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 unk_0x3B4;
    /* 0x03B8 */ u8 unk_0x3B8[0x3F8 - 0x3B8];
    /* 0x03F8 */ u8 unk_0x3F8; /* frame counter */
    /* 0x03F9 */ u8 unk_0x3F9;
    /* 0x03FA */ u8 unk_0x3FA[0xBEC - 0x3FA];
    /* 0x0BEC */ void* unk_0xBEC;
    /* 0x0BF0 */ u8 unk_0xBF0[0xCB0 - 0xBF0];
    /* 0x0CB0 */ Vec3f unk_0xCB0;
    /* 0x0CBC */ u8 unk_0xCBC[0xCD4 - 0xCBC];
    /* 0x0CD4 */ Vec3f unk_0xCD4;
    /* 0x0CE0 */ u8 unk_0xCE0[0xCE4 - 0xCE0];
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8[0x124D - 0xCE8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

void fn_80241454(UnkPlayer* player, s8 arg1);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_8030BD3C(void* arg0, s32 arg1);

static inline void Vec3f_copy(register Vec3f* dst, register const Vec3f* src) {
    register const __vec2x32float__* from = (const __vec2x32float__*)src;
    register __vec2x32float__* to = (__vec2x32float__*)dst;
    register __vec2x32float__ xy = from[0];
    register f32 z = src->z;

    to[0] = xy;
    dst->z = z;
}

void fn_802922EC(UnkPlayer* player) {
    player->unk_0x3F8++;
    if (player->unk_0x3F8 < 7) {
        player->unk_0x3F9 = 4;
    } else if (player->unk_0x3F8 < 13) {
        player->unk_0x3F9 = 5;
    } else if (player->unk_0x3F8 < 19) {
        player->unk_0x3F9 = 6;
    } else if (player->unk_0x3F8 < 34) {
        player->unk_0x3F9 = 7;
    } else if (player->unk_0x3F8 < 40) {
        player->unk_0x3F9 = 4;
    } else if (player->unk_0x3F8 < 46) {
        player->unk_0x3F9 = 5;
    } else if (player->unk_0x3F8 < 52) {
        player->unk_0x3F9 = 6;
    } else if (player->unk_0x3F8 < 67) {
        player->unk_0x3F9 = 7;
    }

    if (player->unk_0x3F8 < 67) {
        player->mPos.y -= 0.5;
    } else {
        player->unk_0x124D = 0;
        if (fn_80251AEC(player, 0x29)) {
            fn_80241454(player, 0);
            if (player->unk_0x3B4 < 8) {
                Vec3f_copy(&player->unk_0xCB0, &player->mPos);
            }
            player->unk_0x3B4 = player->unk_0xCE4;
            Vec3f_copy(&player->mPos, &player->unk_0xCD4);
            fn_8030BD3C(player->unk_0xBEC, player->mIndex);
        }
    }
}
