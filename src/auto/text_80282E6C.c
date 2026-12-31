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
    /* 0x0014 */ u8 unk_0x14[0x344 - 0x14];
    /* 0x0344 */ Vec3f unk_0x344; // velocity
    /* 0x0350 */ u8 unk_0x350[0x3B4 - 0x350];
    /* 0x03B4 */ s32 unk_0x3B4;
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 unk_0x3DC; // direction
    /* 0x03E0 */ u8 unk_0x3E0[0x3E8 - 0x3E0];
    /* 0x03E8 */ s32 unk_0x3E8; // direction
    /* 0x03EC */ u8 unk_0x3EC[0x3FF - 0x3EC];
    /* 0x03FF */ u8 unk_0x3FF;
    /* 0x0400 */ u8 unk_0x400[0x402 - 0x400];
    /* 0x0402 */ u8 unk_0x402;
    /* 0x0403 */ u8 unk_0x403[0x410 - 0x403];
    /* 0x0410 */ f32 unk_0x410;
    /* 0x0414 */ Vec3f unk_0x414;
    /* 0x0420 */ u8 unk_0x420[0x458 - 0x420];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0xBE4 - 0x459];
    /* 0x0BE4 */ s32 unk_0xBE4;
    /* 0x0BE8 */ u8 unk_0xBE8;
    /* 0x0BE9 */ u8 unk_0xBE9[0xD28 - 0xBE9];
    /* 0x0D28 */ s32 unk_0xD28;
    /* 0x0D2C */ u8 unk_0xD2C[0x1248 - 0xD2C];
    /* 0x1248 */ s32 unk_0x1248; // state
} UnkPlayer;

extern const f32 lbl_80540360; /* 0.0f */

s32 fn_8022CAF8(s32 index);
s32 fn_80230CFC(s32 index);
void fn_8023E080(s32 index, s32 arg1);
u8 fn_8023F264(s32 index);
s32 fn_80240644(UnkPlayer* player);
u8 fn_80240670(UnkPlayer* player);
u8 fn_80240808(UnkPlayer* player);
u8 fn_80243194(UnkPlayer* player, s32 otherIndex);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);

void fn_80282E6C(UnkPlayer* player) {
    s32 i;

    player->unk_0x458 = 0;
    player->unk_0x344.x = lbl_80540360;
    player->unk_0x344.y = lbl_80540360;
    player->unk_0x344.z = lbl_80540360;
    player->unk_0x414.x = lbl_80540360;
    player->unk_0x414.y = lbl_80540360;
    player->unk_0x414.z = lbl_80540360;
    player->unk_0x3FF = 0;
    player->unk_0x410 = lbl_80540360;
    player->unk_0x402 = 0;
    player->mPos.z = lbl_80540360;
    if (player->unk_0x1248 != 0x1B && player->unk_0x1248 != 3 && player->unk_0x1248 != 0x1D) {
        fn_8024F0E8(player, 0x2003A);
    }
    if (fn_80240808(player)) {
        player->unk_0x3DC = player->unk_0x3E8 = fn_80230CFC(fn_80240644(player));
    }
    if (!player->unk_0xBE8) {
        player->unk_0xBE4 = 600;
        player->unk_0xBE8 = 1;
    }
    if (!fn_80240670(player) && player->unk_0x1248 != 0xF && player->unk_0x1248 != 0x10) {
        if (player->unk_0x1248 == 0x27) {
            player->unk_0xD28 = 0;
        } else {
            player->unk_0xD28 = player->unk_0x3B4;
        }
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i) && fn_80243194(player, i) && fn_8022CAF8(i) != 4) {
                fn_8023E080(i, player->unk_0xD28);
            }
        }
    }
}
