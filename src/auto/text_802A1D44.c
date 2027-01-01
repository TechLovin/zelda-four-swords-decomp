// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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
extern UnkClass_8029E888* lbl_8053AC98;

s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
void fn_80230FD0(s32 index, s32 arg1);
u8 fn_802A3164(UnkClass_8029E888* self, const UnkVec2_80226AE0* pos, s32 player, s32 layer);
s32 fn_802D4C10(void* self, s32 layer, u16 index);
void* fn_802D6A9C(void);
void fn_802D782C(void* self, u8 value);
void fn_802D7D00(void* self, s32 layer, s32 index, u8 value);
s32 fn_802F9908(void* self, s32 layer, s32 index);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);

static inline void Vec2_set(UnkVec2_80226AE0* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void writeTile(s32 layer, s32 index, s32 tile) {
    fn_802D782C(fn_802D6A9C(), 1);
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile);
}

static inline void updateSlot(s32 layer, s32 slot) {
    if (slot != -1) {
        fn_802D7D00(fn_802D6A9C(), layer, slot, 1);
    }
}

/* the same code as fn_8029E928 */
static inline void setTile(UnkClass_8029E888* self, const UnkVec2_80226AE0* pos, s32 layer, s32 tile) {
    UnkVec2_80226AE0 tilePos;

    Vec2_set(&tilePos, pos->x, pos->y);
    self->mTileIndex = fn_80226BC4(&tilePos, layer & 0xFE);
    writeTile(layer, self->mTileIndex, tile);
    updateSlot(layer, fn_802D4C10(fn_802D6A9C(), layer, self->mTileIndex));
}

BOOL fn_802A1D44(UnkClass_8029E888* self, const UnkVec2_80226AE0* pos, s32 player, s32 layer) {
    BOOL result;
    UnkVec2_80226AE0 tilePos;

    Vec2_set(&tilePos, pos->x, pos->y);
    self->mTileIndex = fn_80226BC4(&tilePos, layer);
    self->mTile = fn_802F9908(lbl_8053AB10->unk_0x20, layer, self->mTileIndex);
    result = TRUE;
    if (self->mTile == 0x76) {
        setTile(lbl_8053AC98, pos, layer, 0x77);
        fn_80230FD0(player, 0x20026);
    } else if (self->mTile == 0x3A) {
        setTile(lbl_8053AC98, pos, layer, 0x3B);
        fn_80230FD0(player, 0x20026);
    } else if (self->mTile == 0x3F) {
        setTile(lbl_8053AC98, pos, layer, 0x3E);
        fn_80230FD0(player, 0x20026);
    } else if (self->mTile == 0x90) {
        setTile(lbl_8053AC98, pos, layer, 0x91);
        fn_80230FD0(player, 0x50013);
    } else if (self->mTile == 0x91 || self->mTile == 0x22E) {
        setTile(lbl_8053AC98, pos, layer, 0x92);
        fn_80230FD0(player, 0x50012);
    } else if (!fn_802A3164(self, pos, player, layer)) {
        result = FALSE;
    }
    return result;
}
