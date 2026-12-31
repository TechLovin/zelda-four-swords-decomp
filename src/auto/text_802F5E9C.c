// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkGrid {
    /* 0x0 */ Vec3f points[1][65]; // one point per 8 units, [y][x]
} UnkGrid;

typedef struct UnkStruct_8053AB10_20 {
    /* 0x0000 */ u8 unk_0x0000[0x100];
    /* 0x0100 */ UnkGrid* unk_0x0100[2]; // indexed by unk_0x2388, the real count is unknown
    /* 0x0108 */ u8 unk_0x0108[0x2368 - 0x108];
    /* 0x2368 */ Vec3f unk_0x2368; // the grid's origin
    /* 0x2374 */ Vec3f unk_0x2374;
    /* 0x2380 */ s32 unk_0x2380; // cells in x
    /* 0x2384 */ s32 unk_0x2384; // cells in y
    /* 0x2388 */ s32 unk_0x2388;
    /* 0x238C */ u8 unk_0x238C[0xC21C - 0x238C];
    /* 0xC21C */ s32 unk_0xC21C;
} UnkStruct_8053AB10_20;

static inline const Vec3f* getGridPoint(const UnkStruct_8053AB10_20* self, s32 x, s32 y) {
    return &self->unk_0x0100[self->unk_0x2388]->points[y][x];
}

f32 fn_802F5E9C(UnkStruct_8053AB10_20* self, const Vec3f* pos) {
    f32 height = pos->z;

    if (self->unk_0xC21C <= 0) {
        return height;
    }
    if (pos->x >= self->unk_0x2368.x && pos->x < 8.0f * self->unk_0x2380 + self->unk_0x2368.x &&
        pos->y >= self->unk_0x2368.y && pos->y < 8.0f * self->unk_0x2384 + self->unk_0x2368.y) {
        f32 dx = pos->x - self->unk_0x2368.x;
        f32 dy = pos->y - self->unk_0x2368.y;
        s32 ix = 0.125f * dx;
        s32 iy = 0.125f * dy;
        const Vec3f* point = &self->unk_0x0100[self->unk_0x2388]->points[0][ix + iy * 65];
        f32 fx = 0.125f * (dx - 8.0f * ix);
        f32 fy = 0.125f * (dy - 8.0f * iy);

        height += (1.0f - fy) * (point[0].z * (1.0f - fx) + point[1].z * fx) +
                  fy * ((1.0f - fx) * point[65].z + fx * point[66].z);
    }
    return height;
}
