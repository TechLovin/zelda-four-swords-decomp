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

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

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
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline s32 UnkActorManager_getCount(const UnkActorManager* self) {
    return self->mCount;
}

static inline void UnkBox_copy(UnkBox* dst, const UnkBox* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

static inline void UnkBox_move(UnkBox* box, const f32& x, const f32& y) {
    box->left += x;
    box->top += y;
    box->right += x;
    box->bottom += y;
}

static inline u8 UnkBox_intersects(const UnkBox* a, const UnkBox* b) {
    f32 left;
    f32 bottom;
    f32 right;
    f32 top;
    u8 result;

    left = a->left;
    top = a->top;
    right = a->right;
    bottom = a->bottom;

    if (left <= b->left) {
        left = b->left;
    }
    if (top <= b->top) {
        top = b->top;
    }
    if (right >= b->right) {
        right = b->right;
    }
    if (bottom >= b->bottom) {
        bottom = b->bottom;
    }
    result = FALSE;
    if (right >= left && bottom >= top) {
        result = TRUE;
    }
    return result;
}

extern "C" s32 fn_80227290(UnkActor* self, u32* types, s32 excludeId, f32 range) {
    s32 foundId = -1;
    u8 ignoreHeight = isHeightIgnored(self->mLayer);
    s32 count = fn_801F856C()->mCount;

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
                UnkBox box = self->mBox;
                Vec3f pos;
                Vec3f otherPos;
                UnkBox otherBox = actor->mBox;

                Vec3f_copy(&pos, &self->mPos);
                Vec3f_copy(&otherPos, &actor->mPos);
                UnkBox_move(&box, pos.x, pos.y);
                box.top -= pos.z;
                pos.z *= lbl_8053FF7C;
                box.bottom -= pos.z;
                UnkBox_move(&otherBox, otherPos.x, otherPos.y);
                otherBox.top -= otherPos.z;
                otherPos.z *= lbl_8053FF7C;
                otherBox.bottom -= otherPos.z;
                if (UnkBox_intersects(&box, &otherBox)) {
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
