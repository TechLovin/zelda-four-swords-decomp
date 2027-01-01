// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

#pragma cplusplus on

struct UnkBox {
    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;

    UnkBox() {}
    UnkBox(const UnkBox& other) : min(other.min), max(other.max) {}

    void set(const UnkBox& other) {
        min = other.min;
        max = other.max;
    }

    void move(const f32& x, const f32& y) {
        min.x += x;
        min.y += y;
        max.x += x;
        max.y += y;
    }

    u8 intersects(const UnkBox& other) const {
        f32 left;
        f32 bottom;
        f32 right;
        f32 top;
        u8 result;

        left = min.x;
        top = min.y;
        right = max.x;
        bottom = max.y;

        if (left <= other.min.x) {
            left = other.min.x;
        }
        if (top <= other.min.y) {
            top = other.min.y;
        }
        if (right >= other.max.x) {
            right = other.max.x;
        }
        if (bottom >= other.max.y) {
            bottom = other.max.y;
        }
        result = FALSE;
        if (right >= left && bottom >= top) {
            result = TRUE;
        }
        return result;
    }
}; // size 0x10

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox mBox; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x11C - 0x70];
    /* 0x11C */ u8 unk_0x11C; // active
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mType;
} UnkActor;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

extern const f32 lbl_8053FF7C; /* 0.5f */

#pragma cplusplus on

extern "C" UnkActorManager* fn_801F856C(void);
extern "C" UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline u8 isHeightIgnored(s32 layer) {
    return UnkScene_getUnk131DF(fn_802D6A9C(), layer);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline s32 UnkActorManager_getCount(const UnkActorManager* self) {
    return self->mCount;
}

extern "C" s32 fn_80227290(UnkActor* self, u32* types, s32 excludeId, f32 range) {
    s32 foundId = -1;
    u8 ignoreHeight = isHeightIgnored(self->mLayer);
    s32 count = UnkActorManager_getCount(fn_801F856C());

    for (s32 i = 0; i < count; i++) {
        UnkActor* actor = fn_801F856C()->mActors[i];

        if (actor == NULL) {
            continue;
        }
        if (actor->unk_0x11C == 0) {
            continue;
        }
        if (actor->mLayer != self->mLayer) {
            continue;
        }
        if (excludeId == actor->mId) {
            continue;
        }
        if (!ignoreHeight && __fabsf(self->mPos.z - actor->mPos.z) > range) {
            continue;
        }
        for (u32* type = types; *type != 'NULL'; type++) {
            if (*type == actor->mType) {
                UnkBox box;
                Vec3f pos;
                Vec3f otherPos;
                UnkBox otherBox;

                Vec3f_copy(&pos, &self->mPos);
                Vec3f_copy(&otherPos, &actor->mPos);
                box.set(self->mBox);
                otherBox.set(actor->mBox);

                box.move(pos.x, pos.y);
                otherBox.move(otherPos.x, otherPos.y);
                box.min.y -= pos.z;
                otherBox.min.y -= otherPos.z;
                pos.z *= lbl_8053FF7C;
                otherPos.z *= lbl_8053FF7C;
                box.max.y -= pos.z;
                otherBox.max.y -= otherPos.z;
                if (box.intersects(otherBox)) {
                    foundId = actor->mId;
                    break;
                }
            }
        }
        if (foundId >= 0) {
            break;
        }
    }
    return foundId;
}
