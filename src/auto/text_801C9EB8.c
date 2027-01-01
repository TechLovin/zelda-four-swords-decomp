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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x70 - 0x18];
    /* 0x070 */ UnkRect unk_0x070;
    /* 0x080 */ u8 unk_0x080[0x230 - 0x80];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState; /* set by fn_801C3B7C */
} UnkActor;

extern const f32 lbl_8053EF20; /* 0.0f */

void fn_801C3B7C(void* arg0, u32 arg1); // sets the actor's state
u8 fn_801C53C4(UnkActor* self);
u8 fn_801CC538(s32 index, const Vec2f* pos, Vec3f* outDelta, s32* outId);
u8 fn_801CC640(s32 playerIndex, s32* outId, Vec3f* pos);
u8 fn_801CC820(s32 playerIndex, Vec3f* pos);
void fn_801F317C(UnkActor* actor, UnkRect* rect);
u8 fn_801F37AC(UnkActor* self, s32 damage, const Vec3f* pos, s32 arg3, s32 type, s32 attacker);
/* these return the index of the player whose hit box touches rect, or < 0 */
s32 fn_8023AA18(const UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AC74(UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AD54(UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AE34(UnkRect* rect, s32 layer, Vec2f* outPos);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline void Vec3f_sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    Vec3f diff;

    Vec3f_copy(&diff, a);
    Vec3f_subFrom(&diff, b);
    Vec3f_copy(dst, &diff);
}
