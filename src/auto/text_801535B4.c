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

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    return t * (to - from) + from;
}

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
    Vec2f_Set(center, Lerp(rect->end.x, rect->start.x, 0.5f), Lerp(rect->end.y, rect->start.y, 0.5f));
}

void fn_8015457C(Vec2f* dst, Vec2f* src) {
    f32 x = src->x;
    f32 y = src->y;

    dst->x = x;
    dst->y = y;
}

void fn_80154590(Rect2f* rect, f32 startX, f32 startY, f32 endX, f32 endY) {
    rect->start.x = startX;
    rect->start.y = startY;
    rect->end.x = endX;
    rect->end.y = endY;
}

void fn_801545A4(Vec3f* dst, Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

s32 fn_801545E0(UnkStruct_801545E0* self) {
    return self->unk_0x9C;
}

void fn_801546BC(Vec3f* vec) {
    vec->x = vec->y = vec->z = 0.0f;
}

void fn_801546D0(Vec3f* dst, Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(__vec2x32float__*)&src->x;
    dst->z = src->z;
}

void fn_801546E4(void) {

}

void fn_801546E8(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

