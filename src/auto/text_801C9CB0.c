// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f mPrevPos;
    /* 0x024 */ u8 unk_0x024[0x44 - 0x24];
    /* 0x044 */ f32 mVelocityZ;
    /* 0x048 */ u8 unk_0x048[0x80 - 0x48];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 unk_0x090[0x230 - 0x90];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x264 - 0x24C];
    /* 0x264 */ Vec3f unk_0x264; /* normal of the wall that was hit */
} UnkActor;

extern const f32 lbl_8053EF20; /* 0.0f */
extern const f32 lbl_8053EF24;
extern const f32 lbl_8053EF28;
extern const u8 lbl_8053EFC0;

UnkScene* fn_802D6A9C(void);
void fn_801CE800(UnkActor* self);
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);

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

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline BOOL UnkActor_isOnGround(UnkActor* self) {
    return self->mPos.z <= lbl_8053EF20;
}
