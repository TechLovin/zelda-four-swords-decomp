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

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

// The log actor of text_80354D64.c, text_80355610.c and text_80356268.c
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x80 - 0x48];
    /* 0x080 */ Box2f unk_0x080; // area the players push from, relative to the position
    /* 0x090 */ u8 unk_0x090[0x198 - 0x90];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x2C0 - 0x19C];
    /* 0x2C0 */ s32 unk_0x2C0; // 1: the log is drawn turned by 90 degrees
    /* 0x2C4 */ s32 unk_0x2C4; // which log texture
    /* 0x2C8 */ s32 unk_0x2C8; // 0: log, 1: sprite
    /* 0x2CC */ u8 unk_0x2CC;
    /* 0x2CD */ u8 unk_0x2CD[0x2D4 - 0x2CD];
    /* 0x2D4 */ Vec3f unk_0x2D4; // distance left to move
    /* 0x2E0 */ void* mEmitter;
} UnkActor;

extern const Vec2f lbl_804722B0[4]; // distance by direction: 16 units in x / y
extern const Vec2f lbl_804722D0[4]; // velocity by direction: 0.25 in x / y
extern f32 lbl_80539D44[];          // __float_epsilon
extern const f32 lbl_80542790;      // 0.0f
extern const f32 lbl_80542794;      // 32.0f
extern const f32 lbl_80542798;      // 1.0f

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
s32 fn_8023885C(s32 id);
s32 fn_80238A68(s32 id);
s32 fn_80238BC4(s32 id);
void fn_80238E08(s32 id);
s32 fn_80239108(s32 id);
s32 fn_80239470(const Box2f* box, s32 layer, s32 id);
u8 fn_80354D64(UnkActor* self, u8 direction);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void Vec3f_add(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(__vec2x32float__*)&dst->x + *(const __vec2x32float__*)&src->x;
    dst->z += src->z;
}

static inline void Vec3f_set(Vec3f* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static inline f32 Vec3f_lengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline BOOL Vec3f_isZero(const Vec3f* v) {
    return Vec3f_lengthSq(v) <= lbl_80542794 * lbl_80539D44[0];
}

static inline void Box2f_copy(Box2f* dst, const Box2f* src) {
    dst->minX = src->minX;
    dst->minY = src->minY;
    dst->maxX = src->maxX;
    dst->maxY = src->maxY;
}

static inline void Box2f_move(Box2f* box, const f32* x, const f32* y) {
    box->minX += *x;
    box->minY += *y;
    box->maxX += *x;
    box->maxY += *y;
}

static inline s32 getOppositeDirection(s32 direction) {
    if (direction == 0) {
        direction = 1;
    } else if (direction == 1) {
        direction = 0;
    } else if (direction == 2) {
        direction = 3;
    } else if (direction == 3) {
        direction = 2;
    }
    return direction;
}

// Direction in which the players push the log, -1 for none
static inline s32 getPushDirection(UnkActor* self) {
    Box2f box;

    Box2f_copy(&box, &self->unk_0x080);
    Box2f_move(&box, &self->mPos.x, &self->mPos.y);
    if (fn_80239470(&box, self->mLayer, self->mId) >= 0 && fn_80238A68(self->mId) >= 4) {
        s32 direction = fn_8023885C(self->mId);

        if (direction >= 0 && direction < 4) {
            return getOppositeDirection(direction);
        }
    }
    return -1;
}

// Direction in which the players pull the log, -1 for none
static inline s32 getPullDirection(UnkActor* self) {
    if (fn_80239108(self->mId) >= 4) {
        s32 direction = fn_80238BC4(self->mId);

        if (direction >= 0 && direction < 4) {
            return direction;
        }
    }
    return -1;
}

void fn_80354FE8(UnkActor* self) {
    Vec3f oldPos;
    Vec3f offset;
    Box2f box;
    u16 effect;
    s32 pushDirection;
    s32 pullDirection;
    s32 direction;
    u8 collided;

    if (Vec3f_isZero(&self->unk_0x2D4)) {
        if (self->unk_0x2CC == 1) {
            self->unk_0x2CC = 0;
            return;
        }

        box.minX = self->unk_0x080.minX;
        box.minY = self->unk_0x080.minY;
        box.maxX = self->unk_0x080.maxX;
        box.maxY = self->unk_0x080.maxY;
        box.minX += self->mPos.x;
        box.maxX += self->mPos.x;
        box.minY += self->mPos.y;
        box.maxY += self->mPos.y;
        if (fn_80239470(&box, self->mLayer, self->mId) >= 0 && fn_80238A68(self->mId) >= 4 &&
            (direction = fn_8023885C(self->mId)) >= 0 && direction < 4) {
            pushDirection = getOppositeDirection(direction);
        } else {
            pushDirection = -1;
        }
        if (fn_80239108(self->mId) >= 4 && (direction = fn_80238BC4(self->mId)) >= 0 && direction < 4) {
            pullDirection = direction;
        } else {
            pullDirection = -1;
        }

        if (pushDirection != -1) {
            direction = pushDirection;
        } else if (pullDirection != -1) {
            direction = pullDirection;
        } else {
            return;
        }

        Vec3f_set(&offset, lbl_804722B0[direction].x, lbl_804722B0[direction].y, lbl_80542790);
        Vec3f_copy(&oldPos, &self->mPos);
        Vec3f_add(&self->mPos, &offset);
        collided = fn_801F2618(self, NULL, 0);
        Vec3f_copy(&self->mPos, &oldPos);
        if (collided == TRUE) {
            return;
        }
        if (!fn_80354D64(self, direction)) {
            return;
        }

        if (pushDirection == -1 && pullDirection != -1) {
            fn_80238E08(self->mId);
        }
        self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80542790;
        Vec3f_set(&self->mVelocity, lbl_804722D0[direction].x, lbl_804722D0[direction].y, lbl_80542790);
        fn_801F0E34(self, 0x30004, 0);
        Vec3f_set(&self->unk_0x2D4, lbl_804722B0[direction].x, lbl_804722B0[direction].y, lbl_80542790);

        if (self->unk_0x2C8 == 0) {
            switch (self->unk_0x2C0) {
                case 0:
                    switch (self->unk_0x2C4) {
                        case 0:
                            effect = 0x327;
                            break;
                        case 1:
                            effect = 0x325;
                            break;
                    }
                    break;
                case 1:
                    switch (self->unk_0x2C4) {
                        case 0:
                            effect = 0x328;
                            break;
                        case 1:
                            effect = 0x326;
                            break;
                    }
                    break;
            }
            if (self->mEmitter == NULL) {
                self->mEmitter = fn_8013CC50(self->mLayer, &self->mPos, effect, 0, -2, NULL, NULL, 1, lbl_80542798);
            }
        }
    }
}
