// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

typedef struct UnkStruct_802B21AC {
    /* 0x000 */ u8 pad_0x000[0x27C];
    /* 0x27C */ u8 unk_0x27C;
} UnkStruct_802B21AC;

u8 fn_801F15BC(void* self, s32 layer, UnkPos* pos);

BOOL fn_802B21AC(UnkStruct_802B21AC* self, s32 layer, UnkPos* pos) {
    u8 result = fn_801F15BC(self, layer, pos);

    if (!result) {
        self->unk_0x27C = 0;
    }
    return result;
}
