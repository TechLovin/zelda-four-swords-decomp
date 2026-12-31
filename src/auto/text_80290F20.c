// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkChild_80290F20 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_80290F20;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 index;
    /* 0x0008 */ u8 unk_0x8[0x1324];
    /* 0x132C */ UnkChild_80290F20* unk_0x132C;
    /* 0x1330 */ u8 unk_0x1330[0x2C];
    /* 0x135C */ UnkChild_80290F20* unk_0x135C;
} UnkPlayer;

s32 fn_802486A0(UnkPlayer* player);
u8 fn_80240808(UnkPlayer* player); // has a leader
void fn_80238244(s32 index);

void fn_80290F20(UnkPlayer* player) {
    UnkChild_80290F20* child;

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
    if (fn_802486A0(player) != 4 && fn_80240808(player)) {
        fn_80238244(player->index);
    }
}
