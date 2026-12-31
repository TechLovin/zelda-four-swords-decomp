// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define COUNTER_MAX 99999999

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mPlayerIdx;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x458 - 0x14];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0x464 - 0x459];
    /* 0x0464 */ s32 unk_0x464;
    /* 0x0468 */ u8 unk_0x468[0x494 - 0x468];
    /* 0x0494 */ s32 unk_0x494;
    /* 0x0498 */ u8 unk_0x498;
    /* 0x0499 */ u8 unk_0x499[0xBA4 - 0x499];
    /* 0x0BA4 */ u8 unk_0xBA4;
    /* 0x0BA5 */ u8 unk_0xBA5[0xC00 - 0xBA5];
    /* 0x0C00 */ u8 unk_0xC00;
    /* 0x0C01 */ u8 unk_0xC01[0xC64 - 0xC01];
    /* 0x0C64 */ s32 unk_0xC64;
    /* 0x0C68 */ u8 unk_0xC68[0xCFD - 0xC68];
    /* 0x0CFD */ u8 unk_0xCFD;
    /* 0x0CFE */ u8 unk_0xCFE[0xD08 - 0xCFE];
    /* 0x0D08 */ s32 unk_0xD08;
    /* 0x0D0C */ s32 unk_0xD0C;
    /* 0x0D10 */ u8 unk_0xD10[0x124D - 0xD10];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern const f32 lbl_8054028C; /* 0.0f */

void fn_802382D0(s32 playerIdx, s32 arg1);
u8 fn_80240808(UnkPlayer* player); // has a leader
void fn_8024EFF8(UnkPlayer* player, s32 arg1);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);
u8 fn_8025F418(UnkPlayer* player);
u8 fn_8025F448(UnkPlayer* player);
void fn_8025F698(UnkPlayer* player, u8 arg1);
s32 fn_8025FEDC(UnkPlayer* player);

void fn_802790C0(UnkPlayer* player) {
    if (fn_8025F448(player) && !fn_8025F418(player)) {
        fn_8025FEDC(player);
    }
    fn_8025F698(player, 0);
    if (player->unk_0xC64 < COUNTER_MAX) {
        player->unk_0xC64++;
    }
    player->unk_0x124D = 1;
    player->unk_0x464 = 0;
    player->unk_0x494 = 0;
    player->unk_0x498 = 1;
    player->unk_0x458 = 0;
    player->unk_0xCFD = 0;
    player->unk_0xD08 = -1;
    player->unk_0xD0C = 0;
    player->unk_0xC00 = 1;
    fn_8024F0E8(player, 0x10005);
    fn_8024EFF8(player, 0xA);
    if (!fn_80240808(player)) {
        fn_802382D0(player->mPlayerIdx, 0);
    }
    player->mPos.z = lbl_8054028C;
    player->unk_0xBA4 = 0;
}
