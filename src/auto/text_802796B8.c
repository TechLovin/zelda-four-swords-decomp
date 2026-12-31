// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkChild {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ s32 unk_0xF4;
} UnkChild;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x11E4];
    /* 0x11E4 */ s32 unk_0x11E4;
    /* 0x11E8 */ u8 unk_0x11E8[0x132C - 0x11E8];
    /* 0x132C */ UnkChild* unk_0x132C;
    /* 0x1330 */ u8 unk_0x1330[0x135C - 0x1330];
    /* 0x135C */ UnkChild* unk_0x135C;
    /* 0x1360 */ u8 unk_0x1360[0x136C - 0x1360];
    /* 0x136C */ UnkChild* unk_0x136C;
    /* 0x1370 */ UnkChild* unk_0x1370;
} UnkPlayer;

u8 fn_80240808(UnkPlayer* player); // has a leader
s32 fn_80240888(UnkPlayer* player);
s32 fn_802486A0(UnkPlayer* player);
s32 fn_80248778(UnkPlayer* player);
void fn_8024E344(UnkPlayer* player);
void fn_8024E3D8(UnkPlayer* player);
void fn_8024E46C(UnkPlayer* player);

void fn_802796B8(UnkPlayer* player) {
    UnkChild* child;

    if ((fn_802486A0(player) == 4 && fn_80240888(player) == fn_80248778(player)) ||
        (fn_802486A0(player) != 4 && !fn_80240808(player))) {
        if (player->unk_0x11E4 == 4 || player->unk_0x11E4 == 7) {
            fn_8024E46C(player);
        } else if (player->unk_0x11E4 == 5 || player->unk_0x11E4 == 8) {
            fn_8024E3D8(player);
        } else if (player->unk_0x11E4 == 6 || player->unk_0x11E4 == 9) {
            fn_8024E344(player);
        }
    }
    child = player->unk_0x132C;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        player->unk_0x132C = NULL;
    }
    child = player->unk_0x135C;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        player->unk_0x135C = NULL;
    }
    child = player->unk_0x136C;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        player->unk_0x136C = NULL;
    }
    child = player->unk_0x1370;
    if (child != NULL) {
        child->unk_0xF4 |= 1;
        child->unk_0x24 = 1;
        player->unk_0x1370 = NULL;
    }
}
