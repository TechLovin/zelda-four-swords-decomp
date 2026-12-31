// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on
#pragma use_lmw_stmw on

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

    bool setIndex(u8 value) {
        if (value >= count) {
            return false;
        }
        index = value;
        return true;
    }
} RingIndex;

typedef struct UnkRoute {
    /* 0x000 */ u8 unk_0x0[0x190];
    /* 0x190 */ u8 current;
} UnkRoute;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ u32 flags;
    /* 0x234 */ u8 unk_0x234[0x2A8 - 0x234];
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ u8 unk_0x2AC[0x32C - 0x2AC];
    /* 0x32C */ Vec3f unk_0x32C;
    /* 0x338 */ u8 unk_0x338[0x33C - 0x338];
    /* 0x33C */ s16 unk_0x33C; // angle
    /* 0x33E */ u8 unk_0x33E[0x358 - 0x33E];
    /* 0x358 */ UnkRoute route;
    /* 0x4E9 */ u8 unk_0x4E9[0x524 - 0x4E9];
    /* 0x524 */ u32 unk_0x524;
} UnkActor;

extern "C" {
RingIndex* fn_80214244(UnkRoute* route);
/* Whether one of the two entries has flag 0x8 and the other flag 0x10. */
u8 fn_800FD4C0(RingIndex* index, u8 idx0, u8 idx1);
/* Steps the index by delta. */
void fn_800FD818(RingIndex* index, s8 delta);
/* Position of entry idx (0xFF: the current one). */
void fn_800FE294(Vec3f* dst, RingIndex* index, u8 idx);
void fn_801C3B7C(void* arg0, u32 arg1); // sets the actor's state
void fn_801C8B50(UnkActor* self);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801C71BC(UnkActor* self);
}

/* random integer in [-range, range] */
static inline s32 getRandomAround(s32 range) {
    return fn_801CD664(range * 2 + 1) - range;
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

/* Indices of the entries before and after the current one, and the current one itself. */
static inline void UnkRoute_getNeighbours(UnkRoute* self, u8* prev, u8* current, u8* next) {
    u8 index = RingIndex_getIndex(fn_80214244(self));
    u8 nextIndex;
    u8 prevIndex;

    fn_800FD818(fn_80214244(self), 1);
    nextIndex = RingIndex_getIndex(fn_80214244(self));
    fn_80214244(self)->setIndex(index);
    fn_800FD818(fn_80214244(self), -1);
    prevIndex = RingIndex_getIndex(fn_80214244(self));
    fn_80214244(self)->setIndex(index);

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

/* Moves on to the current entry when it joins two entries of different kinds. */
static inline u8 UnkActor_checkRoute(UnkActor* self) {
    u8 result = FALSE;
    u8 prev;
    u8 current;
    u8 next;

    UnkRoute_getNeighbours(&self->route, &prev, &current, &next);
    if (fn_800FD4C0(fn_80214244(&self->route), current, prev) ||
        fn_800FD4C0(fn_80214244(&self->route), current, next)) {
        Vec3f pos;

        self->unk_0x2A8 = 0;
        self->flags &= ~0x21000;
        self->flags |= 0x400000;
        fn_800FE294(&pos, fn_80214244(&self->route), 0xFF);
        self->unk_0x32C.x = pos.x;
        self->unk_0x32C.y = pos.y;
        self->unk_0x32C.z = pos.z;
        result = TRUE;
    }
    return result;
}

void fn_801C71BC(UnkActor* self) {
    self->flags &= ~0x100000;
    if ((self->flags & 0x2000000) || !UnkActor_checkRoute(self)) {
        fn_801C8B50(self);
        self->unk_0x33C += getRandomAround(0x2000);
        if (!(self->unk_0x524 & 0x40)) {
            fn_801C3B7C(self, 0x1C);
        }
    }
}
