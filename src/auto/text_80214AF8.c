// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct JPABaseEmitter JPABaseEmitter;
typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor;

// Emitter callback that keeps the position the emitter is drawn at.
typedef struct UnkEmitterCallback {
    /* 0x00 */ void* unk_0x00;
    /* 0x04 */ Vec3f mPos;
} UnkEmitterCallback;

typedef struct UnkStruct_80214AF8 {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ JPABaseEmitter* mEmitter;
    /* 0x1C */ UnkEmitterCallback mCallback;
    /* 0x2C */ u8 unk_0x2C[0x4];
    /* 0x30 */ s32 mActorId;
    /* 0x34 */ UnkActor* mActor;
} UnkStruct_80214AF8;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053FBBC; /* -16.0f */
extern const f32 lbl_8053FBC0;
extern const f32 lbl_8053FBD0;

u8 fn_801CD2F8(s32 index);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
void fn_801CDC8C(void* self, u32 soundId);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
f32 fn_802F5E9C(void* self, const Vec3f* pos);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7,
                            f32 scale);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

// Same calculation as fn_8013CB44.
static inline void UnkEmitterCallback_setPos(UnkEmitterCallback* self, const Vec3f* pos, s32 priority, s32 layer) {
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
