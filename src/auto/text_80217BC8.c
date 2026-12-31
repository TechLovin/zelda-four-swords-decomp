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

typedef struct UnkStruct_80217BC8 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ JPABaseEmitter* mEmitter1;
    /* 0x0C */ JPABaseEmitter* mEmitter2;
    /* 0x10 */ u8 unk_0x10[0x8];
    /* 0x18 */ UnkActor* mActor;
} UnkStruct_80217BC8;

extern Vec3f lbl_804CD838; /* effect scale, set by fn_80218044 */
extern const f32 lbl_8053FC38;

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline const Vec3f* UnkActor_getPos(const UnkActor* actor) {
    return &actor->mPos;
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

void fn_80217BC8(UnkStruct_80217BC8* self) {
    if (self->mEmitter1 == NULL) {
        self->mEmitter1 = fn_8013CC50(self->mActor->mLayer, UnkActor_getPos(self->mActor), 0x22F, 1, 1, NULL, NULL, 1, lbl_8053FC38);
        if (self->mEmitter1 != NULL) {
            JPABaseEmitter_setGlobalScale(self->mEmitter1, &lbl_804CD838);
        }
    }
    if (self->mEmitter2 == NULL) {
        self->mEmitter2 = fn_8013CC50(self->mActor->mLayer, UnkActor_getPos(self->mActor), 0x230, 1, 1, NULL, NULL, 1, lbl_8053FC38);
        if (self->mEmitter2 != NULL) {
            JPABaseEmitter_setGlobalScale(self->mEmitter2, &lbl_804CD838);
        }
    }
}
