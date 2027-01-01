// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

#define GXWGFifo (*(volatile f32*)0xCC008000)

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */

void fn_8005C24C(s32 type, s32 fmt, u16 count); /* GXBegin */

static inline f32 sinShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 cosShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

static inline f32 rotateX(f32 x, f32 y, u16 angle) {
    return x * cosShort(angle) - y * sinShort(angle);
}

static inline f32 rotateY(f32 x, f32 y, u16 angle) {
    return x * sinShort(angle) + y * cosShort(angle);
}

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo = x;
    GXWGFifo = y;
    GXWGFifo = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo = s;
    GXWGFifo = t;
}

/* one corner of the sprite: offset turned by angle around the centre */
static inline void drawCorner(f32 centerX, f32 centerY, f32 offsetX, f32 offsetY, f32 z, s16 angle, f32 s, f32 t) {
    f32 cos = cosShort(angle);
    f32 sin = sinShort(angle);

    GXPosition3f32(centerX + (offsetX * cos - offsetY * sin), z + (centerY + (offsetX * sin + offsetY * cos)), z);
    GXTexCoord2f32(s, t);
}

static inline void drawQuad(f32 centerX, f32 centerY, f32 x0, f32 y0, f32 x1, f32 y1, f32 z, s16 angle, f32 s0, f32 t0, f32 s1, f32 t1) {
    fn_8005C24C(0x80, 0, 4); /* GX_QUADS */
    drawCorner(centerX, centerY, x0, y0, z, angle, s0, t0);
    drawCorner(centerX, centerY, x1, y0, z, angle, s1, t0);
    drawCorner(centerX, centerY, x1, y1, z, angle, s1, t1);
    drawCorner(centerX, centerY, x0, y1, z, angle, s0, t1);
}

void fn_801EA108(void* self, const Vec2f* pos, s16 angle, f32 z) {
    f32 x;
    f32 y;
    f32 left = 0.0f;
    f32 right = 1.0f;
    f32 offsetX = 2.0f;
    f32 offsetY = left;
    s32 rotation;

    if (angle < 0) {
        f32 temp = left;

        offsetY = -left;
        left = right;
        right = temp;
        offsetX = -offsetX;
    }
    rotation = -angle;
    x = pos->x + rotateX(offsetX, offsetY, rotation);
    y = pos->y + rotateY(offsetX, offsetY, rotation);

    fn_8005C24C(0x80, 0, 4); /* GX_QUADS */
    drawCorner(x, y, -4.0f, -4.0f, z, rotation, left, 0.0f);
    drawCorner(x, y, 4.0f, -4.0f, z, rotation, right, 0.0f);
    drawCorner(x, y, 4.0f, 4.0f, z, rotation, right, 1.0f);
    drawCorner(x, y, -4.0f, 4.0f, z, rotation, left, 1.0f);
}
