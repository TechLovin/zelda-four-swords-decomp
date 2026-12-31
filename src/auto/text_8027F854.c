// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 mIndex;
} UnkPlayer;

extern const Vec2f lbl_8046BF98[4][4]; /* offsets in mode 3: [leader][player] */
extern const Vec2f lbl_8046C018[4][4]; /* offsets in mode 2: [leader][player] */
extern const f32 lbl_80540368;         /* 16.0f */

s32 fn_8022E8D4(s32 index);         /* fn_80248778 of a player by index */
Vec3f* fn_8023E724(s32 player);     /* the player's position */
s32 fn_802486A0(UnkPlayer* player); /* mode of the player's group */
s32 fn_80248778(UnkPlayer* player);

void fn_8027F854(UnkPlayer* player, Vec3f* pos, s32 leader) {
    Vec3f* leaderPos = fn_8023E724(leader);

    pos->x = leaderPos->x;
    pos->y = leaderPos->y;
    pos->z = leaderPos->z;

    switch (fn_802486A0(player)) {
    case 3:
        pos->x += lbl_8046BF98[leader][player->mIndex].x;
        pos->y += lbl_8046BF98[leader][player->mIndex].y;
        break;
    case 2:
        pos->x += lbl_8046C018[leader][player->mIndex].x;
        pos->y += lbl_8046C018[leader][player->mIndex].y;
        break;
    case 0:
        pos->x += lbl_80540368 * (fn_80248778(player) - fn_8022E8D4(leader));
        break;
    case 1:
        pos->y += lbl_80540368 * (fn_80248778(player) - fn_8022E8D4(leader));
        break;
    case 5:
        break;
    }
}
