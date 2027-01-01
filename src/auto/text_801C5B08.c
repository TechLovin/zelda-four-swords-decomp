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

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* An index that steps through [0, count) and wraps at both ends. */
typedef struct RingIndex {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 reversed;
    /* 0x2 */ u8 count;
    /* 0x3 */ u8 index;
} RingIndex;

typedef struct UnkRoute {
    /* 0x000 */ u8 unk_0x0[0x190];
    /* 0x190 */ u8 current;
} UnkRoute;

/* same actor as in text_801C5EBC.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState; // set by fn_801C3B7C
    /* 0x24C */ s32 mTimer; // time spent in the state
    /* 0x250 */ u8 unk_0x250[0x338 - 0x250];
    /* 0x338 */ s32 mTarget; // target index, -1 if none
    /* 0x33C */ s16 mAngle; // 0x8000 is half a turn
    /* 0x33E */ u8 unk_0x33E[0x358 - 0x33E];
    /* 0x358 */ UnkRoute mRoute;
    /* 0x4E9 */ u8 unk_0x4E9[0x524 - 0x4E9];
    /* 0x524 */ u32 unk_0x524;
    /* 0x528 */ u8 unk_0x528[0x598 - 0x528];
    /* 0x598 */ u8 unk_0x598;
    /* 0x599 */ u8 unk_0x599;
    /* 0x59A */ u8 unk_0x59A;
    /* 0x59B */ u8 unk_0x59B[0x5AC - 0x59B];
    /* 0x5AC */ f32 unk_0x5AC; // range in which targets are seen
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053EE68; /* 1.0f */
extern const f32 lbl_8053EE6C; /* 0.6f */
extern const f32 lbl_8053EE70; /* 0.5f */
extern const f32 lbl_8053EE74; /* 1024.0f */
extern const f32 lbl_8053EE78; /* 1.0f / 32768.0f */
extern const f32 lbl_8053EE7C; /* 0.3f */
extern const f32 lbl_8053EE80; /* 0.05f */

BOOL fn_800FD5E8(RingIndex* index, u8 idx);
/* Position of entry idx (0xFF: the current one). */
void fn_800FE294(Vec3f* dst, RingIndex* index, u8 idx);
/* Makes the entry of the layer nearest to pos the current one. */
u8 fn_800FE2E4(RingIndex* index, const Vec3f* pos, s32 layer);
void fn_801C3B7C(void* arg0, u32 arg1); // sets the actor's state
u8 fn_801C5340(UnkActor* self);
void fn_801C5EBC(UnkActor* self, s32 idx, u8 start);
void fn_801C6260(UnkActor* self);
u8 fn_801CC9F8(const Vec3f* pos, s32 layer);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
s32 fn_801D0280(UnkActor* self, s32 idx); /* angle to the target */
s16 fn_801D02E0(UnkActor* self, const Vec2f* target); /* angle to the position */
s32 fn_801D05F8(UnkActor* self, const Vec3f* pos, f32 range); /* closest player, -1 if none */
u8 fn_801D0DD4(UnkActor* self);
RingIndex* fn_80214244(UnkRoute* route);
UnkScene* fn_802D6A9C(void);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline u8 isSideView(s32 layer) {
    return UnkScene_getUnk131DF(fn_802D6A9C(), layer);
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053EE68;
}

/* random integer in [-range, range] */
static inline s32 getRandomAround(s32 range) {
    return fn_801CD664(range * 2 + 1) - range;
}

/* Size of an angle, in half turns. */
static inline f32 angleSize(s16 angle) {
    return lbl_8053EE78 * fabsf(angle);
}

static inline u8 RingIndex_getIndex(RingIndex* self) {
    return self->index;
}

static inline void RingIndex_setIndex(RingIndex* self, u8 index) {
    if (index < self->count) {
        self->index = index;
    }
}

static inline s32 UnkRoute_findNearest(UnkRoute* self, const Vec3f* pos, const s32* layer) {
    RingIndex* index = fn_80214244(self);

    return fn_800FE2E4(index, pos, *layer);
}

