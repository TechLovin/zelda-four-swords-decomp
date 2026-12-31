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

typedef struct {
    __vec2x32float__ xy;
    f32 z;
} PSVec3f;

extern SinCosEntry lbl_8052EBC0[];

#pragma cplusplus on
struct TVec2f {
    TVec2f() {}
    TVec2f& operator=(const TVec2f& other) {
        x = other.x;
        y = other.y;
        return *this;
    }

    f32 x;
    f32 y;
};

struct TVec3f {
    TVec3f() {}

    f32 x;
    f32 y;
    f32 z;
};

struct TBox2f {
    TBox2f() {}

    TVec2f start;
    TVec2f end;
};
#pragma cplusplus reset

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
    f32 x1 = rect->end.x;
    f32 y1 = rect->end.y;
    f32 y0 = rect->start.y;
    f32 x0 = rect->start.x;

    center->x = 0.5f * (x0 - x1) + x1;
    center->y = 0.5f * (y0 - y1) + y1;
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

void fn_801545A4(Vec3f* dst, const Vec3f* src) {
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

void fn_801546D0(PSVec3f* __restrict dst, const PSVec3f* __restrict src) {
    dst->xy = src->xy;
    dst->z = src->z;
}

void fn_801546E4(void) {

}

void fn_801546E8(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

#pragma cplusplus on
extern "C" void fn_801546F4(Rect2f* __restrict dst, const Rect2f* __restrict src) {
    dst->start.x = src->start.x;
    dst->start.y = src->start.y;
    dst->end.x = src->end.x;
    dst->end.y = src->end.y;
}
#pragma cplusplus reset
