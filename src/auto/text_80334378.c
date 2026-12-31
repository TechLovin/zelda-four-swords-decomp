// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkScene_80334378 {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ f32 unk_0xCC; /* left of layer 0's box */
    /* 0xD0 */ f32 unk_0xD0; /* top of layer 0's box */
} UnkScene_80334378;

typedef struct UnkActor_80334378 {
    /* 0x00 */ u8 unk_0x00[0x90];
    /* 0x90 */ u32 mParams;
} UnkActor_80334378;

extern const f32 lbl_80541F70; /* 0.0f */
extern const f32 lbl_80541F74; /* 8.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
UnkScene_80334378* fn_802D6A9C(void);
void fn_801F349C(void* self, s32 layer, const Vec3f* pos);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

/* center of the tile at (x, y) in the box that starts at (left, top) */
static inline void getTileCenter(Vec3f* pos, u32 x, u32 y, f32 left, f32 top) {
    f32 offsetX = x;
    f32 offsetY = y;

    Vec3f_set(pos, lbl_80541F74 + (offsetX + left), lbl_80541F74 + (offsetY + top), lbl_80541F70);
}

s32 fn_80334378(void* self) {
    s32 id = -1;

    while (TRUE) {
        UnkActor_80334378* actor;

        id = fn_801F78F4(fn_801F856C(), 'WARP', id);
        if (id < 0) {
            break;
        }
        actor = fn_801F666C(fn_801F856C(), id);
        if (actor != NULL) {
            u32 params = actor->mParams;

            if ((u8)params == 7) {
                s32 layer = (params >> 24) & 7;
                f32 left;
                f32 top;
                u32 offsetX;
                u32 offsetY;
                f32 x;
                f32 y;
                Vec3f pos;

                if (layer == 0) {
                    UnkScene_80334378* scene = fn_802D6A9C();
                    left = scene->unk_0xCC;
                    top = scene->unk_0xD0;
                } else {
                    layer += 7;
                    left = top = lbl_80541F70;
                }
                offsetX = ((params >> 16) & 0x3F) * 8;
                offsetY = ((params >> 8) & 0x3F) * 8;
                x = offsetX;
                y = offsetY;
                Vec3f_set(&pos, lbl_80541F74 + (x + left), lbl_80541F74 + (y + top), lbl_80541F70);
                fn_801F349C(self, layer, &pos);
                break;
            }
        }
    }
    return id;
}
