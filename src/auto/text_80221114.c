// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_80221114 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f unk_0x0C;
} UnkStruct_80221114;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053FE78; /* 0.0f */

u8 fn_8030C210(void* self, Vec3f* pos);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_80221114(UnkStruct_80221114* arg0) {
    Vec3f pos;

    Vec3f_set(&pos, arg0->unk_0x0C.x, arg0->unk_0x0C.y, lbl_8053FE78);
    fn_8030C210(lbl_8053AB10->unk_0x24, &pos);
}
