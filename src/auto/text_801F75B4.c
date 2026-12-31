/* Functions from 0x801F75B4 to 0x801F7B18, found by decomp-toolkit. */
#include "common.h"

#pragma cplusplus on

extern const f32 lbl_8053F824; /* 1000000.0f */

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct UnkActor_801F75B4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec2f mPosition;
    /* 0x014 */ u8 unk_0x014[0x11C - 0x14];
    /* 0x11C */ bool unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x4];
    /* 0x1A0 */ u32 unk_0x1A0;
    /* 0x1A4 */ u8 unk_0x1A4[0x4];
    /* 0x1A8 */ u8 unk_0x1A8;
} UnkActor_801F75B4;

typedef struct UnkManager_801F75B4 {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_801F75B4* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkManager_801F75B4;

typedef struct UnkRect_801F75B4 {
    /* 0x0 */ Vec2f mMin;
    /* 0x8 */ Vec2f mMax;

    bool isInside(const Vec2f& pos) const {
        return pos.x >= mMin.x && pos.y >= mMin.y && pos.x < mMax.x && pos.y < mMax.y;
    }
} UnkRect_801F75B4;

static inline s32 getCount(const UnkManager_801F75B4* self) { return self->mCount; }
static inline UnkActor_801F75B4* getActor(const UnkManager_801F75B4* self, s32 index) { return self->mActors[index]; }
static inline void setActive(UnkActor_801F75B4* actor, bool active) { actor->unk_0x11C = active; }

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 distanceSquared(const Vec2f* a, const Vec2f* b) {
    return square(a->x - b->x) + square(a->y - b->y);
}

extern f32 lbl_80539D40[]; /* __float_max */
extern "C" u8 fn_801F75B4(UnkManager_801F75B4* self, s32 arg1, const UnkRect_801F75B4* rect) {
    UnkActor_801F75B4* actor;
    s32 i;
    BOOL result = TRUE;
    s32 actorCount = getCount(self);

    for (i = 0; i < actorCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C == true && arg1 == actor->unk_0x004 && actor->unk_0x1A8 == 1 &&
            rect->isInside(actor->mPosition) == true) {
            result = FALSE;
            break;
        }
    }
    return result;
}

extern "C" s32 fn_801F7664(UnkManager_801F75B4* self, const Vec2f* pos, f32* outDistance) {
    UnkActor_801F75B4* actor;
    s32 i;
    s32 id = -1;
    f32 minDistance = lbl_8053F824;

    for (i = 0; i < self->mCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && actor->unk_0x1A8 == 1) {
            f32 dx = pos->x - actor->mPosition.x;
            f32 dy = pos->y - actor->mPosition.y;
            f32 distance = square(dx) + square(dy);
            if (distance < minDistance) {
                id = actor->unk_0x198;
                minDistance = distance;
            }
        }
    }
    if (outDistance != NULL) {
        *outDistance = minDistance;
    }
    return id;
}

extern "C" s32 fn_801F76F0(UnkManager_801F75B4* self, u32 type, s32 arg2, const Vec2f* pos, s32 excludeId) {
    UnkActor_801F75B4* actor;
    s32 i;
    f32 minDistance = lbl_80539D40[0];
    s32 id = -1;

    for (i = 0; i < self->mCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && type == actor->unk_0x1A0 && arg2 == actor->unk_0x004 &&
            excludeId != actor->unk_0x198) {
            f32 distance = distanceSquared(&actor->mPosition, pos);
            if (distance < minDistance) {
                minDistance = distance;
                id = actor->unk_0x198;
            }
        }
    }
    return id;
}

extern "C" s32 fn_801F778C(UnkManager_801F75B4* self, u32 type, const Vec2f* pos, f32* outDistance) {
    UnkActor_801F75B4* actor;
    s32 i;
    s32 id = -1;
    f32 minDistance = lbl_8053F824;

    for (i = 0; i < self->mCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && type == actor->unk_0x1A0) {
            f32 dx = pos->x - actor->mPosition.x;
            f32 dy = pos->y - actor->mPosition.y;
            f32 distance = square(dx) + square(dy);
            if (distance < minDistance) {
                id = actor->unk_0x198;
                minDistance = distance;
            }
        }
    }
    if (outDistance != NULL) {
        *outDistance = minDistance;
    }
    return id;
}

extern "C" s32 fn_801F7818(UnkManager_801F75B4* self, u32 type, s32 arg2, UnkActor_801F75B4** out, s32 excludeId) {
    UnkActor_801F75B4* actor;
    s32 i;
    s32 count = 0;
    s32 actorCount = getCount(self);

    for (i = 0; i < actorCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && arg2 == actor->unk_0x004 && type == actor->unk_0x1A0 &&
            excludeId != actor->unk_0x198) {
            *out++ = actor;
            count++;
        }
    }
    return count;
}

extern "C" s32 fn_801F7884(UnkManager_801F75B4* self, u32 type, s32 arg2) {
    UnkActor_801F75B4* actor;
    s32 i;

    for (i = 0; i < self->mCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && arg2 == actor->unk_0x004 && type == actor->unk_0x1A0) {
            return self->mActors[i]->unk_0x198;
        }
    }
    return -1;
}

extern "C" s32 lbl_8053A168; /* index of the last actor found, -1 if none */
extern "C" s32 fn_801F78F4(UnkManager_801F75B4* self, u32 type, s32 prevId) {
    s32 start = 0;
    UnkActor_801F75B4* actor;
    s32 i;

    if (prevId >= 0) {
        if (lbl_8053A168 >= 0 && (actor = self->mActors[lbl_8053A168]) != NULL && actor->unk_0x11C &&
            prevId == actor->unk_0x198) {
            start = lbl_8053A168 + 1;
        } else {
            for (i = 0; i < self->mCount; i++) {
                actor = self->mActors[i];
                if (actor != NULL && actor->unk_0x11C && prevId == actor->unk_0x198) {
                    start = i + 1;
                    break;
                }
            }
        }
    }

    for (i = start; i < self->mCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && type == actor->unk_0x1A0) {
            lbl_8053A168 = i;
            return self->mActors[i]->unk_0x198;
        }
    }
    lbl_8053A168 = -1;
    return -1;
}

extern "C" s32 fn_801F7A08(UnkManager_801F75B4* self, u32 type) {
    UnkActor_801F75B4* actor;
    s32 i;

    for (i = 0; i < self->mCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && type == actor->unk_0x1A0) {
            return self->mActors[i]->unk_0x198;
        }
    }
    return -1;
}

extern "C" s32 fn_801F7A6C(UnkManager_801F75B4* self) {
    UnkActor_801F75B4* actor;
    s32 i;
    s32 count = 0;

    for (i = 0; i < self->mCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && actor->unk_0x1A8) {
            count++;
        }
    }
    return count;
}

extern "C" s32 fn_801F7AB8(UnkManager_801F75B4* self, u32 type, s32 id) {
    s32 actorCount;
    UnkActor_801F75B4* actor;
    s32 i;
    s32 count;

    count = 0;
    i = 0;
    actorCount = self->mCount;
    for (; i < actorCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && type == actor->unk_0x1A0 && id != actor->unk_0x198) {
            actor->unk_0x11C = false;
            count++;
        }
    }
    return count;
}

