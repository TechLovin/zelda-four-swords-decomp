// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkTarget_8025F5CC {
    /* 0x000 */ u8 pad_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkTarget_8025F5CC;

typedef struct UnkActor_8025F5CC {
    /* 0x000 */ u8 pad_0x000[0xD64];
    /* 0xD64 */ u8 unk_0xD64;
    /* 0xD68 */ s32 unk_0xD68; /* actor id, -1 = none */
    /* 0xD6C */ u32 unk_0xD6C; /* four-character code, 'NULL' = none */
} UnkActor_8025F5CC;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

