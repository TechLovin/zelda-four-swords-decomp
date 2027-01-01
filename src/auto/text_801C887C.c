// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

typedef struct Vec3f {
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
    /* 0x008 */ u8 unk_0x8[0x358 - 0x8];
    /* 0x358 */ UnkRoute route;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    u8 unk_0x00[0xB4];
    u32 mRandomSeed;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053EEC8; /* 1.0f */
extern const f32 lbl_8053EED8; /* 0.5f */

extern "C" {
RingIndex* fn_80214244(UnkRoute* route);
/* Steps the index by delta. */
void fn_800FD818(RingIndex* index, s8 delta);
/* Layer of entry idx (0xFF: the current one). */
s32 fn_800FE25C(RingIndex* index, u8 idx);
/* Position of entry idx (0xFF: the current one). */
void fn_800FE294(Vec3f* dst, RingIndex* index, u8 idx);
u8 fn_801CCB1C(const Vec3f* pos, s32 layer);
void fn_801C887C(UnkActor* self);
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

static inline u8 UnkRoute_getIndex(UnkRoute* self) {
    return RingIndex_getIndex(fn_80214244(self));
}

static inline void UnkRoute_setIndex(UnkRoute* self, u8 index) {
    RingIndex_setIndex(fn_80214244(self), index);
}

static inline void UnkRoute_step(UnkRoute* self, s8 delta) {
    fn_800FD818(fn_80214244(self), delta);
}

/* Steps to the entries before and after the current one, index, which is restored after each step. */
static inline void UnkRoute_findNeighbours(UnkRoute* self, s32 index, u8* prev, u8* current, u8* next) {
    u8 nextIndex;
    u8 prevIndex;

    UnkRoute_step(self, 1);
    nextIndex = UnkRoute_getIndex(self);
    UnkRoute_setIndex(self, index);
    UnkRoute_step(self, -1);
    prevIndex = UnkRoute_getIndex(self);
    UnkRoute_setIndex(self, index);

    if (prev != NULL) {
        *prev = prevIndex;
    }
    if (current != NULL) {
        *current = index;
    }
    if (next != NULL) {
        *next = nextIndex;
    }
}

/* Indices of the entries before and after the current one, and the current one itself. */
static inline void UnkRoute_getNeighbours(UnkRoute* self, u8* prev, u8* current, u8* next) {
    u8 index = UnkRoute_getIndex(self);

    UnkRoute_findNeighbours(self, index, prev, current, next);
}

void fn_801C887C(UnkActor* self) {
    Vec3f pos;

    fn_800FE294(&pos, fn_80214244(&self->route), 0xFF);
    if (fn_801CCB1C(&pos, self->mLayer)) {
        u8 prev;
        u8 current;
        u8 next;

        UnkRoute_getNeighbours(&self->route, &prev, &current, &next);
        if (UnkActor_getLayer(self) != fn_800FE25C(fn_80214244(&self->route), prev)) {
            UnkRoute_setIndex(&self->route, next);
        } else if (UnkActor_getLayer(self) != fn_800FE25C(fn_80214244(&self->route), next)) {
            UnkRoute_setIndex(&self->route, prev);
        } else if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053EED8) {
            Vec3f prevPos;

            fn_800FE294(&prevPos, fn_80214244(&self->route), prev);
            if (fn_801CCB1C(&prevPos, self->mLayer)) {
                UnkRoute_setIndex(&self->route, next);
            } else {
                UnkRoute_setIndex(&self->route, prev);
            }
        } else {
            Vec3f nextPos;

            fn_800FE294(&nextPos, fn_80214244(&self->route), next);
            if (fn_801CCB1C(&nextPos, self->mLayer)) {
                UnkRoute_setIndex(&self->route, prev);
            } else {
                UnkRoute_setIndex(&self->route, next);
            }
        }
        if (UnkActor_getLayer(self) != fn_800FE25C(fn_80214244(&self->route), 0xFF)) {
            UnkRoute_setIndex(&self->route, current);
        }
    }
}
