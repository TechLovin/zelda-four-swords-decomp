// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x98];
    /* 0x98 */ Vec3f mGlobalScl;
    /* 0xA4 */ u8 unk_0xA4[0xC];
    /* 0xB0 */ Vec2f mGlobalPScl;
} JPABaseEmitter;

typedef struct UnkActor {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
} UnkActor;

typedef struct UnkStruct_80217DE8 {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ UnkActor* mActor;
} UnkStruct_80217DE8;

extern Vec3f lbl_804CD838; /* effect scale, set by fn_80218044 */
extern const f32 lbl_8053FC38;

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline const Vec3f* UnkActor_getPos(const UnkActor* actor) {
    return &actor->mPos;
}

static inline JPABaseEmitter* createEmitter(s32 layer, const Vec3f* pos, u16 id) {
    return fn_8013CC50(layer, pos, id, 1, 1, NULL, NULL, 1, lbl_8053FC38);
}

static inline JPABaseEmitter* createActorEmitter(const UnkActor* actor, u16 id) {
    return createEmitter(actor->mLayer, UnkActor_getPos(actor), id);
}

static inline void Vec2f_set(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

static inline void Vec3f_set(Vec3f* vec, const Vec3f* src) {
    vec->x = src->x;
    vec->y = src->y;
    vec->z = src->z;
}

static inline void JPABaseEmitter_setGlobalScale(JPABaseEmitter* emitter, const Vec3f* scale) {
    Vec3f_set(&emitter->mGlobalScl, scale);
    Vec2f_set(&emitter->mGlobalPScl, scale->x, scale->y);
}

void fn_80217DE8(UnkStruct_80217DE8* self) {
    const Vec3f* pos;
    JPABaseEmitter* emitter1;
    JPABaseEmitter* emitter2;

    pos = &self->mActor->mPos;
    emitter1 = fn_8013CC50(self->mActor->mLayer, pos, 0x231, 1, 1, NULL, NULL, 1, lbl_8053FC38);
    pos = &self->mActor->mPos;
    emitter2 = fn_8013CC50(self->mActor->mLayer, pos, 0x232, 1, 1, NULL, NULL, 1, lbl_8053FC38);

    if (emitter1 != NULL) {
        JPABaseEmitter_setGlobalScale(emitter1, &lbl_804CD838);
    }
    if (emitter2 != NULL) {
        JPABaseEmitter_setGlobalScale(emitter2, &lbl_804CD838);
    }
}
