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
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 mFlags;
} JPABaseEmitter;

typedef struct UnkObject_80159AA0 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkObject_80159AA0;

typedef struct UnkActor_80159AA0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x11C - 0x8];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x250 - 0x11D];
    /* 0x250 */ s32 mPlayer;
    /* 0x254 */ u8 unk_0x254[0x260 - 0x254];
    /* 0x260 */ s32 unk_0x260; /* actor id */
    /* 0x264 */ u8 unk_0x264[0x278 - 0x264];
    /* 0x278 */ s32 unk_0x278; /* actor id */
    /* 0x27C */ Vec3f unk_0x27C;
    /* 0x288 */ u8 unk_0x288[0x294 - 0x288];
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ s32 unk_0x298;
    /* 0x29C */ u8 unk_0x29C[0x2A8 - 0x29C];
    /* 0x2A8 */ JPABaseEmitter* unk_0x2A8;
    /* 0x2AC */ JPABaseEmitter* unk_0x2AC;
    /* 0x2B0 */ JPABaseEmitter* unk_0x2B0;
} UnkActor_80159AA0;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_802ED140(UnkObject_80159AA0* self);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void JPABaseEmitter_stopCreateParticle(JPABaseEmitter* emitter) {
    emitter->mFlags |= 1;
}

static inline void JPABaseEmitter_becomeInvalidEmitter(JPABaseEmitter* emitter) {
    emitter->mFlags |= 1;
    emitter->mMaxFrame = 1;
}

void fn_80159AA0(UnkActor_80159AA0* self) {
    UnkObject_80159AA0* obj;
    s32 id;

    if (self->unk_0x2A8 != NULL) {
        JPABaseEmitter_becomeInvalidEmitter(self->unk_0x2A8);
        JPABaseEmitter_stopCreateParticle(self->unk_0x2A8);
        self->unk_0x2A8 = NULL;
    }
    if (self->unk_0x2AC != NULL) {
        JPABaseEmitter_becomeInvalidEmitter(self->unk_0x2AC);
        JPABaseEmitter_stopCreateParticle(self->unk_0x2AC);
        self->unk_0x2AC = NULL;
    }
    if (self->unk_0x2B0 != NULL) {
        JPABaseEmitter_becomeInvalidEmitter(self->unk_0x2B0);
        JPABaseEmitter_stopCreateParticle(self->unk_0x2B0);
        self->unk_0x2B0 = NULL;
    }
    id = self->unk_0x260;
    if (id != 0) {
        obj = fn_801F666C(fn_801F856C(), id);
        if (obj != NULL) {
            fn_802ED140(obj);
        }
    }
    self->unk_0x11C = 0;
    id = self->unk_0x278;
    if (id >= 0) {
        obj = fn_801F666C(fn_801F856C(), id);
        if (obj != NULL) {
            obj->unk_0x11C = 0;
        }
        self->unk_0x278 = -1;
    }
    if (self->unk_0x294 >= 0) {
        Vec3f_copy(&self->unk_0x27C, fn_8023E724(self->mPlayer));
        fn_801F9484(fn_801F856C(), 'LSTI', self->mLayer, &self->unk_0x27C, self->unk_0x294 | (self->unk_0x298 << 22), -1, -1);
    }
}
