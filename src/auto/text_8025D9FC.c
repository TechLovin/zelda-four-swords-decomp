// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkChild_8025D9FC {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_8025D9FC;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xBA8];
    /* 0x0BA8 */ s32 unk_0xBA8;
    /* 0x0BAC */ s32 unk_0xBAC;
    /* 0x0BB0 */ u8 unk_0xBB0[0x138];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0x677];
    /* 0x1360 */ UnkChild_8025D9FC* unk_0x1360;
    /* 0x1364 */ UnkChild_8025D9FC* unk_0x1364;
    /* 0x1368 */ UnkChild_8025D9FC* unk_0x1368;
} UnkPlayer;

s32 fn_8026FC20(UnkPlayer* player);

static inline void UnkChild_release(UnkChild_8025D9FC* child) {
    child->unk_0xF4 |= 1;
    child->unk_0x24 = 1;
}

void fn_8025D9FC(UnkPlayer* player) {
    if (player->unk_0x1360 != NULL) {
        UnkChild_release(player->unk_0x1360);
        player->unk_0x1360 = NULL;
    }
    if (player->unk_0x1368 != NULL) {
        UnkChild_release(player->unk_0x1368);
        player->unk_0x1368 = NULL;
    }
    if (player->unk_0x1364 != NULL) {
        UnkChild_release(player->unk_0x1364);
        player->unk_0x1364 = NULL;
    }
    if (player->unk_0xBAC > 0 || fn_8026FC20(player) > 0) {
        player->unk_0xCE8 = 0;
    }
    player->unk_0xBAC = 0;
    player->unk_0xBA8 = 0;
}
