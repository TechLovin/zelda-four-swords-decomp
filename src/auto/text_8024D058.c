// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f unk_0x8;
    /* 0x0014 */ u8 unk_0x14[0x38 - 0x14];
    /* 0x0038 */ Vec3f unk_0x38[49];
    /* 0x0284 */ u8 unk_0x284[49];
    /* 0x02B5 */ u8 unk_0x2B5[0x454 - 0x2B5];
    /* 0x0454 */ u8 unk_0x454;
    /* 0x0455 */ u8 unk_0x455[0xD74 - 0x455];
    /* 0x0D74 */ s32 unk_0xD74;
    /* 0x0D78 */ u8 unk_0xD78[0x11F0 - 0xD78];
    /* 0x11F0 */ s32 unk_0x11F0;
    /* 0x11F4 */ u8 unk_0x11F4[0x1216 - 0x11F4];
    /* 0x1216 */ u8 unk_0x1216;
} UnkPlayer;

extern const f32 lbl_80540034; /* 0.0f */

void fn_8024B2E0(UnkPlayer* player);
void fn_8024D134(UnkPlayer* player);

/* same code as fn_80248604 */
static inline void resetTrail(UnkPlayer* player) {
    s32 i;

    if (player->unk_0x1216 != 0) {
        return;
    }
    if (player->unk_0x454 != 0) {
        fn_8024B2E0(player);
        return;
    }
    for (i = 0; i < 49; i++) {
        player->unk_0x38[i].x = player->unk_0x8.x;
        player->unk_0x38[i].y = player->unk_0x8.y;
        player->unk_0x38[i].z = player->unk_0x8.z;
        if (player->unk_0x8.z > lbl_80540034) {
            player->unk_0x284[i] = 1;
        } else {
            player->unk_0x284[i] = 0;
        }
    }
}

s32 fn_8024D058(UnkPlayer* player, u8 arg1) {
    if (arg1) {
        player->unk_0x454 = 0;
        resetTrail(player);
    } else {
        fn_8024B2E0(player);
        player->unk_0x454 = 0;
    }
    player->unk_0xD74 = 10;
    player->unk_0x11F0 = 10;
    fn_8024D134(player);
    return 1;
}
