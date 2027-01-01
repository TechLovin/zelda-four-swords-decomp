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
extern const UnkVec2_80226AE0 lbl_8046C508[4]; // one tile right, left, down, up

s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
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

/* the same code as fn_8029E928 */
static inline void setTile(UnkClass_8029E888* self, const UnkVec2_80226AE0* pos, s32 layer, u16 tile) {
    UnkVec2_80226AE0 tilePos;
    s32 index;
    s32 slot;

    Vec2_set(&tilePos, pos->x, pos->y);
    self->mTileIndex = fn_80226BC4(&tilePos, layer & 0xFE);
    index = self->mTileIndex;
    fn_802D782C(fn_802D6A9C(), 1);
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile);
    slot = fn_802D4C10(fn_802D6A9C(), layer, self->mTileIndex);
    if (slot != -1) {
        fn_802D7D00(fn_802D6A9C(), layer, slot, 1);
    }
}

void fn_8029E9EC(UnkClass_8029E888* self, const UnkVec2_80226AE0* pos, u32 layerNo, u16 tile, s32 isFixed, u8 direction) {
    s32 layer = layerNo;
    UnkVec2_80226AE0 tilePos;

    Vec2_set(&tilePos, pos->x, pos->y);
    self->mTileIndex = fn_80226BC4(&tilePos, layer);
    self->mTile = fn_802F9908(lbl_8053AB10->unk_0x20, layer, self->mTileIndex);

    if (isFixed == 0) {
        if ((tile >= 0x21 && tile <= 0x25) || tile == 0x26 || tile == 0x27 || tile == 0x36 || tile == 0x37) {
            UnkVec2_80226AE0 nextPos;
            UnkVec2_80226AE0 setPos;
            UnkClass_8029E888* controller;
            u16 newTile;
            s32 index;
            s32 slot;

            Vec2_set(&nextPos, pos->x + lbl_8046C508[direction].x, pos->y + lbl_8046C508[direction].y);
            self->mTileIndex = fn_80226BC4(&nextPos, layer);
            self->mTile = fn_802F9908(lbl_8053AB10->unk_0x20, layer, self->mTileIndex);

            newTile = self->mTile;
            controller = lbl_8053AC98;
            Vec2_set(&setPos, pos->x, pos->y);
            controller->mTileIndex = fn_80226BC4(&setPos, layer & 0xFE);
            index = controller->mTileIndex;
            fn_802D782C(fn_802D6A9C(), 1);
            fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, newTile);
            slot = fn_802D4C10(fn_802D6A9C(), layer, controller->mTileIndex);
            if (slot != -1) {
                fn_802D7D00(fn_802D6A9C(), layer, slot, 1);
            }
        } else {
            UnkVec2_80226AE0 setPos;
            UnkClass_8029E888* controller = lbl_8053AC98;
            s32 index;
            s32 slot;

            Vec2_set(&setPos, pos->x, pos->y);
            controller->mTileIndex = fn_80226BC4(&setPos, layer & 0xFE);
            index = controller->mTileIndex;
            fn_802D782C(fn_802D6A9C(), 1);
            fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile);
            slot = fn_802D4C10(fn_802D6A9C(), layer, controller->mTileIndex);
            if (slot != -1) {
                fn_802D7D00(fn_802D6A9C(), layer, slot, 1);
            }
        }
    } else {
        setTile(lbl_8053AC98, pos, layer, tile);
    }
}
