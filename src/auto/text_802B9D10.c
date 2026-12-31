// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_802B9D10 UnkStruct_802B9D10;

typedef struct UnkStruct_802B9D10_VTable {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ void (*unk_0x30)(UnkStruct_802B9D10* self, s32, s32);
} UnkStruct_802B9D10_VTable;

struct UnkStruct_802B9D10 {
    /* 0x00 */ UnkStruct_802B9D10_VTable* vtable;
    /* 0x04 */ s32 unk_0x04; // compared with the player's fn_8023DE58
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
};

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80540B48; // 6400.0f, 80 units squared

Vec3f* fn_8023A478(s32 player);
u8 fn_8023A51C(s32 player);
s32 fn_8023DE58(s32 player);
u8 fn_8030C2A8(void* self, const Vec3f* pos);

static inline f32 getDistanceSquaredXY(const Vec3f* a, const Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return dx * dx + dy * dy;
}
