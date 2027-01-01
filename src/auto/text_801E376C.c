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

typedef struct Rectf {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rectf; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ Rectf unk_0xCC; // layers 0-7
    /* 0xDC */ Rectf unk_0xDC; // layers 8 and up
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x80 - 0x18];
    /* 0x080 */ Rectf mBox; /* relative to the position */
    /* 0x090 */ u8 unk_0x090[0x230 - 0x90];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; /* state */
    /* 0x24C */ u8 unk_0x24C[0x264 - 0x24C];
    /* 0x264 */ Vec3f mHitNormal;
    /* 0x270 */ u8 unk_0x270[0x5D8 - 0x270];
    /* 0x5D8 */ s32 unk_0x5D8; /* layer */
    /* 0x5DC */ u8 unk_0x5DC[0x5E0 - 0x5DC];
    /* 0x5E0 */ f32 unk_0x5E0; /* left */
    /* 0x5E4 */ f32 unk_0x5E4; /* top */
    /* 0x5E8 */ u8 unk_0x5E8;  /* width, in units of 16 */
    /* 0x5E9 */ u8 unk_0x5E9;  /* height, in units of 16 */
} UnkActor;

extern s32 lbl_80539D44[]; // __float_epsilon
#define FLT_EPSILON (*(f32*)lbl_80539D44)

extern const f32 lbl_8053F530; /* 0.0f */
extern const f32 lbl_8053F534; /* 32.0f */
extern const f32 lbl_8053F538; /* 0.5f */
extern const f32 lbl_8053F53C; /* 3.0f */

u8 fn_801CD2F8(s32 layer);
UnkScene* fn_802D6A9C(void);
BOOL fn_801CC29C(const Rectf* bounds, const Rectf* inner, Vec2f* offset);

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F530) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053F538 * guess * (lbl_8053F53C - x * (guess * guess));
}

static inline void Vec2f_Scale(Vec2f* v, f32 scale) {
    v->x *= scale;
    v->y *= scale;
}

static inline f32 Vec2f_LengthSq(const Vec2f* v) {
    return v->x * v->x + v->y * v->y;
}

static inline void Vec2f_Normalize(Vec2f* v) {
    f32 lengthSq = Vec2f_LengthSq(v);

    if (lengthSq <= lbl_8053F534 * FLT_EPSILON) {
        return;
    }
    Vec2f_Scale(v, invSqrt(lengthSq));
}

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Rectf_Set(Rectf* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

/* see fn_801E3A4C */
static inline u8 isActiveState(const UnkActor* self) {
    u8 result = TRUE;

    switch (self->unk_0x248) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
            result = FALSE;
            break;
    }
    return result;
}

/* inlined fn_801E4618 */
static inline void getArea(const UnkActor* self, Rectf* result, u8 useOwnArea) {
    if (useOwnArea) {
        Rectf_Set(result, self->unk_0x5E0, self->unk_0x5E4, self->unk_0x5E0 + self->unk_0x5E8 * 16.0f,
                  self->unk_0x5E4 + self->unk_0x5E9 * 16.0f);
    } else {
        s32 layer = self->unk_0x5D8;
        UnkScene* scene = fn_802D6A9C();
        const Rectf* box = layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;

        if (self->unk_0x230 & 0x2000) {
            Rectf_Set(result, 160.0f + box->left, 80.0f + box->top, box->right - 160.0f, box->bottom - 112.0f);
        } else {
            Rectf_Set(result, 80.0f + box->left, 128.0f + box->top, box->right - 80.0f, box->bottom - 96.0f);
        }
    }
}

/* inlined fn_801E44CC: moves pos so that the actor's box stays inside bounds */
static inline BOOL keepInside(const UnkActor* self, const Rectf* bounds, Vec3f* pos, Vec3f* direction) {
    Rectf box;
    Vec2f offset;
    BOOL isOutside;

    box.left = self->mBox.left;
    box.top = self->mBox.top;
    box.right = self->mBox.right;
    box.bottom = self->mBox.bottom;
    box.left += pos->x;
    box.top += pos->y;
    box.right += pos->x;
    box.bottom += pos->y;
    isOutside = fn_801CC29C(bounds, &box, &offset);
    pos->x += offset.x;
    pos->y += offset.y;
    if (direction != NULL) {
        Vec2f_Normalize(&offset);
        Vec3f_Set(direction, offset.x, offset.y, lbl_8053F530);
    }
    return isOutside;
}

u8 fn_801E376C(UnkActor* self) {
    BOOL result = FALSE;

    if (isActiveState(self) && !(self->unk_0x230 & 0x1000) && !(self->unk_0x230 & 0x2000) &&
        self->mBox.right - self->mBox.left > lbl_8053F530 && self->mBox.bottom - self->mBox.top > lbl_8053F530) {
        Rectf area;

        getArea(self, &area, fn_801CD2F8(self->mLayer));
        result = keepInside(self, &area, &self->mPos, &self->mHitNormal);
    }
    return result;
}
