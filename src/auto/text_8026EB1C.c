// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x3DC];
    /* 0x3DC */ s32 unk_0x3DC; // direction
} UnkPlayer;

typedef struct UnkPlayerState {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ UnkPlayer* unk_0x4;
} UnkPlayerState;

u8 fn_80250D30(UnkPlayer* player);
