// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0; /* size = 0x8 */

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkSoundObj UnkSoundObj;

typedef struct UnkSoundObjVtbl {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ void (*startSound)(UnkSoundObj* self, u32* id);
} UnkSoundObjVtbl;

struct UnkSoundObj {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ UnkSoundObjVtbl* vtbl;
};

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtbl {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void (*unk_0x24)(UnkActor* self);
} UnkActorVtbl;

struct UnkActor {
    /* 0x0 */ UnkActorVtbl* vtbl;
};

typedef struct UnkClass_8029E888 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ UnkSoundObj* mSoundObj;
    /* 0x08 */ u8 unk_0x08[0x18];
    /* 0x20 */ s32 mTileIndex;
    /* 0x24 */ u16 mTile;
} UnkClass_8029E888;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8029E888* lbl_8053AC98;
extern const f32 lbl_80540790; /* 1.0f */

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
s32 fn_802D4C10(void* self, s32 layer, u16 index);
void* fn_802D6A9C(void);
void fn_802D782C(void* self, u8 value);
void fn_802D7D00(void* self, s32 layer, s32 index, u8 value);
s32 fn_802F9908(void* self, s32 layer, s32 index);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);

static inline void Vec2_set(UnkVec2_80226AE0* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

/* the same code as fn_802A3948 */
static inline void setTile(UnkClass_8029E888* self, const Vec3f* pos, s32 layer, s32 tile) {
    UnkVec2_80226AE0 tilePos;
    s32 index;
    s32 slot;

    Vec2_set(&tilePos, pos->x, pos->y);
    self->mTileIndex = fn_80226BC4(&tilePos, layer & 0xFE);
    index = self->mTileIndex;
    fn_802D782C(fn_802D6A9C(), 1);
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile);
    slot = fn_802D4C10(fn_802D6A9C(), layer, self->mTileIndex);
    if (slot != -1) {
        fn_802D7D00(fn_802D6A9C(), layer, slot, 1);
    }
}

