// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_80248FF0 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor_80248FF0;

typedef struct UnkPlayer_80248FF0 {
    /* 0x0000 */ u8 unk_0x0000[0x11F0];
    /* 0x11F0 */ s32 unk_0x11F0;
    /* 0x11F4 */ u8 unk_0x11F4[0x121F - 0x11F4];
    /* 0x121F */ u8 unk_0x121F;
    /* 0x1220 */ u8 unk_0x1220[0x1230 - 0x1220];
    /* 0x1230 */ s32 unk_0x1230; /* actor id, -1 if none */
} UnkPlayer_80248FF0;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

#pragma exceptions on
