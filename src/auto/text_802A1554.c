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

typedef struct UnkScene {
    /* 0x000 */ u8 unk_0x000[0x170];
    /* 0x170 */ u8 unk_0x170;
} UnkScene;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const u16 lbl_8046CB88[0x400];

u16 fn_8022461C(const UnkVec2_80226AE0* pos, s32 layer);
s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
UnkScene* fn_802D6A9C(void);
s32 fn_802F9908(void* self, s32 layer, s32 index);

static inline void Vec2_set(UnkVec2_80226AE0* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}
