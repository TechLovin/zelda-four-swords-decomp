// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0; /* size = 0x8 */

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkClass_8029E888 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ s32 mTileIndex;
    /* 0x24 */ u16 mTile;
} UnkClass_8029E888;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[0x82 - 0x7F];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8029E888* lbl_8053AC98;
extern const f32 lbl_80540780; /* 16.0f, the size of a tile */
extern const f32 lbl_80540784; /* 0.0f */

s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
u8 fn_8022C8EC(s32 player);
void fn_80230FD0(s32 index, s32 arg1);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);
s32 fn_802D4C10(void* self, s32 layer, u16 index);
void* fn_802D6A9C(void);
void fn_802D782C(void* self, u8 value);
void fn_802D7D00(void* self, s32 layer, s32 index, u8 value);
s32 fn_802F9908(void* self, s32 layer, s32 index);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);
u8 fn_80303750(s32 player);

static inline void Vec2_set(UnkVec2_80226AE0* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline u8 isPlayerBitSet(s32 index) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) != 0;
}

static inline void writeTile(s32 layer, s32 index, s32 tile) {
    fn_802D782C(fn_802D6A9C(), 1);
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile);
}

static inline void setTileAt(s32 index, s32 layer, s32 tile) {
    s32 slot;

    writeTile(layer, index, tile);
    slot = fn_802D4C10(fn_802D6A9C(), layer, index);
    if (slot != -1) {
        fn_802D7D00(fn_802D6A9C(), layer, slot, 1);
    }
}

/* the same code as fn_802A3948 */
static inline void setTile(UnkClass_8029E888* self, const Vec3f* pos, s32 layer, s32 tile) {
    UnkVec2_80226AE0 tilePos;
    s32 slot;
    s32 index;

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

BOOL fn_8029E508(UnkClass_8029E888* self, const UnkVec2_80226AE0* pos, s32 player, u32 layerNo) {
    s32 layer = layerNo;
    UnkVec2_80226AE0 tilePos;
    Vec3f effectPos;
    BOOL found;
    s32 i;
    UnkClass_8029E888* controller;

    Vec2_set(&tilePos, pos->x, pos->y);
    self->mTileIndex = fn_80226BC4(&tilePos, layer);
    self->mTile = fn_802F9908(lbl_8053AB10->unk_0x20, layer, self->mTileIndex);
    Vec3f_copy(&effectPos, fn_8023E724(player));
    if (self->mTile == 0x19C || self->mTile == 0x19D) {
        found = FALSE;
        if (lbl_8053AAF8->unk_0x7E == 1) {
            for (i = 0; i < 4; i++) {
                if (isPlayerBitSet(i) == TRUE && fn_8023F264(i) == TRUE && fn_80303750(i) == TRUE &&
                    fn_8022C8EC(i) == TRUE) {
                    found = TRUE;
                }
            }
        } else if (fn_80303750(0) == TRUE && fn_8022C8EC(0) == TRUE) {
            found = TRUE;
        }
        if (!found) {
            if (self->mTile == 0x19D) {
                setTileAt(self->mTileIndex, layer, 0x19F);
                effectPos.x = pos->x - lbl_80540780;
                effectPos.y = pos->y;
                effectPos.z = lbl_80540784;
                controller = lbl_8053AC98;
                setTile(controller, &effectPos, layer, 0x19E);
            } else {
                setTileAt(self->mTileIndex, layer, 0x19E);
                effectPos.x = lbl_80540780 + pos->x;
                effectPos.y = pos->y;
                effectPos.z = lbl_80540784;
                controller = lbl_8053AC98;
                setTile(controller, &effectPos, layer, 0x19F);
            }
            fn_80230FD0(player, 0x30007);
        } else {
            fn_80230FD0(player, 0x30017);
        }
        return TRUE;
    }
    return FALSE;
}
