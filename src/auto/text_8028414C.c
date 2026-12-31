// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x318 - 0x14];
    /* 0x0318 */ Vec3f unk_0x318; // start position
    /* 0x0324 */ Vec3f unk_0x324; // target position
    /* 0x0330 */ u8 unk_0x330[0x344 - 0x330];
    /* 0x0344 */ Vec3f unk_0x344; // velocity
    /* 0x0350 */ u8 unk_0x350[0x43F - 0x350];
    /* 0x043F */ u8 unk_0x43F;
    /* 0x0440 */ u8 unk_0x440;
    /* 0x0441 */ u8 unk_0x441;
    /* 0x0442 */ u8 unk_0x442[0x444 - 0x442];
    /* 0x0444 */ f32 unk_0x444;
    /* 0x0448 */ u8 unk_0x448[0x458 - 0x448];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0xCE8 - 0x459];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0x1248 - 0xCE9];
    /* 0x1248 */ s32 unk_0x1248;
    /* 0x124C */ u8 unk_0x124C;
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern const f32 lbl_80540360; /* 0.0f */
extern const f32 lbl_805403B0; /* 2.0f */
extern const f32 lbl_805403FC; /* 26.0f */
extern const f32 lbl_80540400; /* 3.25f */

void fn_8024F0E8(UnkPlayer* player, s32 arg1);

void fn_8028414C(UnkPlayer* player) {
    f32 dx;
    f32 dy;

    player->unk_0x458 = 0;
    player->unk_0xCE8 = 1;
    if (player->unk_0x43F == 0) {
        player->unk_0x124D = 1;
    }
    player->unk_0x318.x = player->mPos.x;
    player->unk_0x318.y = player->mPos.y;
    player->unk_0x318.z = player->mPos.z;
    dx = player->unk_0x324.x - player->mPos.x;
    dy = player->unk_0x324.y - player->mPos.y;
    if (player->unk_0x43F != 0 || player->unk_0x441 != 0) {
        player->mPos.z = lbl_80540360;
        player->mPos.y += dy;
        player->mPos.z += dy;
        player->unk_0x344.x = lbl_80540360;
        player->unk_0x344.y = lbl_80540360;
        if (player->unk_0x43F != 0 && player->unk_0x1248 == 0x1B) {
            player->unk_0x344.z = player->unk_0x444;
        } else {
            player->unk_0x344.z = lbl_805403B0;
        }
    } else {
        player->mPos.z = lbl_80540360;
        player->unk_0x344.x = dx / lbl_805403FC;
        player->unk_0x344.y = dy / lbl_805403FC;
        player->unk_0x344.z = lbl_80540400;
    }
    if (player->unk_0x1248 != 0x1B) {
        if (player->unk_0x440 == 0) {
            fn_8024F0E8(player, 0x10002);
        }
        fn_8024F0E8(player, 0x20008);
    }
}
