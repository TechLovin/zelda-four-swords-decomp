// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ void* unk_0x0C; /* emitter manager */
} UnkStruct_8053AB10_0x28;

typedef struct UnkStruct_80362634 {
    /* 0x000 */ u8 unk_0x000[0x300];
    /* 0x300 */ void* unk_0x300; /* emitter */
} UnkStruct_80362634;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(void* manager, void* emitter);
