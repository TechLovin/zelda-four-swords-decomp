// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkBF0 {
    u8 unk_0x0[0x98];
    u8 unk_0x98;
} UnkBF0;

typedef struct UnkPlayer {
    u8 unk_0x0[0xBF0];
    UnkBF0* unk_0xBF0;
} UnkPlayer;

void fn_80269420(UnkBF0* arg0);

void fn_8024B274(UnkPlayer* player) {
    fn_80269420(player->unk_0xBF0);
}
