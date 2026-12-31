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

static inline u8 RingIndex_getIndex(RingIndex* self) {
    return self->index;
}

static inline void RingIndex_setIndex(RingIndex* self, u8 index) {
    if (index < self->count) {
        self->index = index;
    }
}
