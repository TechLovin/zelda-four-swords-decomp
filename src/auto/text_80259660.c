// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define PLAYER_COUNT 4

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mPlayerIdx;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x344 - 0x14];
    /* 0x0344 */ f32 unk_0x344;
    /* 0x0348 */ f32 unk_0x348;
    /* 0x034C */ f32 unk_0x34C;
    /* 0x0350 */ u8 unk_0x350[0x368 - 0x350];
    /* 0x0368 */ f32 unk_0x368;
    /* 0x036C */ f32 unk_0x36C;
    /* 0x0370 */ f32 unk_0x370;
    /* 0x0374 */ u8 unk_0x374[0x458 - 0x374];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0xB79 - 0x459];
    /* 0x0B79 */ u8 unk_0xB79;
    /* 0x0B7A */ u8 unk_0xB7A[0x1204 - 0xB7A];
    /* 0x1204 */ u8 unk_0x1204;
} UnkPlayer;

extern const f32 lbl_805400C4; /* 0.0f */
extern const f32 lbl_8054010C; /* 5.4f */

void fn_8023E690(s32 index, const Vec3f* pos);
u8 fn_80240808(UnkPlayer* player); // has a leader
u8 fn_80243194(UnkPlayer* player, s32 otherIndex);
s32 fn_802486A0(UnkPlayer* player);
u8 fn_8024B24C(UnkPlayer* player);
void fn_8024BAEC(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);
void fn_8027EB04(UnkPlayer* player);

void fn_80259660(UnkPlayer* player) {
    s32 i;

    player->unk_0x458 = 0;
    fn_8027EB04(player);
    player->unk_0x344 = lbl_805400C4;
    player->unk_0x348 = lbl_805400C4;
    player->unk_0x34C = lbl_805400C4;
    player->unk_0x34C = lbl_8054010C;
    fn_8024F0E8(player, 0x10002);
    player->unk_0x368 = lbl_805400C4;
    player->unk_0x36C = lbl_805400C4;
    player->unk_0x370 = lbl_805400C4;
    player->unk_0xB79 = 0;
    player->unk_0x1204 = 0;
    if (fn_8024B24C(player) && fn_802486A0(player) == 5 && !fn_80240808(player)) {
        for (i = 0; i < PLAYER_COUNT; i++) {
            if (fn_80243194(player, i) && i != player->mPlayerIdx) {
                fn_8023E690(i, &player->mPos);
            }
        }
        fn_8024BAEC(player);
    }
    if (fn_8024B24C(player)) {
        player->unk_0x1204 = 1;
    } else {
        player->unk_0x1204 = 0;
    }
}
