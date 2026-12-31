// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 pad_0x0[0xC9C];
    /* 0x0C9C */ s32 unk_0xC9C; /* countdown */
    /* 0x0CA0 */ u8 pad_0xCA0[0xD74 - 0xCA0];
    /* 0x0D74 */ s32 unk_0xD74; /* countdown */
    /* 0x0D78 */ u8 pad_0xD78[0x1174 - 0xD78];
    /* 0x1174 */ u8 unk_0x1174;
} UnkPlayer;

u8 fn_80240808(UnkPlayer* player); // has a leader
s32 fn_802486A0(UnkPlayer* player);
void fn_8026022C(UnkPlayer* player);
u8 fn_802604CC(UnkPlayer* player);
u8 fn_80260C08(UnkPlayer* player);

void fn_80261480(UnkPlayer* player) {
    if (player->unk_0xC9C > 0) {
        return;
    }
    if (player->unk_0xD74 != 0) {
        return;
    }
    if (fn_80240808(player) && fn_802486A0(player) == 5) {
        return;
    }

    if (fn_80260C08(player)) {
        player->unk_0xD74 = 3;
        player->unk_0x1174 = 1;
    } else if (fn_802604CC(player)) {
        player->unk_0xD74 = 3;
        player->unk_0x1174 = 1;
    } else {
        fn_8026022C(player);
    }
}
