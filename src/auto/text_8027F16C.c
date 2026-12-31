// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x1201];
    /* 0x1201 */ u8 unk_0x1201;
} UnkPlayer;

u8 fn_80240808(UnkPlayer* player); // has a leader
u8 fn_80245FEC(UnkPlayer* player);
void fn_802416FC(UnkPlayer* player, s32 amount); // adds to unk_0xC08, up to 0x180

void fn_8027F16C(UnkPlayer* player) {
    if (!fn_80240808(player) && !fn_80245FEC(player) && player->unk_0x1201 != 1) {
        fn_802416FC(player, 0x180);
    }
}
