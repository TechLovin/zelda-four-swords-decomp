// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x000[0x90];
    /* 0x090 */ u32 unk_0x90; // spawn parameters
    /* 0x094 */ u8 pad_0x094[0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234; // player index
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240; // leader of the player, or the player itself
} UnkActor;

