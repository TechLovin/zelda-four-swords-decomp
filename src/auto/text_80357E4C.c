// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId; // index in the actor manager
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 unk_0x1A4[0x234 - 0x1A4];
    /* 0x234 */ s32 unk_0x234; // 0, 1: stays in place; 2: to the left; 3: upwards
} UnkActor;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

extern const f32 lbl_80542848; // 0.0f
extern const f32 lbl_8054284C; // 40.0f
extern const f32 lbl_80542850; // 80.0f

void fn_801F0D20(UnkActor* self, u32 soundId);
void fn_801F31C4(UnkActor* actor, UnkRect* rect);
void fn_801F3668(UnkActor* self);
UnkActorManager* fn_801F856C(void);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline s32 getCount(const UnkActorManager* self) {
    return self->mCount;
}

static inline UnkActor* getActor(const UnkActorManager* self, s32 index) {
    return self->mActors[index];
}

/* the actor at index if it is a 'MRTA', NULL otherwise */
static inline UnkActor* getMRTA(s32 index) {
    UnkActor* actor = getActor(fn_801F856C(), index);

    if (actor != NULL && actor->mType == 'MRTA') {
        return actor;
    }
    return NULL;
}

static inline u8 UnkRect_intersects(const UnkRect* a, const UnkRect* b) {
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
