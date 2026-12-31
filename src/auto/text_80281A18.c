/* Functions from 0x80281A18 to 0x80281A90, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f; // size 0xC

typedef struct UnkChild {
    /* 0x00 */ u8 pad_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 pad_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 unk_0xF4; // flags
} UnkChild;

typedef struct UnkActor {
    /* 0x0000 */ u8 pad_0x0[0x344];
    /* 0x0344 */ Vec3f unk_0x344;
    /* 0x0350 */ u8 pad_0x350[0x368 - 0x350];
    /* 0x0368 */ Vec3f unk_0x368;
    /* 0x0374 */ u8 pad_0x374[0x11D4 - 0x374];
    /* 0x11D4 */ s32 unk_0x11D4;
    /* 0x11D8 */ u8 unk_0x11D8;
    /* 0x11D9 */ u8 pad_0x11D9[0x1354 - 0x11D9];
    /* 0x1354 */ UnkChild* unk_0x1354;
    /* 0x1358 */ UnkChild* unk_0x1358;
} UnkActor;

extern const f32 lbl_80540360; /* 0.0f */

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}
