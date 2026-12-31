/* Functions from 0x80316E34 to 0x80316E74, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_80316E34 {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ Vec3f unk_0x10;
} UnkStruct_80316E34;

s32 fn_80316E34(UnkStruct_80316E34* self) {
    if (self->unk_0x4 >= 0) {
        return self->unk_0x0;
    }
    return -1;
}
