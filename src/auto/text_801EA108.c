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

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline f32 rotateX(f32 x, f32 y, s16 angle) {
    return x * cosShort(angle) - y * sinShort(angle);
}

static inline f32 rotateY(f32 x, f32 y, s16 angle) {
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
    f32 rotatedY;
    f32 rotatedX;
    f32 cos = cosShort(angle);
    f32 sin = sinShort(angle);

    rotatedX = offsetX * cos - offsetY * sin;
    rotatedY = offsetX * sin + offsetY * cos;
    GXPosition3f32(centerX + rotatedX, z + (centerY + rotatedY), z);
    GXTexCoord2f32(s, t);
}

extern const f32 lbl_8053F660; /* 0.0f */
extern const f32 lbl_8053F664; /* 4.0f */
extern const f32 lbl_8053F668; /* 1.0f */
extern const f32 lbl_8053F66C; /* 2.0f */
extern const f32 lbl_8053F670; /* -4.0f */
void fn_801EA108(void* self, const Vec2f* pos, s16 angle, f32 z) {
    f32 x;
    f32 y;
    f32 left = lbl_8053F660;
    f32 right = lbl_8053F668;
    f32 offsetY = left;
    f32 rotatedX;
    f32 offsetX = lbl_8053F66C;
    f32 cos;
    f32 sin;
    f32 cornerY;
    f32 cornerX;
    f32 y0;
    f32 x0;
    f32 y1;
    f32 x1;

    if (angle < 0) {
        f32 temp = left;

        offsetY = -left;
        left = right;
        right = temp;
        offsetX = -offsetX;
    }
    sin = lbl_8052EBC0[(u16)-angle >> 5].sin;
    cos = lbl_8052EBC0[(u16)-angle >> 5].cos;
    rotatedX = offsetX * cos - offsetY * sin;
    offsetY = offsetX * sin + offsetY * cos;
    y = pos->y + offsetY;
    x = pos->x + rotatedX;

    fn_8005C24C(0x80, 0, 4); /* GX_QUADS */
    x0 = lbl_8053F670;
    y0 = lbl_8053F670;
    x1 = lbl_8053F664;
    y1 = lbl_8053F664;

    cornerY = y + rotateY(x0, y0, -angle);
    cornerX = x + rotateX(x0, y0, -angle);
    GXPosition3f32(cornerX, z + cornerY, z);
    GXTexCoord2f32(left, lbl_8053F660);

    cornerY = y + rotateY(x1, y0, -angle);
    cornerX = x + rotateX(x1, y0, -angle);
    GXPosition3f32(cornerX, z + cornerY, z);
    GXTexCoord2f32(right, lbl_8053F660);

    cornerY = y + rotateY(x1, y1, -angle);
    cornerX = x + rotateX(x1, y1, -angle);
    GXPosition3f32(cornerX, z + cornerY, z);
    GXTexCoord2f32(right, lbl_8053F668);

    cornerY = y + rotateY(x0, y1, -angle);
    cornerX = x + rotateX(x0, y1, -angle);
    GXPosition3f32(cornerX, z + cornerY, z);
    GXTexCoord2f32(left, lbl_8053F668);
}
