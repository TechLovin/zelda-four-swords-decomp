// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct UnkStruct_803B7B90 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
    /* 0xC */ s32 unk_0xC;
} UnkStruct_803B7B90;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;


void fn_80453830(UnkStruct_803B7B90* self) {
    self->unk_0x0 = -1;
    self->unk_0x4 = -1;
    self->unk_0x8 = -1;
    self->unk_0xC = -1;
}

void fn_80453874(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}
