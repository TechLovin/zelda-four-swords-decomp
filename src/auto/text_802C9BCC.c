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

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[0x82 - 0x7F];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

/* Same actor as text_802C99A4.c and text_802C9F48.c */
typedef struct UnkActor_802C9BCC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x11C - 0x70];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x240 - 0x234];
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241;
    /* 0x242 */ u8 unk_0x242[0x2];
    /* 0x244 */ s32 mAlpha;
} UnkActor_802C9BCC;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80540D74; // 1.0f
extern const f32 lbl_80540D80;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor_802C9BCC* actor, u32 soundId, s32 arg2);
s32 fn_8022EA0C(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void UnkRect_copyMoved(UnkRect* dst, const UnkRect* src, f32 x, f32 y) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
    dst->left += x;
    dst->top += y;
    dst->right += x;
    dst->bottom += y;
}

static inline u8 UnkRect_containsPos(const UnkRect* rect, const Vec3f* pos) {
    u8 result = FALSE;

    if (pos->x >= rect->left && pos->y >= rect->top && pos->x < rect->right && pos->y < rect->bottom) {
        result = TRUE;
    }
    return result;
}

static inline u8 isPlayerBitSet(s32 player) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << player)) != 0;
}

void fn_802C9BCC(UnkActor_802C9BCC* self) {
    UnkRect rect;
    u8 isInside = FALSE;
    s32 i;

    rect.left = self->mRect.left;
    rect.top = self->mRect.top;
    rect.right = self->mRect.right;
    rect.bottom = self->mRect.bottom;
    UnkRect_move(&rect, self->mPos.x, self->mPos.y);

    if (lbl_8053AAF8->unk_0x7E == 1) {
        for (i = 0; i < 4; i++) {
            if (isPlayerBitSet(i) == TRUE) {
                Vec3f pos;

                Vec3f_copy(&pos, fn_8023E724(fn_8022EA0C(i)));
                if (UnkRect_containsPos(&rect, &pos)) {
                    isInside = TRUE;
                    break;
                }
            } else {
                Vec3f pos;

                Vec3f_copy(&pos, fn_8023E724(fn_8022EA0C(i)));
                if (UnkRect_containsPos(&rect, &pos)) {
                    isInside = TRUE;
                    break;
                }
            }
        }
    } else {
        Vec3f pos;

        Vec3f_copy(&pos, fn_8023E724(fn_8022EA0C(0)));
        if (UnkRect_containsPos(&rect, &pos)) {
            isInside = TRUE;
        }
    }

    switch (self->mState) {
        case 0:
            if (isInside) {
                self->mState = 1;
            }
            break;
        case 1:
            if (self->unk_0x240) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x564, 0, 0, NULL, NULL, 1, lbl_80540D80);
                fn_8013CC50(self->mLayer, &self->mPos, 0x503, 1, 0, NULL, NULL, 1, lbl_80540D74);
                fn_801F0E34(self, 0x30003, 0);
                self->unk_0x240 = FALSE;
                self->unk_0x11C = 0;
            }
            if (self->unk_0x241) {
                self->mAlpha -= 12;
                if (self->mAlpha < 0) {
                    self->mAlpha = 0;
                    self->mState = 2;
                }
            }
            if (!isInside) {
                self->mState = 3;
            }
            break;
        case 2:
            if (!isInside) {
                self->mState = 3;
            }
            break;
        case 3:
            if (self->unk_0x241 <= 0xFF) {
                self->mAlpha += 12;
                if (self->mAlpha >= 0xFF) {
                    self->mAlpha = 0xFF;
                    self->mState = 0;
                }
            }
            if (isInside) {
                self->mState = 1;
            }
            break;
        case 4:
            break;
    }
}
