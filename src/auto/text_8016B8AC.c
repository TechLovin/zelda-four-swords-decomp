// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_8016B8AC {
    /* 0x000 */ u8 unk_0x000[0x34];
    /* 0x034 */ void* unk_0x034;
    /* 0x038 */ u8 unk_0x038[0x193];
    /* 0x1CB */ u8 unk_0x1CB;
    /* 0x1CC */ u8 unk_0x1CC[0x18];
    /* 0x1E4 */ f32 unk_0x1E4;
} UnkStruct_8016B8AC;

extern const f32 lbl_8053D93C;
extern const f32 lbl_8053D944; /* 0.0f */
extern const f32 lbl_8053D958;
extern const f32 lbl_8053D988;

void fn_8016A7DC(UnkStruct_8016B8AC* self, void* arg1, Vec3f* offset, s32 arg3, u8 arg4, u8 arg5, f32 arg6, f32 arg7);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_8016B8AC(UnkStruct_8016B8AC* self) {
    if (self->unk_0x1CB != 0) {
        Vec3f offset;

        Vec3f_set(&offset, lbl_8053D958, lbl_8053D958 + self->unk_0x1E4, lbl_8053D944);
        fn_8016A7DC(self, self->unk_0x034, &offset, 1, 1, 0, lbl_8053D93C, lbl_8053D988);
    }
}
