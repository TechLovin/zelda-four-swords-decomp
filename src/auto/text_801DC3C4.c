// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
}; // size 0xC

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect; // size 0x10

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 index;
} AnimPlayer;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

typedef struct UnkActor_801DC3C4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Rect mRect; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0xF8 - 0x70];
    /* 0x0F8 */ s32 unk_0xF8;
    /* 0x0FC */ u8 unk_0x0FC[0x270 - 0xFC];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x27C */ u8 unk_0x27C[0x2A8 - 0x27C];
    /* 0x2A8 */ u8 unk_0x2A8; // number of hits
} UnkActor_801DC3C4;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053F340; /* 1.0f */
extern const f32 lbl_8053F344; /* 0.0f */
extern const f32 lbl_8053F348; /* 1.5f */
extern const f32 lbl_8053F34C; /* 2.0f */
extern const f32 lbl_8053F350; /* -4.0f */
extern const f32 lbl_8053F354; /* 1.2f */
extern const f32 lbl_8053F358; /* 3.0f */

extern "C" {
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
s32* fn_801DAC6C(void);
void fn_801DADD0(s32* actorId);
void fn_801F0E34(void* actor, u32 soundId, s32 arg2);
s32 fn_801F285C(UnkActor_801DC3C4* self, f32* outPos, s32* outType, s32 arg3, s32 player);
u8 fn_801F37AC(UnkActor_801DC3C4* self, s32 damage, const Vec3f* pos, s32 arg3, s32 type, s32 attacker);
void* fn_801F856C(void); /* actor manager */
UnkActor_801DC3C4* fn_801F666C(void* manager, s32 id);
s32 fn_801F8544(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params);
s32 fn_8023B6CC(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
UnkScene* fn_802D6A9C(void);
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053F340;
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

/* random number in [-1, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomSignedF(UnkStruct_8053AAF8* self) {
    return lbl_8053F34C * UnkStruct_8053AAF8_getRandomF(self) - lbl_8053F340;
}

/* thrown up the screen, for side view layers */
static inline void UnkActor_setSideViewVelocity(UnkActor_801DC3C4* self) {
    Vec3f velocity;

    velocity.z = lbl_8053F344;
    velocity.y = lbl_8053F350 - lbl_8053F34C * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    velocity.x = lbl_8053F348 * UnkStruct_8053AAF8_getRandomSignedF(lbl_8053AAF8);
    Vec3f_copy(&self->mVelocity, &velocity);
}

static inline void UnkActor_setRandomVelocity(UnkActor_801DC3C4* self) {
    Vec3f velocity;

    velocity.z = lbl_8053F358 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + lbl_8053F358;
    velocity.y = lbl_8053F354 * UnkStruct_8053AAF8_getRandomSignedF(lbl_8053AAF8);
    velocity.x = lbl_8053F354 * UnkStruct_8053AAF8_getRandomSignedF(lbl_8053AAF8);
    Vec3f_copy(&self->mVelocity, &velocity);
}

static inline void UnkActor_setVelocity(UnkActor_801DC3C4* self, const Vec3f& velocity) {
    Vec3f_copy(&self->mVelocity, &velocity);
}

static inline s32 spawnActor(s32 type, s32 layer, const Vec3f* pos, s32 params) {
    return fn_801F8544(fn_801F856C(), type, layer, pos, params);
}

extern "C" u8 fn_801DC3C4(UnkActor_801DC3C4* self) {
    u8 isHit = FALSE;

    if (self->mRect.right - self->mRect.left > lbl_8053F344 && self->mRect.bottom - self->mRect.top > lbl_8053F344) {
        for (s32 i = 0; i < 4; i++) {
            s32 type;

            if (i == fn_801F285C(self, 0, &type, 1, i)) {
                fn_8023B6CC(i);
                if (fn_801F37AC(self, 0, fn_8023E724(i), 0, type, i)) {
                    isHit = TRUE;
                    self->unk_0x2A8++;
                    s32 layer = self->mLayer;
                    u32 isSideView = UnkScene_getUnk131DF(fn_802D6A9C(), layer);
                    s32 id = fn_801F8544(fn_801F856C(), 'RUPY', self->mLayer, &self->mPos, 2);
                    if (id >= 0) {
                        UnkActor_801DC3C4* rupee = fn_801F666C(fn_801F856C(), id);

                        if (rupee != NULL) {
                            Vec3f velocity;
                            Vec3f sideViewVelocity;

                            if (isSideView) {
                                sideViewVelocity.z = lbl_8053F344;
                                sideViewVelocity.y = lbl_8053F350 - lbl_8053F34C * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
                                sideViewVelocity.x = lbl_8053F348 * (lbl_8053F34C * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) - lbl_8053F340);
                                Vec3f_copy(&rupee->mVelocity, &sideViewVelocity);
                            } else {
                                velocity.z = lbl_8053F358 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + lbl_8053F358;
                                velocity.y = lbl_8053F354 * (lbl_8053F34C * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) - lbl_8053F340);
                                velocity.x = lbl_8053F354 * (lbl_8053F34C * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) - lbl_8053F340);
                                Vec3f_copy(&rupee->mVelocity, &velocity);
                            }
                        }
                    }
                }
            }
        }
        if (isHit) {
            self->unk_0xF8 = 0;
            self->mVelocity.x = lbl_8053F344;
            self->mVelocity.y = lbl_8053F344;
            self->mVelocity.z = lbl_8053F344;
            self->mPos.z = lbl_8053F344;
            fn_801D22DC(&self->mAnim, 1, 0, 0);
            fn_801F0E34(self, 0x40054, 0);
            fn_801DADD0(fn_801DAC6C());
        }
    }
    return isHit;
}
