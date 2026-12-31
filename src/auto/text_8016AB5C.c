// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_8016AB5C {
    /* 0x000 */ u8 unk_0x000[0xC0];
    /* 0x0C0 */ void* unk_0x0C0;
    /* 0x0C4 */ u8 unk_0x0C4[0x114];
    /* 0x1D8 */ s32 unk_0x1D8;
} UnkStruct_8016AB5C;

extern const f32 lbl_8053D93C;
extern const f32 lbl_8053D944; /* 0.0f */
extern const f32 lbl_8053D958;
extern const f32 lbl_8053D95C;

void fn_8016A7DC(UnkStruct_8016AB5C* self, void* arg1, Vec3f* offset, s32 arg3, u8 arg4, u8 arg5, f32 arg6, f32 arg7);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_8016AB5C(UnkStruct_8016AB5C* arg0) {
    Vec3f offset;

    if (arg0->unk_0x1D8 > 0) {
        Vec3f_set(&offset, lbl_8053D958, lbl_8053D958, lbl_8053D944);
        fn_8016A7DC(arg0, arg0->unk_0x0C0, &offset, 1, 1, 1, lbl_8053D93C, lbl_8053D95C);
    }
}
