// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect; // size 0x10

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkActor_8035A860 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect mRect; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ s16 mAngle;
    /* 0x232 */ u8 unk_0x232[0x244 - 0x232];
    /* 0x244 */ u8 unk_0x244;
} UnkActor_8035A860;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8054286C;     /* 0.0f */
extern const f32 lbl_80542874;
extern const f32 lbl_80542878;
extern const f32 lbl_805428C4;     /* 0.3f */

Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_8022BE24(s32 player, const Vec3f* scale);

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline f32 sins(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 coss(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline u8 isInside(const Vec3f* pos, f32 left, f32 top, f32 right, f32 bottom) {
    u8 result = FALSE;

    if (pos->x >= left && pos->y >= top && pos->x < right && pos->y < bottom) {
        result = TRUE;
    }
    return result;
}

static inline BOOL isInsideMargin(const Rect* rect, const Vec3f* pos, f32 margin) {
    f32 left = rect->left;
    f32 top = rect->top;
    f32 right = rect->right;
    f32 bottom = rect->bottom;

    left += margin;
    right -= margin;
    return isInside(pos, left, top, right, bottom) != 0;
}

/* Widens by up to 0.3, more at high speed and for short actors. */
static inline f32 getStretch(const UnkActor_8035A860* self, f32 speed) {
    f32 stretch = lbl_805428C4 * fabsf(sins(self->mAngle));

    stretch *= fabsf(speed) / (self->mRect.bottom * fabsf(coss(self->mAngle)));
    if (stretch > lbl_805428C4) {
        stretch = lbl_805428C4;
    }
    return stretch;
}

void fn_8035A860(UnkActor_8035A860* self, s32 player, f32 speed) {
    Vec3f scale;
    Vec3f pos;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    BOOL inside;

    Vec3f_copy(&pos, fn_8023E724(player));
    Vec3f_subFrom(&pos, &self->mPos);
    pos.z = lbl_8054286C;

    left = self->mRect.left;
    top = self->mRect.top;
    right = self->mRect.right;
    bottom = self->mRect.bottom;
    left += lbl_80542874;
    right -= lbl_80542874;
    inside = isInside(&pos, left, top, right, bottom) != 0;
    if (inside) {
        f32 stretch = lbl_805428C4 * fabsf(sins(self->mAngle)) *
                      (fabsf(speed) / (self->mRect.bottom * fabsf(coss(self->mAngle))));
        f32 size;

        if (stretch > lbl_805428C4) {
            stretch = lbl_805428C4;
        }
        if (self->unk_0x244 == 0) {
            if (self->mAngle * speed >= lbl_8054286C) {
                size = lbl_80542878 - stretch;
            } else {
                size = lbl_80542878 + stretch;
            }
        } else {
            if (self->mAngle * speed >= lbl_8054286C) {
                size = lbl_80542878 + stretch;
            } else {
                size = lbl_80542878 - stretch;
            }
        }
        Vec3f_set(&scale, size, lbl_80542878, size);
        fn_8022BE24(player, &scale);
    }
}
