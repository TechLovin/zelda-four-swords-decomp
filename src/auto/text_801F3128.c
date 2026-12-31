/* Functions from 0x801F3128 to 0x801F320C, found by decomp-toolkit. */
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
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} Rect;

typedef struct {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x60 */ Rect unk_0x60;
    /* 0x70 */ Rect unk_0x70;
} UnkActor;

extern const f32 lbl_8053F74C;

static inline void Rect_Set(Rect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void Rect_Copy(Rect* dst, const Rect* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

static inline void Rect_GetCenter(const Rect* rect, Vec2f* center) {
    center->x = lbl_8053F74C * (rect->left - rect->right) + rect->right;
    center->y = lbl_8053F74C * (rect->top - rect->bottom) + rect->bottom;
}

static inline f32 lerp(f32 a, f32 b, f32 t) {
    return t * (a - b) + b;
}

void fn_801F3128(UnkActor* actor, Vec2f* center) {
    Rect moved;

    Rect_Set(&moved, actor->unk_0x60.left + actor->mPos.x, actor->unk_0x60.top + actor->mPos.y - actor->mPos.z,
             actor->unk_0x60.right + actor->mPos.x, actor->unk_0x60.bottom + actor->mPos.y - actor->mPos.z);
    Rect_GetCenter(&moved, center);
}

void fn_801F317C(UnkActor* actor, Rect* rect) {
    Rect moved;

    moved.left = actor->unk_0x70.left + actor->mPos.x;
    moved.top = actor->unk_0x70.top + actor->mPos.y - actor->mPos.z;
    moved.right = actor->unk_0x70.right + actor->mPos.x;
    moved.bottom = actor->unk_0x70.bottom + actor->mPos.y - actor->mPos.z;
    *rect = moved;
}

void fn_801F31C4(UnkActor* actor, Rect* rect) {
    Rect moved;

    Rect_Set(&moved, actor->unk_0x60.left + actor->mPos.x, actor->unk_0x60.top + actor->mPos.y - actor->mPos.z,
             actor->unk_0x60.right + actor->mPos.x, actor->unk_0x60.bottom + actor->mPos.y - actor->mPos.z);
    *rect = moved;
}

