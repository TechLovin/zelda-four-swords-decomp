// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct UnkObject {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec2f mPosition;
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 unk_0x18[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x7B];
    /* 0x198 */ s32 unk_0x198;
} UnkObject;

extern f32 lbl_80539D40[]; /* __float_max */
extern const f32 lbl_8053F820;

extern u8 fn_801CC9B0(UnkObject* object);

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 distanceSquared(const Vec2f* a, const Vec2f* b) {
    return square(a->x - b->x) + square(a->y - b->y);
}

#pragma cplusplus on
class UnkObjectManager {
public:
    s32 getCount() const { return mCount; }
    UnkObject* get(s32 index) const { return mObjects[index]; }

    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ UnkObject* mObjects[0x400];
    /* 0x1008 */ s32 mCount;
};
#pragma cplusplus reset
