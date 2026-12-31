// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_801CF144 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f unk_0x0C;
} UnkStruct_801CF144;

extern const f32 lbl_8053EFC4;
extern const f32 lbl_8053EFF0;

u8 fn_801CCB1C(Vec3f* pos, s32 arg1);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

BOOL fn_801CF144(UnkStruct_801CF144* self) {
    Vec3f pos;
    BOOL result = FALSE;

    Vec3f_set(&pos, self->unk_0x0C.x, self->unk_0x0C.y - self->unk_0x0C.z - lbl_8053EFF0, lbl_8053EFC4);
    if (fn_801CCB1C(&pos, self->unk_0x04)) {
        result = TRUE;
    }
    return result;
}
