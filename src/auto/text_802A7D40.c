// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEffect {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
} UnkEffect;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xD0];
    /* 0xD0 */ f32 unk_0xD0;
} UnkScene;

typedef struct UnkActor_802A7D40 UnkActor_802A7D40;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ u8 (*unk_0x34)(UnkActor_802A7D40* self);
} UnkActorVtable;

struct UnkActor_802A7D40 {
    /* 0x000 */ UnkActorVtable* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x090; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x114 - 0x94];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x230 - 0x118];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimer;
    /* 0x238 */ UnkEffect* mEffect;
};

extern const f32 lbl_80540820; /* 24.0f */
extern const f32 lbl_80540824; /* 16.0f */
extern const f32 lbl_80540828; /* 1.0f */
extern const f32 lbl_8054082C; /* 4.0f */
extern const f32 lbl_80540830; /* 0.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor_802A7D40* actor, u32 soundId, s32 arg2);
u8 fn_801F2B7C(UnkActor_802A7D40* self, s32 arg1, s32 arg2, s32 arg3); /* returns a mask of players */
void fn_801F3668(UnkActor_802A7D40* self);
UnkScene* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}
