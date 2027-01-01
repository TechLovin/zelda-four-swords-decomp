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

typedef struct UnkSub_8021BD18 {
    /* 0x0 */ s32 mFrame;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkSub_8021BD18;

/* A player pulled in by the actor. */
typedef struct UnkStruct_801D789C {
    /* 0x00 */ u8 mIsCaught;
    /* 0x04 */ s32 mCooldown;
    /* 0x08 */ s32 mCaughtTime;
    /* 0x0C */ UnkSub_8021BD18 mAnim;
} UnkStruct_801D789C; // size 0x18

/* See fn_801EB00C. */
typedef struct UnkStruct_801EB950 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ u8 unk_0x0C[0x14 - 0xC];
    /* 0x14 */ f32 mMaxHeight;
    /* 0x18 */ f32 mInnerRadius;
    /* 0x1C */ u8 unk_0x1C[0x60 - 0x1C];
} UnkStruct_801EB950; // size 0x60

/* Same object as the one constructed in text_801D686C.c. */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f mPrevPos;
    /* 0x024 */ u8 unk_0x024[0x114 - 0x24];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x230 - 0x118];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x2A8 - 0x234];
    /* 0x2A8 */ UnkStruct_801D789C mPlayers[4];
    /* 0x308 */ u8 unk_0x308[0x464 - 0x308];
    /* 0x464 */ UnkStruct_801EB950 unk_0x464;
} UnkActor;

extern const f32 lbl_8053F578; /* 0.0f */

u8 fn_801D08B4(UnkActor* self, s32 player, const Vec3f* pos, f32 range); /* is the player in range */
void fn_801D789C(UnkStruct_801D789C* self);
void fn_801EB00C(UnkStruct_801EB950* self, const Vec3f* pos, Vec3f* offset);
void fn_8021BCBC(UnkSub_8021BD18* self);
void fn_8021BD18(UnkSub_8021BD18* self, s32 type);
void fn_8022CB94(s32 player);
void fn_8022CD48(s32 player);
u8 fn_8022D75C(s32 player);
u8 fn_802300EC(s32 player);
u8 fn_80230188(s32 player);
s32 fn_80230224(s32 player, s32 arg1);
s32 fn_80230498(s32 player, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 fn_80230AD4(s32 player);
void fn_80230C6C(s32 player);
s32 fn_80230CFC(s32 player); /* the player's direction */
void fn_80236074(s32 player, s32 arg1, u8 arg2);
u8 fn_80236B50(s32 player);
u8 fn_80236BEC(s32 player);
u8 fn_80238548(s32 player, s32 arg1, Vec2f* direction, s32 arg3);
s32 fn_8023DE58(s32 player); /* the player's layer */
void fn_8023DFF4(s32 player, const Vec3f* velocity);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline s32 UnkActor_getLayer(const UnkActor* self) {
    return self->mLayer;
}
