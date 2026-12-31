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

static inline void UnkRect_move(UnkRect* self, f32 x, f32 y) {
    self->left += x;
    self->top += y;
    self->right += x;
    self->bottom += y;
}

static inline u8 UnkRect_intersects(const UnkRect* a, const UnkRect* b) {
    UnkRect rect;
    u8 result;

    rect.left = a->left;
    rect.top = a->top;
    rect.right = a->right;
    rect.bottom = a->bottom;

    if (rect.left <= b->left) {
        rect.left = b->left;
    }
    if (rect.top <= b->top) {
        rect.top = b->top;
    }
    if (rect.right >= b->right) {
        rect.right = b->right;
    }
    if (rect.bottom >= b->bottom) {
        rect.bottom = b->bottom;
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
                    UnkRect playerRect;

                    playerRect.left = lbl_8053F7F0 + pos->x;
                    playerRect.top = lbl_8053F7EC + pos->y - pos->z;
                    playerRect.right = lbl_8053F7E8 + pos->x;
                    playerRect.bottom = lbl_8053F7E8 + pos->y - pos->z;
                    if (UnkRect_intersects(&rect, &playerRect)) {
                        fn_802397B4(&rect, self->mLayer, self->mId);
                        break;
                    }
                }
            }
        }
    }
}
