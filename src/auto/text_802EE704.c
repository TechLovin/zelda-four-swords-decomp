// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_802EE704 UnkActor_802EE704;

typedef struct UnkActorVtable_802EE704 {
    /* 0x00 */ u8 unk_0x00[0x3C];
    /* 0x3C */ s32 (*getWarpId)(UnkActor_802EE704* self);
} UnkActorVtable_802EE704;

struct UnkActor_802EE704 {
    /* 0x000 */ UnkActorVtable_802EE704* vtable;
    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x1A0 - 0x18];
    /* 0x1A0 */ u32 mName;
    /* 0x1A4 */ u8 unk_0x1A4[0x25C - 0x1A4];
    /* 0x25C */ s32 mWarpId;
    /* 0x260 */ s32 mSlr4Indexes[2]; /* the first two 'SLR4' actors */
};

typedef struct UnkManager_802EE704 {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_802EE704* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkManager_802EE704;

extern const f32 lbl_80541404; /* 32.0f */

UnkManager_802EE704* fn_801F856C(void); /* actor manager */
void fn_802EEA24(s8 arg0);

static inline s32 getCount(const UnkManager_802EE704* self) { return self->mCount; }
static inline UnkActor_802EE704* getActor(const UnkManager_802EE704* self, s32 index) { return self->mActors[index]; }

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
