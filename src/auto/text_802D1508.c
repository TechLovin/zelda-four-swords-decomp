// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802D1508 {
    /* 0x000 */ u8 unk_0x0[0x248];
    /* 0x248 */ s32 unk_0x248; // countdown, set to 0x78 by fn_801F132C
} UnkStruct_802D1508;

extern u8 fn_801F132C(UnkStruct_802D1508* self, s32 arg1, s32 arg2, s32* timer);

u8 fn_802D1508(UnkStruct_802D1508* self, s32 arg1, s32 arg2) {
    return fn_801F132C(self, arg1, arg2, &self->unk_0x248);
}
