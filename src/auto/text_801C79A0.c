// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f mPrevPos;
    /* 0x024 */ u8 unk_0x024[0x230 - 0x24];
    /* 0x230 */ u32 flags;
    /* 0x234 */ u8 unk_0x234[0x32C - 0x234];
    /* 0x32C */ Vec3f unk_0x32C; // position of the current route entry
    /* 0x338 */ u8 unk_0x338[0x358 - 0x338];
    /* 0x358 */ UnkRoute route;
    /* 0x4E9 */ u8 unk_0x4E9[0x524 - 0x4E9];
    /* 0x524 */ u32 unk_0x524;
    /* 0x528 */ u8 unk_0x528[0x55D - 0x528];
    /* 0x55D */ u8 unk_0x55D;
    /* 0x55E */ u8 unk_0x55E[0x56C - 0x55E];
    /* 0x56C */ s32 unk_0x56C; // layer of unk_0x570
    /* 0x570 */ Vec3f unk_0x570;
    /* 0x57C */ s32 unk_0x57C; // layer of unk_0x580
    /* 0x580 */ Vec3f unk_0x580;
    /* 0x58C */ s32 unk_0x58C;
} UnkActor;

u8 fn_800FD594(RingIndex* index, u8 idx);
/* Steps the index by delta. */
void fn_800FD818(RingIndex* index, s8 delta);
/* Collects the indices of the entries on a layer; returns how many there are. */
u8 fn_800FD894(RingIndex* index, s32 layer, u8* out, s32 max);
/* Layer of entry idx (0xFF: the current one). */
s32 fn_800FE25C(RingIndex* index, u8 idx);
/* Position of entry idx (0xFF: the current one). */
void fn_800FE294(Vec3f* dst, RingIndex* index, u8 idx);
void fn_801C3B7C(void* arg0, u32 arg1); // sets the actor's state
void fn_801C8C84(UnkActor* self, u8 arg1, u8 arg2);
u8 fn_801CD2F8(s32 layer);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
RingIndex* fn_80214244(UnkRoute* route);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

/* same as fn_801C8BC4 */
static inline void UnkActor_resetCount(UnkActor* self, u8 arg1) {
    if (arg1) {
        u8 indices[0x30];
        s32 count = fn_800FD894(fn_80214244(&self->route), self->mLayer, indices, 0x30);

        if (count <= 3) {
            self->unk_0x55D = 1;
        } else {
            u8 max;

            self->unk_0x55D = fn_801CD664(4) + 1;
            if (self->unk_0x524 & 0x100) {
                self->unk_0x55D++;
            }
            max = count - 2;
            if (max >= self->unk_0x55D) {
                max = self->unk_0x55D;
            }
            self->unk_0x55D = max;
        }
    } else {
        self->unk_0x55D = fn_801CD664(12) + 1;
    }
}

static inline void UnkActor_stepRoute(UnkActor* self) {
    s8 delta = 1;

    if (fn_80214244(&self->route)->reversed) {
        delta = -1;
    }
    fn_800FD818(fn_80214244(&self->route), delta);
}
