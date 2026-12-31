// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_8010B284 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
} UnkActor_8010B284;

extern const f32 lbl_8053C45C; /* 40.0f */
extern const f32 lbl_8053C460; /* 16.0f */

void fn_801CD150(const Vec3f* src, Vec3f* dst);
s32 fn_80226850(Vec3f* pos, s32 layer); /* the tile at a position */
s32 fn_8023DE58(s32 player);            /* the player's layer */
Vec3f* fn_8023E724(s32 player);         /* the player's position */

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

BOOL fn_8010B284(UnkActor_8010B284* self) {
    Vec3f playerPos;
    Vec3f pos;
    s32 i;

    Vec3f_copy(&pos, &self->mPos);
    for (i = 0; i < 4; i++) {
        f32 range;
        s32 j;
        u8 blocked;

        Vec3f_copy(&playerPos, fn_8023E724(i));
        if (self->mLayer == 8 && fn_8023DE58(i) == 0) {
            fn_801CD150(&playerPos, &playerPos);
        }

        if (self->mPos.y > playerPos.y) {
            continue;
        }
        range = lbl_8053C45C;
        if (self->mPos.x - range > playerPos.x || playerPos.x > range + self->mPos.x) {
            continue;
        }

        blocked = FALSE;
        for (j = 1; j <= 24; j++) {
            u16 tile;

            pos.y = lbl_8053C460 * j + self->mPos.y;
            if (pos.y >= playerPos.y) {
                break;
            }
            tile = fn_80226850(&pos, self->mLayer);
            if (tile >= 999 || (tile >= 0x250 && tile <= 0x26F)) {
                blocked = TRUE;
                break;
            }
        }
        return !blocked;
    }
    return FALSE;
}
