// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x5FC];
    /* 0x05FC */ UnkRect mRects[80];
    /* 0x0AFC */ u8 unk_0xAFC[0xCEE - 0xAFC];
    /* 0x0CEE */ u8 unk_0xCEE;
    /* 0x0CEF */ u8 unk_0xCEF[0xDB0 - 0xCEF];
    /* 0x0DB0 */ s32 mRectIds[80]; // negative: free slot
    /* 0x0EF0 */ u8 unk_0xEF0[0x1030 - 0xEF0];
    /* 0x1030 */ s32 mRectLayers[80];
} UnkPlayer;

extern const f32 lbl_805402BC;

u8 fn_80249068(UnkPlayer* player);
void fn_8024B298(UnkPlayer* player, s32 index, Vec2f* pos);
u8 fn_8024BBB0(UnkPlayer* player);

static inline u8 isInside(const Vec2f* pos, f32 left, f32 top, f32 right, f32 bottom) {
    u8 result = FALSE;

    if (pos->x >= left && pos->y >= top && pos->x < right && pos->y < bottom) {
        result = TRUE;
    }
    return result;
}
