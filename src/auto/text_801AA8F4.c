// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 unk_0x234; /* countdown to the next frame */
    /* 0x238 */ u8 unk_0x238[0x240 - 0x238];
    /* 0x240 */ s32 unk_0x240; /* frame */
    /* 0x244 */ u8 unk_0x244[0x24C - 0x244];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x25C - 0x250];
    /* 0x25C */ s32 unk_0x25C; /* first frame */
    /* 0x260 */ s32 unk_0x260; /* animation */
    /* 0x264 */ u8 unk_0x264[0x2B0 - 0x264];
    /* 0x2B0 */ u8 unk_0x2B0; /* animation finished */
} UnkActor;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
