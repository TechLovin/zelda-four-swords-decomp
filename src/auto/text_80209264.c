/* Functions from 0x80209264 to 0x80209280, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_80209264 {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ Vec3f unk_0xC;
    /* 0x18 */ u8 unk_0x18[0xC];
    /* 0x24 */ Vec3f unk_0x24;
} UnkStruct_80209264;

void fn_80209264(UnkStruct_80209264* self) {
    self->unk_0xC.x = self->unk_0x24.x;
    self->unk_0xC.y = self->unk_0x24.y;
    self->unk_0xC.z = self->unk_0x24.z;
}
