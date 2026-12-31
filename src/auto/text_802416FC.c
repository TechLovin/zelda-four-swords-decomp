// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xBFC];
    /* 0x0BFC */ s32 unk_0xBFC;
    /* 0x0C00 */ u8 unk_0xC00[8];
    /* 0x0C08 */ s32 unk_0xC08;
    /* 0x0C0C */ u8 unk_0xC0C[0xD60 - 0xC0C];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_80237524(s32 index, s32 arg1);
u8 fn_80270A8C(UnkPlayer* player);

void fn_802416FC(UnkPlayer* player, s32 arg1) {
    if (player->unk_0xD60 >= 0) {
        fn_80237524(player->unk_0xD60, arg1);
        return;
    }
    if (lbl_8053AAF8->unk_0x7F == 0 && (player->unk_0xBFC <= 0 || fn_80270A8C(player))) {
        return;
    }
    player->unk_0xC08 += arg1;
    if (player->unk_0xC08 > 0x180) {
        player->unk_0xC08 = 0x180;
    }
}
