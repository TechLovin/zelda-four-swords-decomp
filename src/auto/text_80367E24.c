// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct Vec3fPair {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
} Vec3fPair;

typedef struct UnkEffect {
    /* 0x00 */ u8 unk_0x00[0xBC];
    /* 0xBC */ u8 unk_0xBC; /* colour r, g, b */
    /* 0xBD */ u8 unk_0xBD;
    /* 0xBE */ u8 unk_0xBE;
} UnkEffect;

typedef struct UnkTarget_80367E24 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x1A0 - 0x18];
    /* 0x1A0 */ u32 unk_0x1A0; /* four-character id */
} UnkTarget_80367E24;

typedef struct UnkManager_80367E24 {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkTarget_80367E24* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkManager_80367E24;

typedef struct UnkActor_80367E24 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231[0x238 - 0x231];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ s16 unk_0x240;
    /* 0x242 */ u8 unk_0x242[0x250 - 0x242];
    /* 0x250 */ s32 mTargetIndex;
    /* 0x254 */ UnkTarget_80367E24* mTarget;
    /* 0x258 */ Vec3f mTargetPos;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ UnkEffect* unk_0x270;
    /* 0x274 */ UnkEffect* unk_0x274;
} UnkActor_80367E24;

extern const f32 lbl_80542C08;
extern const f32 lbl_80542C24;

UnkManager_80367E24* fn_801F856C(void); /* actor manager */
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline s32 getCount(const UnkManager_80367E24* self) { return self->mCount; }

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    ((Vec3fPair*)dst)->xy = ((const Vec3fPair*)src)->xy;
    dst->z = src->z;
}

static inline void UnkEffect_setColor(UnkEffect* self, u8 r, u8 g, u8 b) {
    self->unk_0xBC = r;
    self->unk_0xBD = g;
    self->unk_0xBE = b;
}
