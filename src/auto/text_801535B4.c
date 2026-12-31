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

typedef struct {
    u8 unk_0x0[0x9C];
    s32 unk_0x9C;
} UnkStruct_801545E0;

extern SinCosEntry lbl_8052EBC0[];

static inline void Vec2f_Set(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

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

void fn_80154528(Rect2f* rect, Vec2f* center) {
    f32 y;
    f32 x;

    x = 0.5f * (rect->start.x - rect->end.x) + rect->end.x;
    y = 0.5f * (rect->start.y - rect->end.y) + rect->end.y;
    center->x = x;
    center->y = y;
}

void fn_80154590(Rect2f* rect, f32 startX, f32 startY, f32 endX, f32 endY) {
    rect->start.x = startX;
    rect->start.y = startY;
    rect->end.x = endX;
    rect->end.y = endY;
}

void fn_801545A4(Vec3f* dst, Vec3f* src) {
    f32 x = src->x;
    f32 y = src->y;
    f32 z = src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void fn_801546E4(void) {

}
