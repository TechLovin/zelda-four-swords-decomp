// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

typedef struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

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
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x230 - 0x18];
    /* 0x230 */ u32 flags;
    /* 0x234 */ u8 unk_0x234[0x358 - 0x234];
    /* 0x358 */ UnkRoute route;
    /* 0x4E9 */ u8 unk_0x4E9[0x524 - 0x4E9];
    /* 0x524 */ u32 unk_0x524;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    u8 unk_0x00[0xB4];
    u32 mRandomSeed;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053EEC8; /* 1.0f */
extern const f32 lbl_8053EED8; /* 0.5f */
extern const f32 lbl_8053EF00; /* 0.4f */

extern "C" {
RingIndex* fn_80214244(UnkRoute* route);
u8 fn_800FD5E8(RingIndex* index, u8 idx);
/* Steps the index by delta. */
void fn_800FD818(RingIndex* index, s8 delta);
/* Layer of entry idx (0xFF: the current one). */
s32 fn_800FE25C(RingIndex* index, u8 idx);
/* Position of entry idx (0xFF: the current one). */
void fn_800FE294(Vec3f* dst, RingIndex* index, u8 idx);
/* Entry of the layer nearest to pos. */
u8 fn_800FE2E4(RingIndex* index, const Vec3f* pos, s32 layer);
void fn_801C887C(UnkActor* self);
u8 fn_801CF888(UnkActor* self, const Vec3f* from, const Vec3f* to, s32 layer); /* is the way blocked? */
UnkScene* fn_802D6A9C(void);
void fn_801C844C(UnkActor* self);
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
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

static inline void UnkRoute_setIndex(UnkRoute* self, u8 index) {
    RingIndex_setIndex(fn_80214244(self), index);
}

/* Entry of the actor's layer nearest to it. */
static inline u8 UnkActor_getNearestEntry(UnkActor* self) {
    Vec3f pos(self->mPos);

    return fn_800FE2E4(fn_80214244(&self->route), &pos, self->mLayer);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

/* Position of entry idx. */
static inline Vec3f RingIndex_getPosition(RingIndex* self, u8 idx) {
    Vec3f pos;

    fn_800FE294(&pos, self, idx);
    return pos;
}

/* Position of entry idx of the route. */
static inline void UnkRoute_getPosition(UnkRoute* self, Vec3f* dst, u8 idx) {
    Vec3f pos;

    fn_800FE294(&pos, fn_80214244(self), idx);
    Vec3f_copy(dst, &pos);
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

void fn_801C844C(UnkActor* self) {
    UnkActor_getNearestEntry(self);
    if (!(self->flags & 0x2000000)) {
        if ((self->unk_0x524 & 0x100) &&
            fn_800FD5E8(fn_80214244(&self->route), fn_80214244(&self->route)->index)) {
            UnkRoute_setIndex(&self->route, UnkActor_pickNeighbour(self));
        }
        if (!(self->flags & 0x200000)) {
            s32 layer = self->mLayer;

            if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
                fn_801C887C(self);
            } else if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053EF00) {
                u8 prev;
                u8 next;

                UnkRoute_getNeighbours(&self->route, &prev, &next);
                if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053EED8) {
                    if (UnkActor_getLayer(self) == fn_800FE25C(fn_80214244(&self->route), prev)) {
                        Vec3f prevPos;

                        UnkRoute_getPosition(&self->route, &prevPos, prev);
                        if (!fn_801CF888(self, &self->mPos, &prevPos, self->mLayer)) {
                            UnkRoute_setIndex(&self->route, prev);
                        }
                    }
                } else if (UnkActor_getLayer(self) == fn_800FE25C(fn_80214244(&self->route), next)) {
                    Vec3f nextPos;

                    UnkRoute_getPosition(&self->route, &nextPos, next);
                    if (!fn_801CF888(self, &self->mPos, &nextPos, self->mLayer)) {
                        UnkRoute_setIndex(&self->route, next);
                    }
                }
            }
        }
    }
}
