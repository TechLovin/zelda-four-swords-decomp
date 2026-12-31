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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x230 - 0x48];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x284 - 0x234];
    /* 0x284 */ Vec3f unk_0x284; // mPos when it touched the tile
} UnkActor;

extern const f32 lbl_8053D128; // 0.0f
extern const f32 lbl_8053D12C; // 0.5f
extern const f32 lbl_8053D160;
extern const f32 lbl_8053D178;
extern const f32 lbl_8053D198;

u16 fn_802265FC(const Vec2f* pos, s32 layer);
u8 fn_802DE9A0(void);
u8 fn_802DEB58(void);

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

static inline void UnkBox_move(UnkBox* self, f32 x, f32 y) {
    self->left += x;
    self->top += y;
    self->right += x;
    self->bottom += y;
}

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void UnkBox_getCenter(const UnkBox* self, Vec2f* center) {
    center->x = lbl_8053D12C * (self->left - self->right) + self->right;
    center->y = lbl_8053D12C * (self->top - self->bottom) + self->bottom;
}

static inline void UnkActor_stop(UnkActor* self) {
    self->unk_0x284.x = self->mPos.x;
    self->unk_0x284.y = self->mPos.y;
    self->unk_0x284.z = self->mPos.z;
    self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_8053D128;
}

BOOL fn_8014D6DC(UnkActor* self) {
    Vec2f center;
    f32 x;
    f32 y;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    u16 tile;

    if (self->mPos.z > lbl_8053D160) {
        return FALSE;
    }

    // 6x6 box around the actor
    left = lbl_8053D198;
    top = left;
    right = lbl_8053D178;
    bottom = right;
    y = self->mPos.y;
    x = self->mPos.x;
    left += x;
    top += y;
    right += x;
    bottom += y;
    center.x = lbl_8053D12C * (left - right) + right;
    center.y = lbl_8053D12C * (top - bottom) + bottom;

    tile = fn_802265FC(&center, self->mLayer);
    if (tile == 3) {
        UnkActor_stop(self);
        self->mState = 6;
        return TRUE;
    } else if (tile == 14) {
        UnkActor_stop(self);
        if (fn_802DE9A0() == TRUE || fn_802DEB58() == TRUE) {
            self->mState = 8;
        } else {
            self->mState = 6;
        }
        return TRUE;
    } else if (tile == 13 || tile == 59) {
        UnkActor_stop(self);
        self->mState = 7;
        return TRUE;
    }
    return FALSE;
}
