// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_8016AD84 {
    /* 0x000 */ u8 unk_0x000[0x1C];
    /* 0x01C */ void* unk_0x01C;
    /* 0x020 */ u8 unk_0x020[0x1CD];
    /* 0x1ED */ u8 unk_0x1ED;
} UnkStruct_8016AD84;

extern const f32 lbl_8053D944; /* 0.0f */
extern const f32 lbl_8053D950;
extern const f32 lbl_8053D958;
extern const f32 lbl_8053D960;

void fn_8016A7DC(UnkStruct_8016AD84* self, void* arg1, Vec3f* offset, s32 arg3, u8 arg4, u8 arg5, f32 arg6, f32 arg7);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_8016AD84(UnkStruct_8016AD84* self) {
    if (self->unk_0x1ED != 0) {
        Vec3f offset;

        Vec3f_set(&offset, lbl_8053D958, lbl_8053D958, lbl_8053D944);
        fn_8016A7DC(self, self->unk_0x01C, &offset, 1, 1, 1, lbl_8053D950, lbl_8053D960);
    }
}
