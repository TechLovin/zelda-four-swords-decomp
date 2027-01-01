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

typedef struct Box2f {
    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;
} Box2f; // size 0x10

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

#pragma cplusplus on

/* object that bounces and hurts the players it touches */
struct UnkActor {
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
    /* 0x4C */ virtual u8 unkVirtual_0x4C(s32 layer, const Vec3f* pos); /* is the position blocked? */

    /* 0x000 vtable */
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x80 - 0x48];
    /* 0x080 */ Box2f mHitBox; // relative to the position
    /* 0x090 */ u32 mParams;   // 0: the big one (inferred)
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C; // 0: to be removed
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimer;
    /* 0x238 */ s32 mBounces; // left
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543090; /* 0.0f */
extern const f32 lbl_80543098; /* 0.1f */
extern const f32 lbl_8054309C; /* 8.0f */
extern const f32 lbl_805430A0; /* 4.0f */
extern const f32 lbl_805430A4; /* -0.5f */
extern const f32 lbl_805430A8; /* 0.5f */

void fn_80230EB8(s32 index, s32 arg1);
u8 fn_80236B50(s32 index);
void fn_80237524(s32 index, s32 arg1);
s32 fn_802375B0(s32 index);
s32 fn_8023AF14(const Box2f* box, s32 layer, f32 arg2, u8 arg3);          /* player in the box, or -1 */
s32 fn_8023B8E4(const Box2f* box, s32 layer, const Vec2f* pos, s32 arg3); /* player in the box, or -1 */
UnkScene* fn_802D6A9C(void);
u8 fn_8030C210(void* self, const Vec3f* pos);
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)self = *(__vec2x32float__*)self + *(const __vec2x32float__*)other;
    self->z += other->z;
}

static inline void Box2f_move(Box2f* self, const Vec2f* offset) {
    self->min.x += offset->x;
    self->min.y += offset->y;
    self->max.x += offset->x;
    self->max.y += offset->y;
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

/* scene flag of the actor's layer: it moves in y instead of z there */
static inline u8 UnkActor_getSceneUnk131DF(const UnkActor* self) {
    s32 layer = self->mLayer;

    return UnkScene_getUnk131DF(fn_802D6A9C(), layer);
}

static inline void UnkActor_hitPlayer(UnkActor* self, s32 player) {
    if (fn_802375B0(player) == 0x180) {
        fn_80230EB8(player, 0x12);
    }
    if (self->mParams == 0) {
        fn_80237524(player, 0xC0);
    } else {
        fn_80237524(player, 0x30);
    }
    self->unk_0x11C = 0;
}

void fn_8037D8F4(UnkActor* self) {
    Box2f box;
    Vec3f probe;
    Vec3f shadowPos;
    Vec2f oldPos;
    s32 touched;
    s32 swept;

    Vec2f_set(&oldPos, self->mPos.x, self->mPos.y);
    Vec3f_add(&self->mPos, &self->mVelocity);

    self->mTimer--;
    if (self->mTimer <= 0) {
        self->unk_0x11C = 0;
        return;
    }

    switch (self->mState) {
        case 2:
            break;
        case 0:
            if (UnkActor_getSceneUnk131DF(self)) {
                self->mVelocity.y += lbl_80543098;
                if (self->mVelocity.y > lbl_80543090) {
                    self->mState = 1;
                }
            } else {
                self->mVelocity.z -= lbl_80543098;
                if (self->mVelocity.z < lbl_80543090) {
                    self->mState = 1;
                }
            }
            break;
        case 1:
            if (UnkActor_getSceneUnk131DF(self)) {
                f32 offset;

                self->mVelocity.y += lbl_80543098;
                offset = self->mParams == 0 ? lbl_8054309C : lbl_805430A0;
                Vec3f_set(&probe, self->mPos.x, self->mPos.y + offset, self->mPos.z);
                if (FALSE) {
                    self->mBounces--;
                    if (self->mBounces <= 0) {
                        self->mVelocity.y = lbl_80543090;
                        self->mState = 2;
                    } else {
                        self->mVelocity.y = lbl_805430A4 * self->mBounces;
                        self->mState = 0;
                    }
                }
            } else {
                self->mVelocity.z -= lbl_80543098;
                if (self->mPos.z <= lbl_80543090) {
                    self->mBounces--;
                    self->mPos.z = lbl_80543090;
                    if (self->mBounces <= 0) {
                        self->mVelocity.z = lbl_80543090;
                        self->mState = 2;
                    } else {
                        self->mVelocity.z = lbl_805430A8 * self->mBounces;
                        self->mState = 0;
                    }
                }
            }
            break;
    }

    box.min.x = self->mHitBox.min.x;
    box.min.y = self->mHitBox.min.y;
    box.max.x = self->mHitBox.max.x;
    box.max.y = self->mHitBox.max.y;
    Box2f_move(&box, &oldPos);

    swept = fn_8023B8E4(&box, self->mLayer, &oldPos, 1);
    if (lbl_8053AAF8->unk_0x7F != 0) {
        touched = fn_8023AF14(&box, self->mLayer, lbl_80543090, 0);
        if (touched >= 0 && fn_80236B50(touched)) {
            touched = -1;
        }
        if (swept >= 0 && fn_80236B50(swept)) {
            swept = -1;
        }
    } else {
        touched = fn_8023AF14(&box, self->mLayer, lbl_80543090, 1);
    }

    if (touched >= 0) {
        UnkActor_hitPlayer(self, touched);
    } else if (swept >= 0) {
        UnkActor_hitPlayer(self, swept);
    }

    if (self->mLayer < 8) {
        Vec3f_set(&shadowPos, self->mPos.x, self->mPos.y - self->mPos.z, lbl_80543090);
        fn_8030C210(lbl_8053AB10->unk_0x24, &shadowPos);
    }
}
