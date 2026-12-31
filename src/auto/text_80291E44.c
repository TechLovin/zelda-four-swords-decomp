// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 unk_0x3B4; // layer
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 unk_0x3DC;
    /* 0x03E0 */ u8 unk_0x3E0[0x3E8 - 0x3E0];
    /* 0x03E8 */ s32 unk_0x3E8;
    /* 0x03EC */ u8 unk_0x3EC[0x3F9 - 0x3EC];
    /* 0x03F9 */ u8 unk_0x3F9;
    /* 0x03FA */ u8 unk_0x3FA[0x430 - 0x3FA];
    /* 0x0430 */ s32 unk_0x430;
    /* 0x0434 */ u8 unk_0x434[0x458 - 0x434];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0xCE4 - 0x459];
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8[0x124D - 0xCE8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern const f32 lbl_80540600; /* 1.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);

void fn_80291E44(UnkPlayer* player) {
    player->unk_0x124D = 1;
    player->unk_0x458 = 0;
    player->unk_0x3F9 = 0;
    player->unk_0x3DC = 2;
    player->unk_0x3E8 = 2;
    if (player->unk_0xCE4 < 8) {
        fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x15B, 0, 1, NULL, NULL, 1, lbl_80540600);
        fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x15C, -1, 0, NULL, NULL, 1, lbl_80540600);
        fn_8024F0E8(player, 0x20041);
        fn_8024F0E8(player, 0x1000F);
        player->unk_0x430 = 0x5C;
    }
}
