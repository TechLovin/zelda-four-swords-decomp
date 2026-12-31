// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80258070 {
    /* 0x000 */ u8 unk_0x0[0xB2C];
    /* 0xB2C */ s32 mTargetId;
} UnkActor_80258070;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
u8 fn_8030EA0C(void* actor);
