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

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0xC - 0x8];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x60 */ UnkRect mRect;
} UnkActor;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

extern const f32 lbl_80540C48;
extern const f32 lbl_80540C4C;
extern const f32 lbl_80540C50;
extern const f32 lbl_80540C54;

u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
u8 fn_801F2740(UnkActor* self, s32 player); /* mask of the players touching the actor */
s32 fn_80230CFC(s32 index);                 /* the player's direction */
Vec3f* fn_8023E724(s32 player);             /* the player's position */
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline f32 absf(f32 x) {
    return (f32)__fabs(x);
}

/* whole distance between two coordinates */
static inline s32 getDistance(f32 a, f32 b) {
    return absf(a - b);
}

/* half of what is missing to a distance of 15 */
static inline s32 getPushOut(s32 distance) {
    return (15 - distance) >> 1;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

void fn_802C0570(UnkActor* self) {
    Vec3f prevPos;
    u8 players;
    u8 bit;
    s32 i;
    s32 distY;
    s32 direction;
    s32 distX;

    UnkRect_set(&self->mRect, lbl_80540C48, lbl_80540C48, lbl_80540C4C, lbl_80540C4C);
    Vec3f_copy(&prevPos, &self->mPos);
    players = fn_801F2740(self, -1);
    if (players) {
        bit = 1;
        for (i = 0; i < 4; i++, bit <<= 1) {
            if (players & bit) {
                Vec3f playerPos;
                s32 layer;

                Vec3f_copy(&playerPos, fn_8023E724(i));
                distX = absf(self->mPos.x - playerPos.x);
                distY = absf(self->mPos.y - playerPos.y);
                direction = fn_80230CFC(i);
                if ((distX >= 0 && distX <= 15 && direction == 0) || direction == 1) {
                    if (self->mPos.x > playerPos.x) {
                        self->mPos.x += (15 - distX) >> 1;
                    } else {
                        self->mPos.x -= (15 - distX) >> 1;
                    }
                }
                layer = self->mLayer;
                if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) == 0) {
                    if ((distY >= 0 && distY <= 15 && direction == 3) || direction == 2) {
                        if (self->mPos.y > playerPos.y) {
                            self->mPos.y += (15 - distY) >> 1;
                        } else {
                            self->mPos.y -= (15 - distY) >> 1;
                        }
                    }
                }
            }
        }
    }
    if (players && fn_801F2618(self, NULL, 0) == TRUE) {
        Vec3f_copy(&self->mPos, &prevPos);
    }
    UnkRect_set(&self->mRect, lbl_80540C50, lbl_80540C50, lbl_80540C54, lbl_80540C54);
}
