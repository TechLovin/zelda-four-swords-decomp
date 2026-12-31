// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec3 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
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
    /* 0x00C */ UnkVec3 mPos;
    /* 0x018 */ u8 unk_0x18[0x230 - 0x18];
    /* 0x230 */ u32 flags;
    /* 0x234 */ u8 unk_0x234[0x32C - 0x234];
    /* 0x32C */ UnkVec3 target;
    /* 0x338 */ u8 unk_0x338[0x358 - 0x338];
    /* 0x358 */ UnkRoute route;
} UnkActor;

extern const f32 lbl_8053EEC8; /* 1.0f */

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

RingIndex* fn_80214244(UnkRoute* route);
u8 fn_800FD548(RingIndex* index, u8 idx);
UnkScene* fn_802D6A9C(void);
u8 fn_801CF888(UnkActor* self, const UnkVec3* from, const UnkVec3* to, s32 layer);

void fn_801C7EE4(UnkActor* self) {
    if (!(self->flags & 0x2000000) && fn_800FD548(fn_80214244(&self->route), 0xFF)) {
        s32 layer = self->mLayer;

        if ((UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0 &&
             fabsf(self->mPos.y - self->target.y) > lbl_8053EEC8) ||
            fn_801CF888(self, &self->mPos, &self->target, self->mLayer)) {
            self->flags |= 0x400000;
        }
    }
}
