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

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC;
    /* 0xDC */ UnkBox unk_0xDC;
} UnkScene;

typedef struct UnkAnim {
    /* 0x00 */ u8 unk_0x00[0x38];
} UnkAnim;

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkActor_801D7BA0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x114 - 0x48];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x11C - 0x118];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x270 - 0x11D];
    /* 0x270 */ UnkAnim mAnim;
    /* 0x2A8 */ JPABaseEmitter* mEmitters[2];
} UnkActor_801D7BA0;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053F1A0; // 32.0f

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
u8 fn_801CD2F8(s32 layer);
void fn_801D1C18(UnkAnim* anim);
u8 fn_801F2740(UnkActor_801D7BA0* self, s32 arg1); /* returns a mask of players */
u8 fn_801F2B7C(UnkActor_801D7BA0* self, s32 arg1, s32 arg2, s32 arg3);
u8 fn_80238548(s32 index, s32 arg1, Vec2f* pos, s32 arg3);
Vec3f* fn_8023E724(s32 player); /* the player's position */
UnkScene* fn_802D6A9C(void);

static inline f32 Vec3f_lengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline UnkBox* UnkScene_getBox(UnkScene* self, s32 layer) {
    return layer < 8 ? &self->unk_0xCC : &self->unk_0xDC;
}

static inline u8 UnkBox_contains(const UnkBox* box, f32 x, f32 y) {
    return x >= box->left && y >= box->top && x < box->right && y < box->bottom;
}

static inline u8 UnkBox_containsPos(const UnkBox* box, const Vec3f* pos) {
    u8 result = FALSE;

    if (pos->x >= box->left && pos->y >= box->top && pos->x < box->right && pos->y < box->bottom) {
        result = TRUE;
    }
    return result;
}

static inline u8 isInScene(UnkActor_801D7BA0* self) {
    s32 layer = self->mLayer;

    return UnkBox_containsPos(UnkScene_getBox(fn_802D6A9C(), layer), &self->mPos);
}

static inline void hitPlayer(UnkActor_801D7BA0* self, s32 player, s32 type) {
    Vec2f pos;
    f32 y = fn_8023E724(player)->y - fn_8023E724(player)->z - self->mVelocity.y;

    pos.x = fn_8023E724(player)->x - self->mVelocity.x;
    pos.y = y;
    fn_80238548(player, self->unk_0x114, &pos, type);
}

void fn_801D7BA0(UnkActor_801D7BA0* self) {
    if (Vec3f_lengthSq(&self->mVelocity) <= lbl_8053F1A0 * lbl_80539D44[0]) {
        fn_801F2B7C(self, self->unk_0x114, -1, 1);
    } else {
        s32 layer = self->mLayer;

        if (!UnkBox_contains(UnkScene_getBox(fn_802D6A9C(), layer), self->mPos.x, self->mPos.y)) {
            self->unk_0x11C = 0;
        } else {
            s32 type = 1;
            u8 players;
            s32 i;

            if (!fn_801CD2F8(self->mLayer)) {
                type = 3;
            }
            players = fn_801F2740(self, -1);
            if (players) {
                for (i = 0; i < 4; i++) {
                    if (players & (1 << i)) {
                        hitPlayer(self, i, type);
                    }
                }
            }
            if (players) {
                self->unk_0x11C = 0;
            } else {
                if (fn_801CD2F8(self->mLayer)) {
                    fn_801D1C18(&self->mAnim);
                }
                Vec3f_add(&self->mPos, &self->mVelocity);
            }
        }
    }
    fn_8013CB44(self->mEmitters[0], &self->mPos, 1, 2, 1);
    fn_8013CB44(self->mEmitters[1], &self->mPos, 1, 2, 1);
}
