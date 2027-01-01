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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x196 - 0x170];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197[0x1A8 - 0x197];
    /* 0x1A8 */ u8 unk_0x1A8;
} UnkActor;

/* The actor initialised by fn_8019DF7C. */
typedef struct UnkActor_8019DF7C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x238 - 0x8];
    /* 0x238 */ s32 mState;
    /* 0x23C */ u8 unk_0x23C[0x250 - 0x23C];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
} UnkActor_8019DF7C;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[1024];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

/* What this function remembers of the actors it replaces, by actor index.
   Defined here, in address order: the original addresses all three from one .bss base. */
Vec3f lbl_804C1E30[1024]; /* position */
s32 lbl_804C4E30[1024];   /* type, -1 if none */
u8 lbl_804C5E30[1024];    /* whether the entry is used */

f32 fn_801EE4F0(UnkActor* actor);
void fn_801F3668(UnkActor* actor);
void fn_801F4694(UnkActor* actor);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
UnkActorManager* fn_801F856C(void);
s32 fn_801F8544(UnkActorManager* manager, s32 type, s32 layer, const Vec3f* pos, s32 params);
s32 fn_801F9484(UnkActorManager* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
