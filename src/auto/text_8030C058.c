/* Functions from 0x8030C058 to 0x8030C2A8, found by decomp-toolkit. */
#include "common.h"

#pragma cplusplus on

struct Vec3f {
    void set(const Vec3f& other) { set(other.x, other.y, other.z); }
    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

// two opposite corners
struct UnkRect {
    /* 0x0 */ Vec2f unk_0x0;
    /* 0x8 */ Vec2f unk_0x8;
}; // size 0x10

extern "C" const f32 lbl_805416C8; // 0.0f

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(f32 x, f32 y) const { return x >= x0 && y >= y0 && x < x1 && y < y1; }
    bool isInside(const Vec2f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }
    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

// constructor fn_8030E718, destructor fn_8030E6D0
struct UnkStruct_8030E718 {
    bool addPosition(const Vec2f& pos, f32 z) {
        f32 y;
        f32 x;
        s32 count = unk_0x7F0;
        bool added = false;

        x = pos.x;
        y = pos.y;
        if (count < 128) {
            if (unk_0x154.isInside(x, y)) {
                Vec3f* dest = &unk_0x1F0[count];

                dest->set(x, y, z);
                unk_0x7F0++;
                added = true;
            }
        }
        return added;
    }

    /* 0x000 */ u8 unk_0x000[0x154];
    /* 0x154 */ TBox2 unk_0x154;
    /* 0x164 */ u8 unk_0x164[0x1F0 - 0x164];
    /* 0x1F0 */ Vec3f unk_0x1F0[128];
    /* 0x7F0 */ s32 unk_0x7F0; // number of positions in unk_0x1F0
};

extern "C" u8 fn_8030C058(UnkStruct_8030E718* self, const UnkRect* rect) {
    BOOL added = FALSE;

    if (self->unk_0x7F0 + 1 < 128) {
        if (self->unk_0x154.isInside(rect->unk_0x0) && self->unk_0x154.isInside(rect->unk_0x8)) {
            self->addPosition(rect->unk_0x0, lbl_805416C8);
            self->addPosition(rect->unk_0x8, lbl_805416C8);
            added = TRUE;
        }
    }
    return added;
}

extern "C" u8 fn_8030C210(UnkStruct_8030E718* self, const Vec3f* pos) {
    s32 count = self->unk_0x7F0;
    BOOL added = FALSE;

    if (count < 128) {
        if (self->unk_0x154.isInside(pos->x, pos->y)) {
            Vec3f* dest = &self->unk_0x1F0[count];

            dest->set(pos->x, pos->y, pos->z);
            self->unk_0x7F0++;
            added = TRUE;
        }
    }
    return added;
}
