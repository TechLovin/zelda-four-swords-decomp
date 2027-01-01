// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkStruct_801EAB0C {
    /* 0x00 */ u8 unk_0x00[4]; /* per-player cooldown */
} UnkStruct_801EAB0C;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x70 - 0x8];
    /* 0x070 */ UnkRect unk_0x070;
    /* 0x080 */ u8 unk_0x080[0x198 - 0x80];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1DC - 0x19C];
    /* 0x1DC */ UnkStruct_801EAB0C unk_0x1DC;
    /* 0x1E0 */ u8 unk_0x1E0[0x248 - 0x1E0];
    /* 0x248 */ s32 mState;
} UnkActor;

extern const f32 lbl_8053FA2C; /* 0.0f */

void fn_801CB538(u32 layer, const Vec3f* pos, s32 arg2, s32 arg3);
u8 fn_801CC538(s32 index, const Vec2f* pos, Vec3f* outDelta, s32* outId);
u8 fn_801CC640(s32 playerIndex, s32* outId, Vec3f* pos);
u8 fn_801CC820(s32 playerIndex, Vec3f* pos);
u8 fn_801EAC20(UnkStruct_801EAB0C* arg0, s32 index);
u8 fn_801EAC54(UnkStruct_801EAB0C* arg0, s32 id);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_801F317C(UnkActor* actor, UnkRect* rect);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
void fn_8020ED5C(UnkActor* self, u32 state); /* set state */
/* these return the index of the player whose hit box touches rect, or < 0 */
s32 fn_8023AA18(const UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AC74(UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AD54(UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AE34(UnkRect* rect, s32 layer, Vec2f* outPos);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline u8 UnkActor_canBeHit(UnkActor* self) {
    u8 result = FALSE;

    switch (self->mState) {
    case 4:
    case 7:
        break;
    case 3:
    case 5:
    case 6:
    case 8:
        result = TRUE;
        break;
    }
    return result;
}
