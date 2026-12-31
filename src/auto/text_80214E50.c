// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xF4];
    /* 0xF4 */ u32 mFlags;
} JPABaseEmitter;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
} UnkActor;

// Emitter callback that keeps the position the emitter is drawn at.
typedef struct UnkEmitterCallback {
    /* 0x00 */ void* unk_0x00;
    /* 0x04 */ Vec3f mPos;
} UnkEmitterCallback;

typedef struct UnkStruct_80214E50 {
    /* 0x00 */ JPABaseEmitter* mEmitter;
    /* 0x04 */ UnkEmitterCallback mCallback;
    /* 0x14 */ u8 unk_0x14[0x20];
    /* 0x34 */ UnkActor* mActor;
} UnkStruct_80214E50;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053FBA4;
extern const f32 lbl_8053FBC0;
extern const f32 lbl_8053FBD4;

f32 fn_802F5E9C(void* self, const Vec3f* pos);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline void Vec3f_copy(f32* dst, const f32* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)src;
    f32 z = src[2];

    *(__vec2x32float__*)dst = xy;
    dst[2] = z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

// Same calculation as fn_8013CB44.
static inline void UnkEmitterCallback_setPos(UnkEmitterCallback* self, const Vec3f* pos, s32 layer, s32 priority) {
    f32 z, y, x;
    f32 offset;

    if (pos->z > lbl_8053FBC0) {
        layer++;
        priority--;
    }
    offset = (layer << 10) + (priority << 7);
    x = pos->x;
    y = pos->y + offset;
    z = pos->z + offset;
    z += fn_802F5E9C(lbl_8053AB10->unk_0x20, pos) - pos->z;
    Vec3f_set(&self->mPos, x, y, z);
}

void fn_80214E50(UnkStruct_80214E50* self) {
    if (self->mEmitter == NULL) {
        Vec3f pos;
        s32 layer = 0;
        s32 priority = 1;

        Vec3f_copy(&pos.x, &self->mActor->mPos.x);
        pos.y += lbl_8053FBD4;
        if (pos.z > lbl_8053FBC0) {
            layer = 1;
            priority = 0;
        }
        UnkEmitterCallback_setPos(&self->mCallback, &pos, layer, priority);
        self->mEmitter = fn_8013CC50(self->mActor->mLayer, &pos, 0x33B, 0, 1, NULL, &self->mCallback, 1, lbl_8053FBA4);
        if (self->mEmitter != NULL) {
            self->mEmitter->mFlags |= 0x40;
        }
    }
}
