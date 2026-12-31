// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80121764 {
    /* 0x000 */ u8 pad_0x0[0x11C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 pad_0x11D[0x1A0 - 0x11D];
    /* 0x1A0 */ u32 unk_0x1A0; // actor type
} UnkActor_80121764;

typedef struct UnkStruct_80121764 {
    /* 0x000 */ u8 pad_0x0[0x332];
    /* 0x332 */ u8 unk_0x332;
    /* 0x333 */ u8 pad_0x333[0x360 - 0x333];
    /* 0x360 */ s32 count;
    /* 0x364 */ s32 ids[1]; // actor ids, real length unknown
} UnkStruct_80121764;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
