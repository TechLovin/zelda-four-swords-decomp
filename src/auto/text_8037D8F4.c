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

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ u8 (*unk_0x4C)(UnkActor* self, s32 layer, const Vec3f* pos); /* is the position blocked? */
} UnkActorVtable;

/* object that bounces and hurts the players it touches */
struct UnkActor {
    /* 0x000 */ UnkActorVtable* vtable;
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
s32 fn_8023AF14(const Box2f* box, s32 layer, f32 arg2, u8 arg3);            /* player in the box, or -1 */
s32 fn_8023B8E4(const Box2f* box, s32 layer, const Vec2f* pos, s32 arg3); /* player in the box, or -1 */
UnkScene* fn_802D6A9C(void);
u8 fn_8030C210(void* self, const Vec3f* pos);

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
