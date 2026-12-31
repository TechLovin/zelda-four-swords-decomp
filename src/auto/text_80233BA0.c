/* Functions from 0x80233BA0 to 0x80233BC4, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    Vec2f start;
    Vec2f end;
} Rect2f;

void fn_80233BA0(Rect2f* __restrict dst, const Rect2f* __restrict src) {
    dst->start.x = src->start.x;
    dst->start.y = src->start.y;
    dst->end.x = src->end.x;
    dst->end.y = src->end.y;
}
