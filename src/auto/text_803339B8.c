// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor {
    u8 unk_0x000[0x23C];
    s32 unk_0x23C;
    s32 mDirection; // 0x240, 0: up, 1: down, 2: left, 3: right
} UnkActor;

u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

BOOL fn_803339B8(UnkActor* self, s32 layer, Vec3f src) {
    Vec3f pos;
    s32 type;

    Vec3f_copy(&pos, &src);
    switch (self->mDirection) {
        case 0:
            if (self->unk_0x23C != 0) {
                pos.y -= 32.0f;
            } else {
                pos.y -= 32.0f;
            }
            break;
        case 1:
            if (self->unk_0x23C != 0) {
                pos.y += 32.0f;
            } else {
                pos.y += 32.0f;
            }
            break;
        case 2:
            if (self->unk_0x23C != 0) {
                pos.x -= 32.0f;
            } else {
                pos.x -= 32.0f;
            }
            break;
        case 3:
            if (self->unk_0x23C != 0) {
                pos.x += 32.0f;
            } else {
                pos.x += 32.0f;
            }
            break;
    }

    type = fn_8022461C(&pos, layer);
    switch (self->mDirection) {
        case 0:
            if (type == 0x41) {
                return TRUE;
            }
            break;
        case 1:
            if (type == 0x40) {
                return TRUE;
            }
            break;
        case 2:
            if (type == 0x43) {
                return TRUE;
            }
            break;
        case 3:
            if (type == 0x42) {
                return TRUE;
            }
            break;
    }
    return FALSE;
}
