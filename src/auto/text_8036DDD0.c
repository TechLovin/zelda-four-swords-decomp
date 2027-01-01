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

typedef struct UnkLeaf {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u8 unk_0x230; /* touched */
    /* 0x231 */ u8 unk_0x231[0x234 - 0x231];
    /* 0x234 */ s32 mType;
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ u32 mSoundId;
    /* 0x240 */ u16 mTile;
    /* 0x242 */ u8 unk_0x242[0x244 - 0x242];
    /* 0x244 */ UnkVec2_80226AE0 mTilePos;
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ u8 unk_0x250; /* the tile has changed */
} UnkLeaf;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const u16 lbl_80542D38[4]; /* effect ids */
extern const f32 lbl_80542D40;
extern const f32 lbl_80542D44;
extern const f32 lbl_80542D48;

f32 fn_80047204(const Vec3f* a, const Vec3f* b); /* distance */
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkLeaf* actor, u32 soundId, s32 arg2);
s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
s32 fn_802373EC(s32 player);
u8 fn_8023A51C(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
s32 fn_802F9908(void* self, s32 layer, s32 index);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline void spawnEffect(UnkLeaf* self) {
    fn_8013CC50(self->mLayer, &self->mPos, lbl_80542D38[self->mType], 0, 2, NULL, NULL, 1, lbl_80542D40);
    if (self->mSoundId != -1) {
        fn_801F0E34(self, self->mSoundId, 0);
    }
}
