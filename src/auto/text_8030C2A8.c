// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Camera_8030C2A8 {
    u8 pad_0x0[0x144];
    u32 mLeft;   // 0x144
    u32 mTop;    // 0x148
    u32 mRight;  // 0x14C
    u32 mBottom; // 0x150
} Camera_8030C2A8;

extern void fn_8030C5F0(Camera_8030C2A8* self, const Vec3f* pos, u8 arg2, u8 arg3, Vec3f* out);

BOOL fn_8030C2A8(Camera_8030C2A8* self, const Vec3f* pos) {
    Vec3f screenPos;

    fn_8030C5F0(self, pos, 1, 0, &screenPos);
    return screenPos.x >= self->mLeft + 14 && screenPos.x < self->mRight - 14 &&
           screenPos.y >= self->mTop + 14 && screenPos.y < self->mBottom - 14;
}
