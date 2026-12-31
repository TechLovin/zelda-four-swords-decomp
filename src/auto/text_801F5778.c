/* Functions from 0x801F5778 to 0x801F5790, found by decomp-toolkit. */
#include "common.h"

typedef struct PSVec3f {
    __vec2x32float__ xy;
    f32 z;
} PSVec3f;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_801F577C {
    u8 unk_0x00[0xC];
    Vec3f mPos;     // 0x0C
    Vec3f mPrevPos; // 0x18
} UnkStruct_801F577C;

void fn_801F5778(void) {

}
