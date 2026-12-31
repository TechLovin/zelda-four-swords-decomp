// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_8016A9EC {
    /* 0x000 */ u8 unk_0x000[0xEC];
    /* 0x0EC */ void* unk_0x0EC;
    /* 0x0F0 */ u8 unk_0x0F0[0xED];
    /* 0x1DD */ u8 unk_0x1DD;
} UnkStruct_8016A9EC;

extern const f32 lbl_8053D940; /* 0.5f */
extern const f32 lbl_8053D944;
extern const f32 lbl_8053D958;
extern const f32 lbl_8053D95C;

void fn_8016A7DC(UnkStruct_8016A9EC* self, void* arg1, Vec3f* offset, s32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_8016A9EC(UnkStruct_8016A9EC* self) {
    Vec3f offset;

    if (self->unk_0x1DD != 0) {
        Vec3f_set(&offset, lbl_8053D958, lbl_8053D958, lbl_8053D944);
        fn_8016A7DC(self, self->unk_0x0EC, &offset, -1, lbl_8053D940, lbl_8053D95C, 1, 1);
    }
}
