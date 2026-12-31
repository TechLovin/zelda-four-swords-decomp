// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xD0];
    /* 0xD0 */ s32 unk_0xD0; /* number of particles */
    /* 0xD4 */ u8 unk_0xD4[0xDC - 0xD4];
    /* 0xDC */ s32 unk_0xDC; /* number of child particles */
    /* 0xE0 */ u8 unk_0xE0[0xF4 - 0xE0];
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

typedef struct UnkStruct_80214CE4 {
    /* 0x00 */ JPABaseEmitter* mEmitter;
    /* 0x04 */ UnkEmitterCallback mCallback;
    /* 0x14 */ u8 unk_0x14[0x20];
    /* 0x34 */ UnkActor* mActor;
} UnkStruct_80214CE4;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053FBC0;
extern const f32 lbl_8053FBD4;

f32 fn_802F5E9C(void* self, const Vec3f* pos);
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter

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

static inline s32 getParticleNumber(JPABaseEmitter* emitter) {
    return emitter->unk_0xD0 + emitter->unk_0xDC;
}

static inline u8 isFinished(JPABaseEmitter* emitter) {
    u8 finished = FALSE;

    if ((emitter->mFlags & 8) && getParticleNumber(emitter) == 0) {
        finished = TRUE;
    }
    return finished;
}

static inline void deleteEmitter(JPABaseEmitter** emitter) {
    if (*emitter != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, *emitter);
        *emitter = NULL;
    }
}
