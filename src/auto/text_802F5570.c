// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

typedef f32 Mtx[3][4];

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
}; // size 0xC

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

struct UnkColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;

    UnkColor& operator=(const UnkColor& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
};

// Optional draw parameters of fn_802F86CC.
struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* unk_0x18;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u8 unk_0x26;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38; // 1: raise by the ground height, 2: lie on the ground
};

struct UnkGrid {
    /* 0x0 */ Vec3f points[1][65]; // one point per 8 units, [y][x]
};

struct UnkStruct_8053AB10_20 {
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

    bool hasGrid() const { return unk_0xC21C > 0; }
    f32 getGridRight() const { return unk_0x2368.x + 8.0f * unk_0x2380; }
    f32 getGridBottom() const { return unk_0x2368.y + 8.0f * unk_0x2384; }
    f32 getHeight(const Vec3f& pos) const;
};

extern "C" {
extern const f32 lbl_80541510; // 8.0f
extern const f32 lbl_80541514; // 0.125f
extern const f32 lbl_80541518; // 1.0f

void fn_800468F8(const Mtx a, const Mtx b, Mtx ab); /* PSMTXConcat */
bool fn_802F58A8(UnkStruct_8053AB10_20* self, const Vec3f* pos, Mtx* mtx);
void fn_802F5570(UnkStruct_8053AB10_20* self, const Vec3f* __restrict pos, UnkDrawParams* params, Vec3f* __restrict outPos,
                 UnkDrawParams** outParams, Mtx* mtx, UnkDrawParams* paramsBuffer);
}

// Same as fn_802F5E9C.
inline f32 UnkStruct_8053AB10_20::getHeight(const Vec3f& pos) const {
    f32 height = pos.z;

    f32 cellSize = 8.0f;

    if (hasGrid() && pos.x >= unk_0x2368.x && pos.x < unk_0x2368.x + cellSize * unk_0x2380 && pos.y >= unk_0x2368.y &&
        pos.y < unk_0x2368.y + cellSize * unk_0x2384) {
        f32 fx;
        f32 fy;
        f32 dx = pos.x - unk_0x2368.x;
        f32 dy = pos.y - unk_0x2368.y;
        s32 ix = 0.125f * dx;
        s32 iy = 0.125f * dy;

        fx = 0.125f * (dx - cellSize * ix);
        fy = 0.125f * (dy - cellSize * iy);
        const Vec3f* point = &unk_0x0100[unk_0x2388]->points[iy][ix];

        height += (1.0f - fy) * (point[0].z * (1.0f - fx) + point[1].z * fx) +
                  fy * ((1.0f - fx) * point[65].z + fx * point[66].z);
    }
    return height;
}

void fn_802F5570(UnkStruct_8053AB10_20* self, const Vec3f* __restrict pos, UnkDrawParams* params, Vec3f* __restrict outPos,
                 UnkDrawParams** outParams, Mtx* mtx, UnkDrawParams* paramsBuffer) {
    if (params == NULL || params->unk_0x38 == 2) {
        if (fn_802F58A8(self, pos, mtx)) {
            if (params != NULL) {
                *paramsBuffer = *params;
                if (paramsBuffer->unk_0x18 != NULL) {
                    fn_800468F8(*paramsBuffer->unk_0x18, *mtx, *mtx);
                }
            }
            paramsBuffer->unk_0x18 = mtx;
            *outParams = paramsBuffer;
        } else {
            *outParams = params;
        }
        outPos->x = pos->x;
        outPos->y = pos->y;
        outPos->z = pos->z;
    } else if (params->unk_0x38 == 1) {
        outPos->set(pos->x, pos->y, pos->z + self->getHeight(*pos));
        *outParams = params;
    } else {
        outPos->x = pos->x;
        outPos->y = pos->y;
        outPos->z = pos->z;
        *outParams = params;
    }
}
