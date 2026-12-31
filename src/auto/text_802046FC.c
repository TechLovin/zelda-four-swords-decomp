// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec2f {
    Vec2f(f32 x, f32 y) : x(x), y(y) {}

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// See text_80204638.c
struct SlotTable {
    /* 0x00 */ u8 unk_0x0;
    /* 0x04 */ void* unk_0x4[10][2]; // actors
    /* 0x54 */ s32 unk_0x54;         // number of positions
    /* 0x58 */ Vec3f unk_0x58[10];
}; // size 0xD0

extern "C" {
extern f32 lbl_80539D40[]; // __float_max
extern const f32 lbl_8053F838; // 20.0f
extern const f32 lbl_8053F83C;

u8 fn_801CB85C(const Vec3f* center, const Vec3f* prevPos, Vec2f* pos, f32 radius, f32 distance);
}

static inline f32 square(f32 x) {
    return x * x;
}

static inline s32 getCount(const SlotTable* table) { return table->unk_0x54; }

static inline s32 findNearest(const SlotTable* table, const Vec3f* pos) {
    s32 nearest = 0;

    if (getCount(table) > 1) {
        f32 minDistance = lbl_80539D40[0];
        for (s32 i = 0; i < getCount(table); i++) {
            f32 distance = square(table->unk_0x58[i].x - pos->x) + square(table->unk_0x58[i].y - pos->y);
            if (distance < minDistance) {
                minDistance = distance;
                nearest = i;
            }
        }
    }
    return nearest;
}

static inline s32 findNearest(const Vec3f* positions, s32 count, const Vec3f* pos) {
    s32 nearest = 0;

    if (count > 1) {
        f32 minDistance = lbl_80539D40[0];
        for (s32 i = 0; i < count; i++) {
            f32 distance = square(positions[i].x - pos->x) + square(positions[i].y - pos->y);
            if (distance < minDistance) {
                minDistance = distance;
                nearest = i;
            }
        }
    }
    return nearest;
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" u8 fn_802046FC(SlotTable* table, const Vec3f* prevPos, Vec3f* pos) {
    if (table->unk_0x54 >= 10) {
        return false;
    }

    u8 moved = false;
    if (table->unk_0x54 >= 1) {
        Vec2f newPos(pos->x, pos->y);
        s32 count = getCount(table);
        s32 nearest = findNearest(table->unk_0x58, count, pos);

        moved = fn_801CB85C(&table->unk_0x58[nearest], prevPos, &newPos, lbl_8053F838, lbl_8053F83C);
        if (moved) {
            pos->x = newPos.x;
            pos->y = newPos.y;
        }
    }

    Vec3f* slot = &table->unk_0x58[table->unk_0x54];
    slot->x = pos->x;
    slot->y = pos->y;
    slot->z = pos->z;
    table->unk_0x54++;
    return moved;
}
#pragma cplusplus reset
