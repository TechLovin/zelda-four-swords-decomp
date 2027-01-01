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

struct UnkActor;

typedef struct UnkStruct_8021693C {
    /* 0x00 */ struct UnkActor* mActor;
    /* 0x04 */ UnkRect mRect; /* relative to the actor */
    /* 0x14 */ u8 unk_0x14[0x38 - 0x14];
} UnkStruct_8021693C;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec2f mVelocity;
    /* 0x044 */ u8 unk_0x044[0x60 - 0x44];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x114 - 0x70];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x230 - 0x118];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x528 - 0x234];
    /* 0x528 */ UnkStruct_8021693C unk_0x528;
    /* 0x560 */ s32 mPlayer; /* 4: all players */
    /* 0x564 */ s32 unk_0x564;
} UnkActor;

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8053EF20; // 0.0f
extern const f32 lbl_8053EF2C; // 32.0f
extern const f32 lbl_8053EF30; // 0.5f
extern const f32 lbl_8053EF34; // 3.0f

void fn_801C3B7C(void* arg0, u32 arg1); // sets the actor's state
void fn_801CD0D0(const Vec3f* pos, Vec3f* result);
u8 fn_801F2740(UnkActor* self, s32 player); /* mask of the players touching the actor */
void fn_801F3128(UnkActor* actor, Vec2f* center);
u8 fn_801F329C(UnkActor* self, s32 player);
u8 fn_8021693C(const UnkStruct_8021693C* self, u8 players);
u8 fn_802379E4(s32 player, const Vec3f* pos);
u8 fn_80238548(s32 index, s32 arg1, Vec2f* pos, s32 arg3);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void UnkRect_copy(UnkRect* dst, const UnkRect* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053EF20) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053EF30 * guess * (lbl_8053EF34 - x * (guess * guess));
    return x;
}

static inline void Vec2f_scale(Vec2f* self, f32 scale) {
    self->x *= scale;
    self->y *= scale;
}

static inline void Vec2f_normalize(Vec2f* self) {
    f32 lengthSq = lengthSquared(self->x, self->y);

    if (!(lengthSq <= lbl_8053EF2C * lbl_80539D44[0])) {
        Vec2f_scale(self, invSqrt(lengthSq));
    }
}

static inline s32 getPlayerMask(s32 player) {
    u8 mask = 0xF;

    if (player != 4) {
        mask = 1 << player;
    }
    return mask;
}

/* like fn_801DB2C8, for some of the players */
static inline u8 hitTouchingPlayers(UnkActor* self, u8 players) {
    u8 touching;
    s32 i;

    if (!players) {
        return 0;
    }
    touching = fn_801F2740(self, -1);
    if (touching) {
        Vec2f center;

        fn_801F3128(self, &center);
        for (i = 0; i < 4; i++) {
            if (touching & (1 << i)) {
                if (players & (1 << i)) {
                    Vec2f pos;

                    if (fn_801F329C(self, i)) {
                        Vec3f result;
                        Vec3f worldPos;

                        Vec3f_set(&worldPos, center.x, center.y, lbl_8053EF20);
                        fn_801CD0D0(&worldPos, &result);
                        Vec2f_set(&pos, result.x, result.y);
                    } else {
                        Vec2f_set(&pos, center.x, center.y);
                    }
                    fn_80238548(i, self->unk_0x114, &pos, 2);
                } else {
                    touching &= ~(1 << i);
                }
            }
        }
    }
    return touching;
}

u8 fn_801CA274(UnkActor* self) {
    u8 result = 0;

    if (self->unk_0x564 != 3) {
        u8 players = getPlayerMask(self->mPlayer);

        if (self->unk_0x528.mRect.right - self->unk_0x528.mRect.left > lbl_8053EF20 &&
            self->unk_0x528.mRect.bottom - self->unk_0x528.mRect.top > lbl_8053EF20) {
            u8 blocked = fn_8021693C(&self->unk_0x528, players);
            u8 touching;
            f32 left;
            f32 top;
            f32 right;
            f32 bottom;

            if (blocked) {
                u8 pushed = FALSE;
                s32 i;

                for (i = 0; i < 4; i++) {
                    if (blocked & (1 << i)) {
                        fn_802379E4(i, &self->mPos);
                        if (!pushed) {
                            Vec2f direction;

                            pushed = TRUE;
                            Vec2f_set(&direction, self->mPos.x - fn_8023E724(i)->x, self->mPos.y - fn_8023E724(i)->y);
                            Vec2f_normalize(&direction);
                            Vec2f_scale(&direction, lbl_8053EF34);
                            Vec2f_set(&self->mVelocity, direction.x, direction.y);
                            fn_801C3B7C(self, 0x20);
                            self->mFlags |= 0x80000;
                        }
                        players &= ~(1 << i);
                    }
                }
            }
            left = self->mRect.left;
            top = self->mRect.top;
            right = self->mRect.right;
            bottom = self->mRect.bottom;
            UnkRect_copy(&self->mRect, &self->unk_0x528.mRect);
            if (!players) {
                touching = 0;
            } else {
                touching = fn_801F2740(self, -1);
                if (touching) {
                    Vec2f center;
                    s32 i;

                    fn_801F3128(self, &center);
                    for (i = 0; i < 4; i++) {
                        if (touching & (1 << i)) {
                            if (players & (1 << i)) {
                                Vec2f pos;

                                if (fn_801F329C(self, i)) {
                                    Vec3f result;
                                    Vec3f worldPos;

                                    Vec3f_set(&worldPos, center.x, center.y, lbl_8053EF20);
                                    fn_801CD0D0(&worldPos, &result);
                                    Vec2f_set(&pos, result.x, result.y);
                                } else {
                                    Vec2f_set(&pos, center.x, center.y);
                                }
                                fn_80238548(i, self->unk_0x114, &pos, 2);
                            } else {
                                touching &= ~(1 << i);
                            }
                        }
                    }
                }
            }
            UnkRect_set(&self->mRect, left, top, right, bottom);
            result = touching;
        }
    }
    return result;
}
