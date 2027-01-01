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
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x94 - 0x18];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x194 - 0x96];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ u8 unk_0x250[0x2BC - 0x250];
    /* 0x2BC */ s32 mChildId;
    /* 0x2C0 */ s32 unk_0x2C0;
} UnkActor;

extern u8 lbl_8053AC30;
extern const f32 lbl_8053F4D4; /* 0.0f */

u8 fn_801CC538(s32 index, const Vec2f* pos, Vec3f* outDelta, s32* outId);
u8 fn_801CC640(s32 playerIndex, s32* outId, Vec3f* pos);
u8 fn_801CC820(s32 playerIndex, Vec3f* pos);
void fn_801E1594(UnkActor* self, s32 state);
u8 fn_801E1CF8(UnkActor* self);
u8 fn_801E1DE8(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_801F317C(UnkActor* actor, UnkRect* rect);
u8 fn_801F37AC(UnkActor* self, s32 damage, const Vec3f* pos, s32 arg3, s32 type, s32 attacker);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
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

static inline BOOL isFlag(const UnkActor* self, u32 flag) {
    return self->mFlags & flag;
}

static inline void releaseChild(UnkActor* self) {
    self->mFlags &= ~0x100000;
    if (!(self->mFlags & 0x80000) && self->mChildId >= 0) {
        UnkActor* child;

        fn_801F0E34(self, 0x5001A, 0);
        child = fn_801F666C(fn_801F856C(), self->mChildId);
        if (child != NULL) {
            child->unk_0x094 = 0;
            child->unk_0x194 = 0;
        }
        self->mChildId = -1;
        self->unk_0x2C0 = 0;
        self->mFlags &= ~0x8000;
    }
}
