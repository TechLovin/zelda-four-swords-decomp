// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;

        z = other.z;
        *(__vec2x32float__*)&x = xy;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x230 - 0x8];
    /* 0x230 */ u32 flags;
    /* 0x234 */ u8 unk_0x234[0x32C - 0x234];
    /* 0x32C */ Vec2f unk_0x32C; // target position
    /* 0x334 */ u8 unk_0x334[0x33C - 0x334];
    /* 0x33C */ s16 mAngle; // 0x8000 is half a turn
    /* 0x33E */ u8 unk_0x33E[0x358 - 0x33E];
    /* 0x358 */ UnkRoute route;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    u8 unk_0x00[0xB4];
    u32 mRandomSeed;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053EEC8; /* 1.0f */
extern const f32 lbl_8053EED8; /* 0.5f */
extern const f32 lbl_8053EEE0; /* 1.0f / 32768.0f */
extern const f32 lbl_8053EEFC; /* 32768.0f / 3.1415927f */

extern "C" {
extern f32 lbl_80534C00[]; /* atan table */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
RingIndex* fn_80214244(UnkRoute* route);
u8 fn_800FD5E8(RingIndex* index, u8 idx);
/* Steps the index by delta. */
void fn_800FD818(RingIndex* index, s8 delta);
/* Layer of entry idx (0xFF: the current one). */
s32 fn_800FE25C(RingIndex* index, u8 idx);
/* Position of entry idx (0xFF: the current one). */
Vec3f fn_800FE294(RingIndex* index, u8 idx);
void fn_801C844C(UnkActor* self);
void fn_801C8C84(UnkActor* self, u8 arg1, u8 arg2);
s32 fn_801D02E0(UnkActor* self, const Vec2f* target); /* angle to the position */
void fn_801C7F98(UnkActor* self);
}

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

/* Size of an angle, in half turns. */
static inline f32 angleSize(s16 angle) {
    return lbl_8053EEE0 * fabsf(angle);
}

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053EEFC;
}

static inline s32 UnkActor_getLayer(UnkActor* self) {
    return self->mLayer;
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053EEC8;
}

static inline u8 RingIndex_getIndex(RingIndex* self) {
    return self->index;
}

static inline void RingIndex_setIndex(RingIndex* self, u8 index) {
    if (index < self->count) {
        self->index = index;
    }
}

static inline void RingIndex_setReversed(RingIndex* self, u8 reversed) {
    self->reversed = reversed;
}

/* Indices of the entries before and after the current one. */
static inline void UnkRoute_getNeighbours(UnkRoute* self, u8* prev, u8* next) {
    u8 index = RingIndex_getIndex(fn_80214244(self));
    u8 nextIndex;
    u8 prevIndex;

    fn_800FD818(fn_80214244(self), 1);
    nextIndex = RingIndex_getIndex(fn_80214244(self));
    RingIndex_setIndex(fn_80214244(self), index);
    fn_800FD818(fn_80214244(self), -1);
    prevIndex = RingIndex_getIndex(fn_80214244(self));
    RingIndex_setIndex(fn_80214244(self), index);

    if (prev != NULL) {
        *prev = prevIndex;
    }
    if (next != NULL) {
        *next = nextIndex;
    }
}

/* One of the two neighbours at random, preferring one on the actor's layer (see fn_801C976C). */
static inline u8 UnkActor_pickNeighbour(UnkActor* self) {
    u8 prev;
    u8 next;
    u8 result;

    UnkRoute_getNeighbours(&self->route, &prev, &next);
    if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053EED8) {
        result = next;
        if (UnkActor_getLayer(self) != fn_800FE25C(fn_80214244(&self->route), result)) {
            result = prev;
        }
    } else {
        result = prev;
        if (UnkActor_getLayer(self) != fn_800FE25C(fn_80214244(&self->route), result)) {
            result = next;
        }
    }
    return result;
}

void fn_801C7F98(UnkActor* self) {
    s16 angle;
    u8 prev;
    u8 next;

    fn_801C844C(self);
    fn_801C8C84(self, 0, 0);
    angle = self->mAngle = fn_801D02E0(self, &self->unk_0x32C);
    self->flags &= ~0x20000;

    UnkRoute_getNeighbours(&self->route, &prev, &next);
    if (self->flags & 0x2000000) {
        if (UnkActor_getLayer(self) != fn_800FE25C(fn_80214244(&self->route), prev)) {
            RingIndex_setReversed(fn_80214244(&self->route), TRUE);
        } else if (UnkActor_getLayer(self) != fn_800FE25C(fn_80214244(&self->route), next)) {
            RingIndex_setReversed(fn_80214244(&self->route), FALSE);
        } else {
            RingIndex_setReversed(fn_80214244(&self->route), FALSE);
        }
    } else if (fn_800FD5E8(fn_80214244(&self->route), fn_80214244(&self->route)->index)) {
        if (next == UnkActor_pickNeighbour(self)) {
            RingIndex_setReversed(fn_80214244(&self->route), TRUE);
        } else {
            RingIndex_setReversed(fn_80214244(&self->route), FALSE);
        }
    } else {
        Vec3f nextPos(fn_800FE294(fn_80214244(&self->route), next));
        Vec3f prevPos(fn_800FE294(fn_80214244(&self->route), prev));
        f32 nextX;
        f32 nextY;
        f32 prevX;
        f32 prevY;
        f32 prevTurn;
        f32 nextTurn;

        nextY = nextPos.y - self->unk_0x32C.y;
        nextX = nextPos.x - self->unk_0x32C.x;
        prevY = prevPos.y - self->unk_0x32C.y;
        prevX = prevPos.x - self->unk_0x32C.x;
        prevTurn = fabsf((s16)(angle - atan2Angle(prevX, prevY)));
        nextTurn = fabsf((s16)(angle - atan2Angle(nextX, nextY)));

        if (lbl_8053EEE0 * nextTurn < lbl_8053EEE0 * prevTurn) {
            if (UnkActor_getLayer(self) != fn_800FE25C(fn_80214244(&self->route), prev)) {
                RingIndex_setReversed(fn_80214244(&self->route), TRUE);
            } else {
                RingIndex_setReversed(fn_80214244(&self->route), FALSE);
            }
        } else if (UnkActor_getLayer(self) != fn_800FE25C(fn_80214244(&self->route), next)) {
            RingIndex_setReversed(fn_80214244(&self->route), FALSE);
        } else {
            RingIndex_setReversed(fn_80214244(&self->route), TRUE);
        }
    }
}
