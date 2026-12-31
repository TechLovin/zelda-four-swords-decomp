// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct UnkBF0 {
    u8 unk_0x0[0x98];
    u8 unk_0x98;
} UnkBF0;
typedef struct UnkPlayer {
    u8 unk_0x0[0xBF0];
    UnkBF0* unk_0xBF0;
} UnkPlayer;


void fn_8026942C(UnkBF0* arg0);
void fn_8024B298(UnkPlayer* player) {
    fn_8026942C(player->unk_0xBF0);
}
