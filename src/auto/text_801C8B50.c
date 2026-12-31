// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2 {
    f32 x;
    f32 y;
} UnkVec2;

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
    /* 0x2A8 */ s32 waypointCount;
    /* 0x2AC */ UnkVec2 waypoints[16];
    /* 0x32C */ UnkVec2 target;
    /* 0x334 */ f32 targetZ;
    /* 0x338 */ u8 unk_0x338[4];
    /* 0x33C */ s16 targetAngle;
    /* 0x33E */ u8 unk_0x33E[0x358 - 0x33E];
    /* 0x358 */ UnkRoute route;
} UnkActor;

RingIndex* fn_80214244(UnkRoute* route);
void fn_800FDE38(RingIndex* index);
void fn_801C8C84(UnkActor* self, u8 arg1, u8 arg2);
s32 fn_801D02E0(UnkActor* self, const UnkVec2* target);

static inline void clearFlags(UnkActor* self, u32 mask) {
    self->flags &= ~mask;
}

static inline void updateTargetAngle(UnkActor* self) {
    self->targetAngle = fn_801D02E0(self, &self->target);
    self->flags &= ~0x20000;
}

void fn_801C8B50(UnkActor* self) {
    self->waypointCount = 0;
    self->flags &= ~0x1000;
    fn_800FDE38(fn_80214244(&self->route));
    fn_801C8C84(self, 0, 0);
    self->targetAngle = fn_801D02E0(self, &self->target);
    self->flags &= ~0x20000;
}
