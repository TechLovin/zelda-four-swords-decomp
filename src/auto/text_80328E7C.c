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

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

// The actor initialised by text_803291D4.c
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x114 - 0x70];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x198 - 0x118];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState; // 0: waiting, 1: moving, 2: landed, 3: returning
    /* 0x234 */ s32 mTimer;
    /* 0x238 */ u8 unk_0x238[4]; // by player
    /* 0x23C */ Vec3f mHomePos;
} UnkActor;

extern const f32 lbl_80541CE4; // 15.0f
extern const f32 lbl_80541CE8; // 0.5f
extern const f32 lbl_80541CEC;
extern const f32 lbl_80541CF0;
extern const f32 lbl_80541CF4;
extern const f32 lbl_80541CF8;
extern const f32 lbl_80541CFC;
extern const f32 lbl_80541D00;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
u8 fn_80238548(s32 index, s32 arg1, Vec2f* pos, s32 arg3);
u8 fn_80239718(s32 index, s32 id);
u8 fn_802399D8(s32 index, const UnkRect* rect, s32 layer, s32 id);
u8 fn_8023B190(s32 index, const UnkRect* rect, s32 layer);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023EA28(s32 player);
u8 fn_8023F264(s32 player);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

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

static inline void UnkRect_copyMoved(UnkRect* dst, const UnkRect* src, f32 x, f32 y) {
    UnkRect_copy(dst, src);
    UnkRect_move(dst, x, y);
}

static inline void UnkRect_getCenter(const UnkRect* self, Vec2f* center) {
    center->x = lbl_80541CE8 * (self->left - self->right) + self->right;
    center->y = lbl_80541CE8 * (self->top - self->bottom) + self->bottom;
}

void fn_80328E7C(UnkActor* self) {
    UnkRect rect;
    Vec2f center;
    s32 i;
    u8 collided;
    u8 touched = FALSE;

    UnkRect_copy(&rect, &self->unk_0x060);
    UnkRect_move(&rect, self->mPos.x, self->mPos.y);
    self->unk_0x238[0] = 0;
    self->unk_0x238[1] = 0;
    self->unk_0x238[2] = 0;
    self->unk_0x238[3] = 0;
    Vec3f_add(&self->mPos, &self->mVelocity);
    collided = fn_801F2618(self, NULL, 0);

    for (i = 0; i < 4; i++) {
        if (fn_8023F264(i) && !fn_8023EA28(i)) {
            if (fn_8023E724(i)->y > self->mPos.y && self->mPos.x - lbl_80541CE4 < fn_8023E724(i)->x &&
                self->mPos.x + lbl_80541CE4 > fn_8023E724(i)->x && self->mState == 1 && !collided &&
                fn_8023B190(i, &rect, self->mLayer)) {
                UnkRect_getCenter(&rect, &center);
                fn_80238548(i, self->unk_0x114, &center, 0x14);
                if (!touched) {
                    touched = TRUE;
                }
            }
            fn_802399D8(i, &rect, self->mLayer, self->mId);
            self->unk_0x238[i] = fn_80239718(i, self->mId);
        }
        if (self->mState == 0 && self->mPos.x - lbl_80541CEC < fn_8023E724(i)->x &&
            self->mPos.x + lbl_80541CEC > fn_8023E724(i)->x) {
            self->mState = 1;
        }
    }

    switch (self->mState) {
        case 0:
            break;
        case 1:
            if (collided || touched == TRUE) {
                fn_802D79E8(fn_802D6A9C(), self->mLayer, 0, lbl_80541CF0, lbl_80541CF4);
                fn_801F0E34(self, 0x3000F, 0);
                self->mState = 2;
                self->mTimer = 100;
            }
            break;
        case 2:
            self->mTimer--;
            if (self->mTimer <= 0) {
                self->mState = 3;
            }
            break;
        case 3:
            if (self->mPos.y <= self->mHomePos.y) {
                self->mPos.y = self->mHomePos.y;
                self->mState = 0;
            }
            break;
    }

    if (self->mState == 1) {
        if (self->mVelocity.y < lbl_80541CF8) {
            self->mVelocity.y += lbl_80541CFC;
        }
    } else if (self->mState == 3) {
        self->mVelocity.y = lbl_80541D00;
    } else {
        self->mVelocity.y = lbl_80541CF4;
    }
}
