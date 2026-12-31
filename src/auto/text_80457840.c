/* Functions from 0x80457840 to 0x8045787C, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_80457840 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ Vec3f* unk_0x14; // points at unk_0x38 while a source is set
    /* 0x18 */ u8 unk_0x18[0x1C];
    /* 0x34 */ Vec3f* unk_0x34;
    /* 0x38 */ Vec3f unk_0x38;
} UnkStruct_80457840;

void fn_80457840(UnkStruct_80457840* self, Vec3f* pos) {
    self->unk_0x34 = pos;
    if (pos != NULL) {
        self->unk_0x38.x = pos->x;
        self->unk_0x38.y = pos->y;
        self->unk_0x38.z = pos->z;
        self->unk_0x14 = &self->unk_0x38;
    } else {
        self->unk_0x14 = NULL;
    }
}
