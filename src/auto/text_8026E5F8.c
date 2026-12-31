// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x324];
    /* 0x324 */ Vec2f unk_0x324;
    /* 0x32C */ u8 unk_0x32C[0xD64 - 0x32C];
    /* 0xD64 */ u8 unk_0xD64;
} UnkPlayer;

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

u8 fn_80251AEC(UnkPlayer* self, s32 state); /* requests a state change */

