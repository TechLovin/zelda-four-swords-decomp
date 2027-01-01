// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

/* The original is C++: temporaries and a virtual call, which C doesn't reproduce. */
#pragma cplusplus on

struct Vec3f {
    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

// One per player, built by fn_80207B2C.
typedef struct UnkStruct_80207B2C {
    /* 0x00 */ s32 unk_0x0;  // actor id
    /* 0x04 */ u8 unk_0x4;   // set once the player is registered
    /* 0x08 */ s32 unk_0x8;  // player
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ Vec3f unk_0x10;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ u8 unk_0x20;  // set by fn_802075D8
} UnkStruct_80207B2C; /* size 0x24 */

typedef struct UnkTarget_802075D8 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x3C - 0x18];
    /* 0x3C */ Vec3f mVelocity;
} UnkTarget_802075D8;

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8053F8CC; // 32.0f
extern const f32 lbl_8053F8D0; // 0.0f
extern const f32 lbl_8053F8D4; // 0.5f
extern const f32 lbl_8053F8D8; // 3.0f
extern const f32 lbl_8053F8DC; // speed of the rupee

#define FLT_TOLERANCE (lbl_8053F8CC * lbl_80539D44[0])

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F8D0) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053F8D4 * guess * (lbl_8053F8D8 - x * (guess * guess));
    return x;
}

static inline void Vec2f_scale(Vec2f* self, f32 scale) {
    self->x *= scale;
    self->y *= scale;
}

static inline void Vec2f_normalize(Vec2f* self) {
    f32 lengthSq = self->x * self->x + self->y * self->y;

    if (!(lengthSq <= FLT_TOLERANCE)) {
        Vec2f_scale(self, invSqrt(lengthSq));
    }
}

class UnkActor_802075D8 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual u8 unkVirtual_0x4C(s32 layer, const Vec3f* pos);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x2A8 - 0x18];
    /* 0x2A8 */ u8 unk_0x2A8;
    /* 0x2A9 */ u8 unk_0x2A9; /* bits picked at random, see fn_80207830 */
    /* 0x2AA */ u8 unk_0x2AA;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ UnkStruct_80207B2C unk_0x2B0[4];
};

extern "C" {
void* fn_801F856C(void); /* actor manager */
UnkTarget_802075D8* fn_801F666C(void* manager, s32 id);
s32 fn_801CB434(s32 layer, const Vec3f* pos, u8 arg2); /* spawns a rupee */
void fn_801F3668(UnkActor_802075D8* self);
s32 fn_8023DE58(s32 player); /* the player's layer */
const Vec3f* fn_8023E724(s32 player); /* the player's position */
}

static inline UnkTarget_802075D8* getActor(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}

static inline BOOL isLayerOfPlayer(s32 layer, s32 player) {
    return layer == fn_8023DE58(player);
}

static inline BOOL isPlayerOnLayer(s32 player, s32 layer) {
    return layer == fn_8023DE58(player);
}

static inline void UnkTarget_setVelocity(UnkTarget_802075D8* self, const Vec3f& velocity) {
    Vec3f_copy(&self->mVelocity, &velocity);
}

/* Keeps the vertical velocity */
static inline void UnkTarget_setVelocityXY(UnkTarget_802075D8* self, f32 x, f32 y) {
    Vec3f velocity;

    Vec3f_set(&velocity, x, y, self->mVelocity.z);
    Vec3f_copy(&self->mVelocity, &velocity);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802075D8(UnkActor_802075D8* self, u16 index) {
    u8 allDone;
    s32 i;
    Vec3f velocity;
    Vec3f pos;

    self->unk_0x2B0[index].unk_0x20 = TRUE;
    allDone = TRUE;
    for (i = 0; i < 4; i++) {
        if (i != index && self->unk_0x2B0[i].unk_0x20 == 0) {
            allDone = FALSE;
        }
    }

    if (self->unk_0x2A8 != 0 && (self->unk_0x2A9 & (1 << index))) {
        UnkTarget_802075D8* actor;
        s32 rupeeId;
        s32 layer;
        s32 player;

        Vec3f_copy(&pos, &self->mPos);
        actor = fn_801F666C(fn_801F856C(), self->unk_0x2B0[index].unk_0x0);
        if (actor != NULL) {
            pos.x = actor->mPos.x;
            pos.y = actor->mPos.y;
            pos.z = actor->mPos.z;
        }
        rupeeId = fn_801CB434(self->mLayer, &pos, 1);
        player = self->unk_0x2B0[index].unk_0x8;
        if (player >= 0 && player < 4) {
            layer = self->mLayer;
            if (layer == fn_8023DE58(player) && self->unkVirtual_0x4C(self->mLayer, &pos)) {
                UnkTarget_802075D8* rupee = fn_801F666C(fn_801F856C(), rupeeId);

                if (rupee != NULL) {
                    f32 lengthSq;
                    f32 dx;
                    f32 dy;

                    dy = fn_8023E724(player)->y - pos.y;
                    dx = fn_8023E724(player)->x - pos.x;
                    lengthSq = lengthSquared(dx, dy);
                    if (!(lengthSq <= FLT_TOLERANCE)) {
                        lengthSq = invSqrt(lengthSq);
                        dx *= lengthSq;
                        dy *= lengthSq;
                    }
                    dx *= lbl_8053F8DC;
                    dy *= lbl_8053F8DC;
                    velocity.x = dx;
                    velocity.y = dy;
                    velocity.z = rupee->mVelocity.z;
                    Vec3f_copy(&rupee->mVelocity, &velocity);
                }
            }
        }
    }

    if (allDone) {
        fn_801F3668(self);
    }
}
#pragma cplusplus reset
