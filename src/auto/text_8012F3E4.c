// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_8012F3E4 {
    u8 pad_0x0[0x1A0];
    u32 unk_0x1A0;  /* four-character actor type */
} UnkActor_8012F3E4;

typedef struct UnkActorList_8012F3E4 {
    s32 count;
    s32 ids[1];
} UnkActorList_8012F3E4;

