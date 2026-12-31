// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0; /* size = 0x8 */

typedef struct UnkClass_8029E888 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ s32 mTileIndex;
    /* 0x24 */ u16 mTile;
} UnkClass_8029E888;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
s32 fn_802F9908(void* self, s32 layer, s32 index);
s32 fn_802A0800(UnkClass_8029E888* self, s32 player, s32 layer);

static inline void Vec2_set(UnkVec2_80226AE0* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

s32 fn_802A01F0(UnkClass_8029E888* self, const UnkVec2_80226AE0* __restrict pos, s32 player, s32 layer) {
    f32 y = pos->y;
    f32 x = pos->x;
    UnkVec2_80226AE0 tilePos;
    s32 result;

    tilePos.y = y;
    tilePos.x = x;
    self->mTileIndex = fn_80226BC4(&tilePos, layer);
    self->mTile = fn_802F9908(lbl_8053AB10->unk_0x20, layer, self->mTileIndex);

    result = 0;
    switch (self->mTile) {
    case 0x16:
    case 0x17:
        result = fn_802A0800(self, player, layer);
        break;
    case 0x71:
        result = 1;
        break;
    }
    return result;
}
