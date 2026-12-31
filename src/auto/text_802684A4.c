/* Functions from 0x802684A4 to 0x802685D4, found by decomp-toolkit. */
#include "common.h"

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x5FC];
    /* 0x05FC */ TBox2 unk_0x5FC[80];
    /* 0x0AFC */ u8 unk_0xAFC[0xDB0 - 0xAFC];
    /* 0x0DB0 */ s32 unk_0xDB0[80]; // negative: free slot
    /* 0x0EF0 */ s32 unk_0xEF0[80]; // copy of unk_0xDB0, set when a position is inside the box
    /* 0x1030 */ s32 unk_0x1030[80]; // layer of each box
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_802684A4(UnkPlayer* player, const Vec3f* pos, s32 layer) {
    s32 i;

    for (i = 0; i < 80; i++) {
        if (player->unk_0xDB0[i] >= 0 && layer == player->unk_0x1030[i] && player->unk_0x5FC[i].isInside(*pos)) {
            player->unk_0xEF0[i] = player->unk_0xDB0[i];
            return TRUE;
        }
    }
    return FALSE;
}
#pragma cplusplus reset
