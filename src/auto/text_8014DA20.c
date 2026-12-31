// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8014DA20 {
    /* 0x000 */ u8 unk_0x000[0x1A0];
    /* 0x1A0 */ u32 mType;
} UnkActor_8014DA20;

typedef struct UnkStruct_8014DA20 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ u8 unk_0x00C[0xA0 - 0xC];
    /* 0x0A0 */ s32 mId;
    /* 0x0A4 */ u8 unk_0x0A4[0x294 - 0xA4];
    /* 0x294 */ void* unk_0x294;
    /* 0x298 */ void* unk_0x298;
} UnkStruct_8014DA20;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_8013CB44(void* self, void* arg1, s32 arg2, s32 arg3, s32 arg4);
