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
