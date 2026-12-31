// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x0[0x50];
    /* 0x50 */ s32 unk_0x50;
} UnkActor;

typedef struct UnkTarget {
    /* 0x000 */ u8 unk_0x0[0x2D8];
    /* 0x2D8 */ u8 unk_0x2D8[4]; // four 0x48-byte entries, see fn_8021C468
} UnkTarget;

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
void fn_8021C468(void* self);
