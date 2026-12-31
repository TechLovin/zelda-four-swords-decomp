// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkEffect UnkEffect;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3A0];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x45];
    /* 0x03FD */ u8 unk_0x03FD;
    /* 0x03FE */ u8 unk_0x03FE[0x5A];
    /* 0x0458 */ u8 unk_0x0458;
    /* 0x0459 */ u8 unk_0x0459[0x37];
    /* 0x0490 */ u8 unk_0x0490;
    /* 0x0491 */ u8 unk_0x0491[0x728];
    /* 0x0BB9 */ u8 unk_0x0BB9;
    /* 0x0BBA */ u8 unk_0x0BBA;
    /* 0x0BBC */ f32 unk_0x0BBC;
    /* 0x0BC0 */ u8 unk_0x0BC0[0x34];
    /* 0x0BF4 */ s32 unk_0x0BF4;
    /* 0x0BF8 */ u8 unk_0x0BF8[0x584];
    /* 0x117C */ s32 unk_0x117C[8];
    /* 0x119C */ u8 unk_0x119C[4];
    /* 0x11A0 */ u8 unk_0x11A0[4];
    /* 0x11A4 */ u8 unk_0x11A4[4];
    /* 0x11A8 */ u8 unk_0x11A8[4];
} UnkPlayer;

extern const f32 lbl_80540288;
extern const f32 lbl_8054028C;
extern const f32 lbl_805402A0;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);
void fn_8027EB04(UnkPlayer* player);

void fn_8027A908(UnkPlayer* player) {
    s32 i;

    player->unk_0x0BF4 = 8;
    player->unk_0x0458 = 0;
    player->unk_0x0BB9 = 0;
    player->unk_0x0BBA = 0;
    player->unk_0x0BBC = lbl_805402A0;
    player->mPos.z = lbl_8054028C;
    fn_8027EB04(player);
    for (i = 0; i < 8; i++) {
        player->unk_0x117C[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        player->unk_0x119C[i] = 0;
        player->unk_0x11A0[i] = 0;
        player->unk_0x11A4[i] = 0;
        player->unk_0x11A8[i] = 0;
    }
    if (player->unk_0x0490 == 1) {
        fn_8024F0E8(player, 0x40075);
        fn_8013CC50(player->mLayer, &player->mPos, 0x503, 1, 1, NULL, NULL, 1, lbl_80540288);
    } else {
        player->unk_0x03FD = 1;
    }
}
