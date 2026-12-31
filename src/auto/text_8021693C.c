// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x8[0x4];
    /* 0x0C */ Vec3f mPos;
} UnkActor;

typedef struct UnkStruct_8021693C {
    /* 0x00 */ UnkActor* mActor;
    /* 0x04 */ UnkRect mRect; /* relative to the actor */
    /* 0x14 */ s32 unk_0x14;
} UnkStruct_8021693C;

extern const f32 lbl_8053FC00; // 0.0f
extern const f32 lbl_8053FC04;

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

UnkScene* fn_802D6A9C(void);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_80239B64(s32 index, const UnkRect* rect, s32 layer, s32 arg3, u8 arg4, u8 arg5);

static inline void UnkRect_copy(UnkRect* dst, const UnkRect* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

static inline void UnkRect_move(UnkRect* self, f32 x, f32 y) {
    self->left += x;
    self->top += y;
    self->right += x;
    self->bottom += y;
}

static inline BOOL UnkRect_isValid(const UnkRect* self) {
    if (self->right - self->left > lbl_8053FC00 && self->bottom - self->top > lbl_8053FC00) {
        return TRUE;
    }
    return FALSE;
}

static inline u8 isLayerUnk131DF(s32 layer) {
    return UnkScene_getUnk131DF(fn_802D6A9C(), layer);
}

static inline BOOL isAwayFromPlayerHeight(UnkActor* actor, s32 player) {
    return __fabsf(actor->mPos.z - fn_8023E724(player)->z) > lbl_8053FC04;
}

u8 fn_8021693C(const UnkStruct_8021693C* self, u8 players) {
    const UnkRect* bounds;
    UnkActor* actor;
    u8 mask;
    s32 i;
    UnkRect rect;

    if (players == 0) {
        return 0;
    }
    mask = 0;
    bounds = &self->mRect;
    if (bounds->right - bounds->left > lbl_8053FC00 && bounds->bottom - bounds->top > lbl_8053FC00) {
        f32 x;
        f32 y;

        rect.left = self->mRect.left;
        rect.top = self->mRect.top;
        rect.right = self->mRect.right;
        rect.bottom = self->mRect.bottom;
        actor = self->mActor;
        x = actor->mPos.x;
        y = actor->mPos.y - actor->mPos.z;
        rect.left += x;
        rect.top += y;
        rect.right += x;
        rect.bottom += y;
        for (i = 0; i < 4; i++) {
            if (isLayerUnk131DF(actor->mLayer) || !isAwayFromPlayerHeight(self->mActor, i)) {
                if ((players & (1 << i)) && fn_80239B64(i, &rect, self->mActor->mLayer, self->unk_0x14, 1, 1)) {
                    mask |= 1 << i;
                }
            }
        }
    }
    return mask;
}
