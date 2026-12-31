// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVector {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ s32* begin;
    /* 0x8 */ s32* end;
} UnkVector;

s32* fn_801188E0(UnkVector* self, s32* pos, const s32* value);

void fn_801188B8(UnkVector* self, const s32* value) {
    fn_801188E0(self, self->end, value);
}
