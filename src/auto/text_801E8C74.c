// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x2A8 - 0x70];
    /* 0x2A8 */ s32 unk_0x2A8; // bit n set: unk_0x2B0[n] is valid
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD; // number of points
    /* 0x2B0 */ Vec2f unk_0x2B0[32];
    /* 0x3B0 */ u8 unk_0x3B0;
    /* 0x3B4 */ f32 unk_0x3B4;
    /* 0x3B8 */ s32 unk_0x3B8; // actor id
    /* 0x3BC */ s16 unk_0x3BC; // angle
} UnkActor;

extern f32 lbl_80534C00[]; // atan table

extern const f32 lbl_8053F5FC; // 0.0f
extern const f32 lbl_8053F604;
extern const f32 lbl_8053F608; // 32768.0f / 3.1415927f

f32 fn_80093340(const f32* table, f32 y, f32 x);        // atan2, in radians
f32 fn_801CD6D8(f32 p0, f32 p1, f32 p2, f32 p3, f32 t); // Catmull-Rom spline
void fn_801E9C00(s16 angle, Vec2f* out);

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053F608;
}

// Angle from a point a little way into a segment of the curve to the actor. The curve's end points count twice.
static inline s16 getCurveAngle(UnkActor* self, s32 segment) {
    f32 x3, y3;
    f32 x0, y0;
    f32 x1, y1;
    f32 x2, y2;
    f32 x, y;
    f32 dx, dy;

    x1 = self->unk_0x2B0[segment].x;
    y1 = self->unk_0x2B0[segment].y;
    x2 = self->unk_0x2B0[segment + 1].x;
    y2 = self->unk_0x2B0[segment + 1].y;
    if (segment == 0) {
        x0 = x1;
        y0 = y1;
    } else {
        x0 = self->unk_0x2B0[segment - 1].x;
        y0 = self->unk_0x2B0[segment - 1].y;
    }
    if (segment == self->unk_0x2AD - 2) {
        x3 = x2;
        y3 = y2;
    } else {
        x3 = self->unk_0x2B0[segment + 2].x;
        y3 = self->unk_0x2B0[segment + 2].y;
    }
    y = fn_801CD6D8(y0, y1, y2, y3, lbl_8053F604);
    x = fn_801CD6D8(x0, x1, x2, x3, lbl_8053F604);

    dx = self->mPos.x;
    dy = self->mPos.y;
    dx -= x;
    dy -= y;
    return atan2Angle(dx, dy);
}

void fn_801E8C74(UnkActor* self, s32 id) {
    Vec2f offset;
    f32 x3, y3;
    f32 x0, y0;
    f32 x1, y1;
    f32 x2, y2;
    f32 x, y;
    f32 dx, dy;
    s32 segment;
    u8 valid;
    s32 i;

    self->unk_0x3B8 = id;
    self->unk_0x2AD = 0;
    valid = TRUE;
    for (i = 0; i < 32; i++) {
        if (self->unk_0x2A8 & (1 << i)) {
            if (valid) {
                self->unk_0x2AD++;
            }
        } else {
            valid = FALSE;
        }
    }

    Vec3f_set(&self->mPos, self->unk_0x2B0[0].x, self->unk_0x2B0[0].y, lbl_8053F5FC);

    // A point a little way into the first segment; the curve's end points count twice.
    segment = 0;
    x1 = self->unk_0x2B0[segment].x;
    y1 = self->unk_0x2B0[segment].y;
    x2 = self->unk_0x2B0[segment + 1].x;
    y2 = self->unk_0x2B0[segment + 1].y;
    if (segment == 0) {
        x0 = x1;
        y0 = y1;
    } else {
        x0 = self->unk_0x2B0[segment - 1].x;
        y0 = self->unk_0x2B0[segment - 1].y;
    }
    if (segment == self->unk_0x2AD - 2) {
        x3 = x2;
        y3 = y2;
    } else {
        x3 = self->unk_0x2B0[segment + 2].x;
        y3 = self->unk_0x2B0[segment + 2].y;
    }
    y = fn_801CD6D8(y0, y1, y2, y3, lbl_8053F604);
    x = fn_801CD6D8(x0, x1, x2, x3, lbl_8053F604);

    dx = self->mPos.x;
    dy = self->mPos.y;
    dx -= x;
    dy -= y;
    self->unk_0x3BC = atan2Angle(dx, dy);
    fn_801E9C00(self->unk_0x3BC, &offset);
    self->unk_0x060.left += offset.x;
    self->unk_0x060.top += offset.y;
    self->unk_0x060.right += offset.x;
    self->unk_0x060.bottom += offset.y;
}
