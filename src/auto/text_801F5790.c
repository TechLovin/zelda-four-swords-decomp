// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x60;
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
} UnkActor;

extern const f32 lbl_8053F740; // 0.0f
extern const f32 lbl_8053F7B0; // 16.0f
extern const f32 lbl_8053F7E8; // 12.0f
extern const f32 lbl_8053F7EC; // -28.0f
extern const f32 lbl_8053F7F0; // -12.0f

void fn_802397B4(UnkRect* rect, s32 layer, s32 id);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void UnkRect_copy(UnkRect* dst, const UnkRect* src) {
    f32 left;
    f32 bottom;
    f32 right;
    f32 top;

    left = src->left;
    top = src->top;
    right = src->right;
    bottom = src->bottom;

    dst->left = left;
    dst->top = top;
    dst->right = right;
    dst->bottom = bottom;
}

static inline u8 UnkRect_intersects(const UnkRect* a, const UnkRect* b) {
    f32 left;
    f32 bottom;
    f32 right;
    f32 top;
    u8 result;

    left = a->left;
    top = a->top;
    right = a->right;
    bottom = a->bottom;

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

/* does the rect touch the one given by its edges? */
static inline u8 UnkRect_intersectsEdges(const UnkRect* a, f32 left, f32 top, f32 right, f32 bottom) {
    UnkRect rect;
    u8 result;

    UnkRect_copy(&rect, a);
    if (rect.left <= left) {
        rect.left = left;
    }
    if (rect.top <= top) {
        rect.top = top;
    }
    if (rect.right >= right) {
        rect.right = right;
    }
    if (rect.bottom >= bottom) {
        rect.bottom = bottom;
    }
    result = FALSE;
    if (rect.right >= rect.left && rect.bottom >= rect.top) {
        result = TRUE;
    }
    return result;
}

void fn_801F5790(UnkActor* self) {
    UnkRect rect;
    s32 layer;
    s32 i;

    if (self->mPos.z <= lbl_8053F7B0 && self->unk_0x60.right - self->unk_0x60.left > lbl_8053F740 &&
        self->unk_0x60.bottom - self->unk_0x60.top > lbl_8053F740) {
        UnkRect_set(&rect, self->unk_0x60.left + self->mPos.x, self->unk_0x60.top + self->mPos.y - self->mPos.z,
                    self->unk_0x60.right + self->mPos.x, self->unk_0x60.bottom + self->mPos.y - self->mPos.z);

        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i)) {
                layer = self->mLayer;
                if (layer == fn_8023DE58(i)) {
                    Vec3f* pos = fn_8023E724(i);

                    if (UnkRect_intersectsEdges(&rect, lbl_8053F7F0 + pos->x, lbl_8053F7EC + pos->y - pos->z,
                                                lbl_8053F7E8 + pos->x, lbl_8053F7E8 + pos->y - pos->z)) {
                        fn_802397B4(&rect, self->mLayer, self->mId);
                        break;
                    }
                }
            }
        }
    }
}
