// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_80271098 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
} UnkStruct_80271098;

u8 fn_80238548(s32 index, s32 arg1, f32* pos, s32 arg3);

#pragma exceptions on
u8 fn_80271098(UnkStruct_80271098* self, f32* pos) {
    return fn_80238548(self->unk_0x4, 0, pos, 13);
}
#pragma exceptions reset
