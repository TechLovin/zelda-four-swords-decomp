// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 x1;
    /* 0x4 */ f32 y1;
    /* 0x8 */ f32 x2;
    /* 0xC */ f32 y2;
} UnkRect;

typedef struct UnkVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3f;

typedef struct UnkActor_803798D0 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ UnkVec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x60; // relative to mPos
    /* 0x070 */ u8 unk_0x70[0x198 - 0x70];
    /* 0x198 */ s32 mId; // index in the actor manager
    /* 0x19C */ u8 unk_0x19C[0x4];
    /* 0x1A0 */ u32 mType;
} UnkActor_803798D0;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ UnkActor_803798D0* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

UnkActorManager* fn_801F856C(void);

static inline s32 getCount(const UnkActorManager* self) {
    return self->mCount;
}

static inline UnkActor_803798D0* getActor(const UnkActorManager* self, s32 index) {
    return self->mActors[index];
}

static inline void UnkRect_move(UnkRect* rect, f32 x, f32 y) {
    rect->x1 += x;
    rect->y1 += y;
    rect->x2 += x;
    rect->y2 += y;
}

static inline void UnkActor_getRect(const UnkActor_803798D0* self, UnkRect* rect) {
    rect->x1 = self->unk_0x60.x1;
    rect->y1 = self->unk_0x60.y1;
    rect->x2 = self->unk_0x60.x2;
    rect->y2 = self->unk_0x60.y2;
    UnkRect_move(rect, self->mPos.x, self->mPos.y);
}

static inline u8 UnkRect_intersects(const UnkRect* a, const UnkRect* b) {
    u8 result;
    f32 x2;
    f32 y1;
    f32 x1;
    f32 y2;

    x1 = a->x1;
    y1 = a->y1;
    x2 = a->x2;
    y2 = a->y2;

    if (x1 <= b->x1) {
        x1 = b->x1;
    }
    if (y1 <= b->y1) {
        y1 = b->y1;
    }
    if (x2 >= b->x2) {
        x2 = b->x2;
    }
    if (y2 >= b->y2) {
        y2 = b->y2;
    }
    result = FALSE;
    if (x2 >= x1 && y2 >= y1) {
        result = TRUE;
    }
    return result;
}

/* whether the actor is a 'HOUS' or a 'MRTA' that overlaps the rect */
static inline u8 isBlockedBy(const UnkActor_803798D0* actor, const UnkRect* rect) {
    if (actor == NULL) {
        return FALSE;
    }
    if (actor->mType == 'HOUS' || actor->mType == 'MRTA') {
        UnkRect actorRect;

        UnkActor_getRect(actor, &actorRect);
        if (UnkRect_intersects(&actorRect, rect)) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 fn_803798D0(UnkActor_803798D0* self) {
    UnkRect rect;
    s32 count;
    s32 i;

    UnkActor_getRect(self, &rect);

    count = getCount(fn_801F856C());
    for (i = 0; i < count; i++) {
        if (i != self->mId && isBlockedBy(getActor(fn_801F856C(), i), &rect)) {
            return TRUE;
        }
    }
    return FALSE;
}
