// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

u16 fn_8022461C(UnkPos* pos, s32 layer);
u8 fn_802265DC(UnkPos* pos, s32 layer, u8 arg2);

static inline u8 checkLayerPos(s32 layer, UnkPos* pos) {
    s32 type = fn_8022461C(pos, layer);

    if (type == 3 || type == 14 || type == 2) {
        return FALSE;
    }
    return fn_802265DC(pos, layer, 0);
}

#pragma cplusplus on
extern "C" bool fn_800F51D8(void* unused, s32 layer, const UnkPos& pos) {
    s32 type = fn_8022461C((UnkPos*)&pos, layer);

    if (type == 3 || type == 14 || type == 2) {
        return false;
    }
    return fn_802265DC((UnkPos*)&pos, layer, 0);
}
#pragma cplusplus reset
