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

static inline f32 toScreenX(const UnkActor* actor, f32 x) {
    return x + actor->mPos.x;
}

static inline f32 toScreenY(const UnkActor* actor, f32 y) {
    return y + actor->mPos.y - actor->mPos.z;
}

static inline f32 lerp(f32 a, f32 b, f32 t) {
    return t * (b - a) + a;
}

void fn_801F3128(UnkActor* actor, Vec2f* center) {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 z;
    f32 x;

    z = actor->mPos.z;
    bottom = actor->unk_0x60.bottom + actor->mPos.y - z;
    x = actor->mPos.x;
    right = actor->unk_0x60.right + x;
    top = actor->unk_0x60.top + actor->mPos.y - z;
    left = actor->unk_0x60.left + x;
    center->x = lbl_8053F74C * (left - right) + right;
    center->y = lbl_8053F74C * (top - bottom) + bottom;
}

void fn_801F317C(UnkActor* actor, Rect* rect) {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 y;
    f32 z;
    f32 x;

    y = actor->mPos.y;
    z = actor->mPos.z;
    x = actor->mPos.x;
    top = actor->unk_0x70.top + y - z;
    left = actor->unk_0x70.left + x;
    bottom = actor->unk_0x70.bottom + y - z;
    right = actor->unk_0x70.right + x;
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void fn_801F31C4(UnkActor* actor, Rect* rect) {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 y;
    f32 z;
    f32 x;

    y = actor->mPos.y;
    z = actor->mPos.z;
    x = actor->mPos.x;
    left = actor->unk_0x60.left + x;
    top = actor->unk_0x60.top + y - z;
    bottom = actor->unk_0x60.bottom + y - z;
    right = actor->unk_0x60.right + x;
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

