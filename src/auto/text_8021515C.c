/* Functions from 0x8021515C to 0x80215184, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f; // size 0xC

typedef struct UnkSource {
    u8 unk_0x0[0x4];
    Vec3f unk_0x4;
    u8 unk_0x10;
} UnkSource;

typedef struct UnkDest {
    u8 unk_0x0[0x18];
    Vec3f unk_0x18;
} UnkDest;

void fn_8021515C(UnkSource* self, void* arg1, UnkDest* dest) {
    if (self->unk_0x10 == 0) {
        dest->unk_0x18.x = self->unk_0x4.x;
        dest->unk_0x18.y = self->unk_0x4.y;
        dest->unk_0x18.z = self->unk_0x4.z;
    }
}
