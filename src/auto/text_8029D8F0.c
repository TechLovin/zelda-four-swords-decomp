// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0; /* size = 0x8 */

typedef struct UnkRect_80226AE0 {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect_80226AE0; /* size = 0x10 */

typedef struct UnkStruct_802D6A9C {
    /* 0x00 */ u8 unk_0x0[0xCC];
    /* 0xCC */ UnkRect_80226AE0 unk_0xCC; // layers 0-7
    /* 0xDC */ UnkRect_80226AE0 unk_0xDC; // layers 8 and up
} UnkStruct_802D6A9C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const u16 lbl_8046C528[3][5][4]; // 4x4 tiles, the last row is unused
extern const u16 lbl_8046C5A0[][5][4];

UnkStruct_802D6A9C* fn_802D6A9C(void);
void fn_802D782C(void* self, u8 value);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);

// Index of the tile below, in the next screen at the edge of this one.
static inline s32 getBelowIndex(s32 index) {
    s32 below = index + 0x10;

    if ((index & 0x100) != (below & 0x100)) {
        below = index + 0x110;
    }
    return below;
}

static inline void setTile(s32 layer, s32 index, u16 tile) {
    fn_802D782C(fn_802D6A9C(), 1);
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile);
}
