// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct UnkPlayer {
    /* 0x0 */ u8 unk_0x0[4];
    /* 0x4 */ s32 unk_0x4; // player index
} UnkPlayer;


u8 fn_80238548(s32 index, s32 otherIndex);
u8 fn_80272160(UnkPlayer* player, s32 otherIndex) {
    return fn_80238548(player->unk_0x4, otherIndex);
}
