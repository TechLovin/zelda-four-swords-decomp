// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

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
    /* 0x18 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x60 */ UnkRect unk_0x60;
} UnkActor;

extern const f32 lbl_8053F748; // 32.0f

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

UnkScene* fn_802D6A9C(void);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_80233DA4(s32 player);
/* These find a player touching rect (any / the given one) and store where. */
s32 fn_8023B768(const UnkRect* rect, s32 layer, Vec2f* outPos);
u8 fn_8023B848(s32 player, const UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023B8E4(const UnkRect* rect, s32 layer, Vec2f* outPos, s32 arg3);
u8 fn_8023B9CC(s32 player, const UnkRect* rect, s32 layer, Vec2f* outPos, s32 arg4);

static inline void UnkActor_getRect(const UnkActor* self, UnkRect* rect) {
    f32 x = self->mPos.x;
    f32 y = self->mPos.y;
    f32 z = self->mPos.z;

    UnkRect_set(rect, self->unk_0x60.left + x, self->unk_0x60.top + y - z, self->unk_0x60.right + x,
                self->unk_0x60.bottom + y - z);
}

static inline s32 UnkActor_findPlayer(UnkActor* self, const UnkRect* rect, Vec2f* pos, s32 arg3, s32 player) {
    if (player >= 0) {
        if (fn_8023B9CC(player, rect, self->mLayer, pos, arg3)) {
            return player;
        }
        return -1;
    }
    return fn_8023B8E4(rect, self->mLayer, pos, arg3);
}

s32 fn_801F285C(UnkActor* self, Vec2f* outPos, s32* arg2, s32 arg3, s32 player) {
    UnkRect rect;
    Vec2f pos;
    s32 layer;
    s32 hitPlayer;

    UnkRect_set(&rect, self->unk_0x60.left + self->mPos.x, self->unk_0x60.top + self->mPos.y - self->mPos.z,
                self->unk_0x60.right + self->mPos.x, self->unk_0x60.bottom + self->mPos.y - self->mPos.z);

    hitPlayer = -1;
    if (player >= 0) {
        if (fn_8023B9CC(player, &rect, self->mLayer, &pos, arg3)) {
            hitPlayer = player;
        }
    } else {
        hitPlayer = fn_8023B8E4(&rect, self->mLayer, &pos, arg3);
    }

    if (hitPlayer == -1) {
        if (player >= 0) {
            if (fn_8023B848(player, &rect, self->mLayer, &pos)) {
                hitPlayer = player;
            }
        } else {
            hitPlayer = fn_8023B768(&rect, self->mLayer, &pos);
        }
        if (hitPlayer != -1 && arg2 != NULL) {
            *arg2 = 0;
        }
    } else if (arg2 != NULL) {
        if (fn_80233DA4(hitPlayer)) {
            *arg2 = 0;
        } else {
            *arg2 = 1;
        }
    }

    if (hitPlayer != -1) {
        layer = self->mLayer;
        if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) == 0 &&
            __fabsf(self->mPos.z - fn_8023E724(hitPlayer)->z) > lbl_8053F748) {
            hitPlayer = -1;
        }
    }

    if (outPos != NULL) {
        outPos->x = pos.x;
        outPos->y = pos.y;
    }
    return hitPlayer;
}
