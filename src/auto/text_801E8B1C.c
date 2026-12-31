// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_8053AC40;
extern s8 lbl_8053AC44;
extern const f32 lbl_8053F5F8; /* -256.0f */
extern const f32 lbl_8053F5FC; /* 0.0f */
extern const f32 lbl_8053F600; /* 1.0f */
extern const f32 lbl_8053F60C; /* 0.5f */
extern const f32 lbl_8053F620; /* -0.5f */
extern const f32 lbl_8053F624; /* 2.0f */
extern const f32 lbl_8053F628; /* 4.0f */

static inline f32 sinShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 cosShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

/* The two points at either side of a line's joint. */
static inline void drawJoint(f32 posX, f32 posY, f32 offsetX, f32 offsetY, f32 z, f32 t) {
    GXPosition3f32(posX + offsetX, z + (posY + offsetY), z);
    GXTexCoord2f32(lbl_8053F600, t);
    offsetX = -offsetX;
    offsetY = -offsetY;
    GXPosition3f32(posX + offsetX, z + (posY + offsetY), z);
    GXTexCoord2f32(lbl_8053F5FC, t);
}

static inline s16 roundToShort(f32 value) {
    return (s32)(value + (value > lbl_8053F5FC ? lbl_8053F60C : lbl_8053F620));
}

#pragma exceptions on
void fn_801E8B1C(void* self, Vec2f* pos, s16 angle, s16 nextAngle, f32 length, f32 width) {
    s16 diff;
    s16 rotation;
    f32 posX;
    f32 posY;
    f32 x;
    f32 scale;
    f32 y;
    f32 cos;
    f32 sin;
    f32 z;
    f32 t;
    f32 offsetX;
    f32 offsetY;

    if (!lbl_8053AC44) {
        lbl_8053AC44 = 1;
        lbl_8053AC40 = lbl_8053F5F8;
    }

    diff = roundToShort(lbl_8053F60C * ((u16)angle + (u16)nextAngle)) - angle;
    t = length * (lbl_8053F600 / (lbl_8053F628 * width));
    x = sinShort(angle);
    y = cosShort(angle);
    scale = lbl_8053F624 * (lbl_8053F600 / cosShort(diff));
    rotation = -(s16)(diff - 0x4000);
    offsetX = x * cosShort(rotation) - y * sinShort(rotation);
    offsetY = x * sinShort(rotation) + y * cosShort(rotation);
    x = offsetX * scale;
    y = offsetY * scale;
    posX = pos->x;
    posY = pos->y;
    z = lbl_8053AC40;

    GXPosition3f32(posX + x, z + (posY + y), z);
    GXTexCoord2f32(lbl_8053F600, t);
    x = -x;
    y = -y;
    GXPosition3f32(posX + x, z + (posY + y), z);
    GXTexCoord2f32(lbl_8053F5FC, t);
}
#pragma exceptions reset
