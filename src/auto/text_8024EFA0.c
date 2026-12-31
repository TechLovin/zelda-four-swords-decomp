// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 pad_0x0[0xD60];
    /* 0x0D60 */ s32 unk_0xD60;
    /* 0x0D64 */ u8 pad_0xD64[0x11DC - 0xD64];
    /* 0x11DC */ s32 unk_0x11DC;
    /* 0x11E0 */ u8 unk_0x11E0;
} UnkPlayer;

s32 fn_80230E1C(s32 index, s32 arg1);

s32 fn_8024EFA0(UnkPlayer* player, s32 arg1) {
    if (player->unk_0xD60 >= 0) {
        return fn_80230E1C(player->unk_0xD60, arg1);
    }
    if (player->unk_0x11DC == 0) {
        player->unk_0x11DC = 0x70;
        player->unk_0x11E0 = arg1;
        return 1;
    }
    return 0;
}
