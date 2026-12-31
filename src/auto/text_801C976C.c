// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

extern "C" u8 fn_801C976C(struct UnkActor* self);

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

/* Index delta steps away from the current one, which is restored afterwards. */
static inline u8 UnkRoute_peekIndex(UnkRoute* self, u8 current, s8 delta) {
    u8 index;

    fn_800FD818(fn_80214244(self), delta);
    index = RingIndex_getIndex(fn_80214244(self));
    RingIndex_setIndex(fn_80214244(self), current);
    return index;
}

/* Indices of the entries before and after the current one. */
static inline void UnkRoute_getNeighbours(UnkRoute* self, u8* prev, u8* next) {
    u32 index = RingIndex_getIndex(fn_80214244(self));
    u8 nextIndex = UnkRoute_peekIndex(self, index, 1);
    u8 prevIndex = UnkRoute_peekIndex(self, index, -1);

    if (prev != NULL) {
        *prev = prevIndex;
    }
    if (next != NULL) {
        *next = nextIndex;
    }
}

u8 fn_801C976C(UnkActor* self) {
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