/* Whether the actor is at an entry of its route from which it should follow it. */
static inline u8 UnkActor_checkRoute(UnkActor* self) {
    u8 result = FALSE;

    if (self->unk_0x599 == 0) {
        Vec3f pos;
        Vec3f selfPos;
        Vec3f entryPos;
        u8 current;
        u8 nearest;
        f32 dx;
        f32 dy;

        /* the entry nearest to the actor; the current entry stays the same */
        current = RingIndex_getIndex(fn_80214244(&self->mRoute));
        Vec3f_copy(&selfPos, &self->mPos);
        nearest = UnkRoute_findNearest(&self->mRoute, &selfPos, &self->mLayer);
        RingIndex_setIndex(fn_80214244(&self->mRoute), current);

        fn_800FE294(&entryPos, fn_80214244(&self->mRoute), nearest);
        Vec3f_copy(&pos, &entryPos);
        dx = pos.x - self->mPos.x;
        dy = pos.y - self->mPos.y;
        if (square(dx) + square(dy) <= lbl_8053EE74) {
            if ((u8)fn_800FD5E8(fn_80214244(&self->mRoute), nearest)) {
                result = TRUE;
            } else if (angleSize(self->mAngle - fn_801D02E0(self, (const Vec2f*)&pos)) <= lbl_8053EE7C &&
                       UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053EE80) {
                result = TRUE;
            }
        }
    }
    return result;
}

/* Walks around while the target is in range. */
static inline void UnkActor_walk(UnkActor* self, s32 target, u8 start) {
    self->mTarget = target;
    fn_801C6260(self);
    if (self->mState == 0x1B) {
        if (self->unk_0x59A == 0 && self->mTimer >= 240 && fn_801D0DD4(self) && !(self->unk_0x524 & 0x40)) {
            s32 layer = self->mLayer;

            if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) && !fn_801CC9F8(&self->mPos, self->mLayer)) {
                if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053EE70) {
                    self->mAngle = 0x4000;
                } else {
                    self->mAngle = -0x4000;
                }
            } else {
                self->mAngle = fn_801D0280(self, target);
                self->mAngle += getRandomAround(0x2000);
            }
            fn_801C3B7C(self, 0x1C);
            self->unk_0x59A = 180;
        } else if (UnkActor_checkRoute(self)) {
            self->mFlags |= 0x200000;
            fn_801C3B7C(self, 0x11);
            self->mFlags &= ~0x200000;
            self->unk_0x598 = 120;
        } else {
            fn_801C5EBC(self, target, start);
        }
    }
}

void fn_801C5B08(UnkActor* self, u8 start) {
    s32 player;
    s32 target;

    if (fn_801C5340(self)) {
        self->mFlags |= 0x2000000;
        fn_801C3B7C(self, 0x1E);
        return;
    }

    player = fn_801D05F8(self, &self->mPos, self->unk_0x5AC);
    if (player < 0) {
        if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053EE6C) {
            fn_801C3B7C(self, 0xF);
        } else {
            fn_801C3B7C(self, 0x11);
        }
        return;
    }

    target = player;
    self->mTarget = target;
    fn_801C6260(self);
    if (self->mState == 0x1B) {
        if (self->unk_0x59A == 0 && self->mTimer >= 240 && fn_801D0DD4(self) && !(self->unk_0x524 & 0x40)) {
            if (isSideView(self->mLayer) && !fn_801CC9F8(&self->mPos, self->mLayer)) {
                if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053EE70) {
                    self->mAngle = 0x4000;
                } else {
                    self->mAngle = -0x4000;
                }
            } else {
                self->mAngle = fn_801D0280(self, target);
                self->mAngle += getRandomAround(0x2000);
            }
            fn_801C3B7C(self, 0x1C);
            self->unk_0x59A = 180;
        } else if (UnkActor_checkRoute(self)) {
            self->mFlags |= 0x200000;
            fn_801C3B7C(self, 0x11);
            self->mFlags &= ~0x200000;
            self->unk_0x598 = 120;
        } else {
            fn_801C5EBC(self, target, start);
        }
    }
}
