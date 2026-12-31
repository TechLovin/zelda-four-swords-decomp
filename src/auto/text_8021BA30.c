// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8021BA30 {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4; /* random, 30 to 120 */
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC; /* random, 10 to 30 */
    /* 0x10 */ s16 unk_0x10;
} UnkStruct_8021BA30; // size 0x14

s32 fn_801CD664(s32 max); /* random integer in [0, max) */

void fn_8021BA30(UnkStruct_8021BA30* self, s16 arg1) {
    self->unk_0x0 = 0;
    self->unk_0x4 = fn_801CD664(91) + 30;
    self->unk_0x8 = 0;
    self->unk_0xC = fn_801CD664(21) + 10;
    self->unk_0x10 = arg1;
}
