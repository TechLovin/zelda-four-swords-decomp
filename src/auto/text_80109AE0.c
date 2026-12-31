// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} Rect;

typedef struct {
    /* 0x000 */ u8 unk_0x0[4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x104];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053C3E0;
extern const f32 lbl_8053C3EC;
extern const f32 lbl_8053C3F0;
extern const f32 lbl_8053C400;
extern const f32 lbl_8053C410;
extern const f32 lbl_8053C414;
extern const f32 lbl_8053C418;

void* fn_801F856C(void);
s32 fn_801F7A08(void* manager, u32 type);
void* fn_801F666C(void* manager, s32 id);
void fn_801F31C4(UnkActor* actor, Rect* rect);

static inline void Vec3f_Copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline void Vec2f_Set(f32* v, f32 x, f32 y) {
    v[0] = x;
    v[1] = y;
}

static inline void Rect_Move(Rect* rect, f32 x, f32 y) {
    Vec2f_Set(&rect->left, rect->left + x, rect->top + x);
    Vec2f_Set(&rect->right, rect->right + y, rect->bottom + y);
}

static inline u8 Rect_Intersects(const Rect* a, const Rect* b) {
    f32 left = a->left;
    f32 top = a->top;
    f32 right = a->right;
    f32 bottom = a->bottom;
    u8 result;

    if (left <= b->left) {
        left = b->left;
    }
    if (top <= b->top) {
        top = b->top;
    }
    if (right >= b->right) {
        right = b->right;
    }
    if (bottom >= b->bottom) {
        bottom = b->bottom;
    }
    result = FALSE;
    if (right >= left && bottom >= top) {
        result = TRUE;
    }
    return result;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053C3E0) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053C3F0 * guess * (lbl_8053C414 - x * (guess * guess));
}

static inline void Vec3f_Scale(Vec3f* v, f32 scale) {
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void Vec3f_Normalize(Vec3f* v) {
    f32 lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq <= lbl_8053C400 * lbl_80539D44[0])) {
        Vec3f_Scale(v, invSqrt(lengthSq));
    }
}

s32 fn_80109AE0(UnkActor* self, Vec3f* dir) {
    Rect rect;
    Rect otherRect;
    Vec3f pos;
    UnkActor* other;
    s32 id;

    dir->x = dir->y = dir->z = lbl_8053C3E0;
    id = fn_801F7A08(fn_801F856C(), 'CIRC');
    if (id < 0) {
        return 0;
    }
    other = fn_801F666C(fn_801F856C(), id);
    if (other == NULL) {
        return 0;
    }
    if (other->unk_0x11C == 0) {
        return 0;
    }
    if (self->unk_0x4 != other->unk_0x4) {
        return 0;
    }
    fn_801F31C4(self, &rect);
    fn_801F31C4(other, &otherRect);
    otherRect.left += lbl_8053C410;
    otherRect.top += lbl_8053C410;
    otherRect.right += lbl_8053C3EC;
    otherRect.bottom += lbl_8053C3EC;
    if (Rect_Intersects(&rect, &otherRect)) {
        pos = other->mPos;
        dir->x = self->mPos.x - pos.x;
        dir->y = self->mPos.y - pos.y;
        dir->z = lbl_8053C3E0;
        Vec3f_Normalize(dir);
        Vec3f_Scale(dir, lbl_8053C418);
        return 1;
    }
    return 0;
}
