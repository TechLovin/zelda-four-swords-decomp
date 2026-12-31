// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803C92B8 {
    /* 0x00 */ u8 unk_0x0[0xB0];
    /* 0xB0 */ s32 unk_0xB0; /* countdown, -1 once it has ended */
} UnkStruct_803C92B8;

extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AF80;

u32 fn_80309C4C(void* self, u32 mask, s32 count);
void fn_803C0018(UnkStruct_803C92B8* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);

