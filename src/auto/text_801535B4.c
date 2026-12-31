// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec2f start;
    Vec2f end;
} Rect2f;

typedef struct {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct {
    u8 unk_0x0[0x114];
    s32 unk_0x114;
} UnkStruct_80154510;

extern SinCosEntry lbl_8052EBC0[];

f32 fn_801544FC(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

s32 fn_80154510(UnkStruct_80154510* self) {
    return self->unk_0x114;
}

void fn_80154518(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_801546E4(void) {

}
