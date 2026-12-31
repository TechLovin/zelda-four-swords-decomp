// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0; /* size = 0x8 */

typedef struct UnkClass_802A3884 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ s32 mTileIndex;
} UnkClass_802A3884;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

#pragma cplusplus on
class UnkVec2 {
public:
    UnkVec2(const UnkVec2& other) : x(other.x), y(other.y) {}

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;

s32 fn_80226BC4(UnkVec2 pos, s32 layer);
s32 fn_802D4C10(void* self, s32 layer, u16 index);
void* fn_802D6A9C(void);
void fn_802D782C(void* self, u8 value);
void fn_802D7D00(void* self, s32 layer, s32 index, u8 value);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);
}

extern "C" void fn_802A3884(UnkClass_802A3884* self, UnkVec2 pos, s32 unused, s32 layer, s32 tile) {
    s32 index;

    self->mTileIndex = fn_80226BC4(pos, layer & 0xFE);
    index = self->mTileIndex;
    fn_802D782C(fn_802D6A9C(), 1);
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile);
    index = fn_802D4C10(fn_802D6A9C(), layer, self->mTileIndex);
    if (index != -1) {
        fn_802D7D00(fn_802D6A9C(), layer, index, 0);
    }
}
#pragma cplusplus reset
