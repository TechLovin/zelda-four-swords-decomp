// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801281A4 {
    /* 0x000 */ u8 pad_0x0[0x1A0];
    /* 0x1A0 */ u32 unk_0x1A0; // actor type
} UnkActor_801281A4;

typedef struct UnkActorList_801281A4 {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 ids[1]; // actor ids, real length unknown
} UnkActorList_801281A4;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_80126A4C(UnkActor_801281A4* self, u32 state);
