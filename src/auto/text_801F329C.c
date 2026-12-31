// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_801F329C {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 unk_0x04;
} UnkStruct_801F329C;

s32 fn_8023DE58(s32 player);

#pragma exceptions on

BOOL fn_801F329C(UnkStruct_801F329C* self, s32 player) {
    BOOL result = FALSE;
    if (fn_8023DE58(player) < 8 && self->unk_0x04 == 8) {
        result = TRUE;
    }
    return result;
}
