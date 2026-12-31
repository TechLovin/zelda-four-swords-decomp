// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x458 - 0x3B8];
    /* 0x0458 */ u8 unk_0x0458;
    /* 0x0459 */ u8 unk_0x0459[0x46C - 0x459];
    /* 0x046C */ s32 unk_0x046C;
    /* 0x0470 */ s32 unk_0x0470;
    /* 0x0474 */ Vec3f unk_0x0474;
    /* 0x0480 */ u8 unk_0x0480[0x4];
    /* 0x0484 */ u8 unk_0x0484;
    /* 0x0485 */ u8 unk_0x0485[0x1350 - 0x485];
    /* 0x1350 */ UnkEffect* mEffect;
} UnkPlayer;

extern const f32 lbl_80540360; /* 0.0f */
extern const f32 lbl_8054036C; /* 1.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_80240808(UnkPlayer* player); // has a leader
void fn_8024E3D8(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);

void fn_802810E4(UnkPlayer* player) {
    player->unk_0x0458 = 0;
    fn_8013CC50(player->mLayer, &player->mPos, 0x289, 0, 1, NULL, NULL, 1, lbl_8054036C);
    if (player->mEffect == NULL) {
        player->mEffect = fn_8013CC50(player->mLayer, &player->mPos, 0x28A, 0, 1, NULL, NULL, 1, lbl_8054036C);
    }
    if (!fn_80240808(player)) {
        fn_8024E3D8(player);
    }
    player->unk_0x046C = 300;
    player->unk_0x0484 = 0;
    player->unk_0x0470 = 0;
    player->unk_0x0474.x = lbl_80540360;
    player->unk_0x0474.y = lbl_80540360;
    player->unk_0x0474.z = lbl_80540360;
    fn_8024F0E8(player, 0x2003B);
}
