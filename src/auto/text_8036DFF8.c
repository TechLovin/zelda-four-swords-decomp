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

/* same actor as in text_8036DDD0.c */
typedef struct UnkLeaf {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams; /* bits 0-9: tile */
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C; /* cleared when the actor isn't needed */
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ u8 unk_0x230; /* touched */
    /* 0x231 */ u8 unk_0x231[0x234 - 0x231];
    /* 0x234 */ s32 mType;
    /* 0x238 */ const char* mSceneName;
    /* 0x23C */ u32 mSoundId;
    /* 0x240 */ u16 mTile;
    /* 0x242 */ u8 unk_0x242[0x244 - 0x242];
    /* 0x244 */ Vec3f mTilePos;
    /* 0x250 */ u8 unk_0x250; /* the tile has changed */
} UnkLeaf;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80542D4C; /* 16.0f */
extern const f32 lbl_80542D50; /* 25.0f */
extern const f32 lbl_80542D54; /* 9.0f */

s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
void* fn_802D6A9C(void);              /* scene */
const char* fn_802D9C4C(void* scene); /* the scene's name */
s32 fn_802F9908(void* self, s32 layer, s32 index);

static inline void Vec2f_set(UnkVec2_80226AE0* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

static inline u32 getTile(UnkVec2_80226AE0* pos, s32 layer) {
    return fn_802F9908(lbl_8053AB10->unk_0x20, layer, fn_80226BC4(pos, layer)) & 0x3FF;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

void fn_8036DFF8(UnkLeaf* self) {
    u32 tile = self->mParams & 0x3FF;

    if (tile == 0x1E1) {
        Vec3f_copy(&self->mTilePos, &self->mPos);
        self->mPos.x += lbl_80542D4C;
        self->mPos.y += lbl_80542D50;
        self->mTile = tile;
    } else if (tile == 0x1E2) {
        UnkVec2_80226AE0 left;

        left.x = self->mPos.x - lbl_80542D4C;
        left.y = self->mPos.y;
        tile = fn_802F9908(lbl_8053AB10->unk_0x20, self->mLayer, fn_80226BC4(&left, self->mLayer)) & 0x3FF;
        if (tile == 0x1E1) {
            self->unk_0x11C = 0;
            return;
        }
        Vec3f_copy(&self->mTilePos, &self->mPos);
        self->mPos.y += lbl_80542D50;
        self->mTile = tile;
    } else if (tile == 0x1F1) {
        UnkVec2_80226AE0 up;

        up.x = self->mPos.x;
        up.y = self->mPos.y - lbl_80542D4C;
        tile = fn_802F9908(lbl_8053AB10->unk_0x20, self->mLayer, fn_80226BC4(&up, self->mLayer)) & 0x3FF;
        if (tile == 0x1E1) {
            self->unk_0x11C = 0;
            return;
        }
        Vec3f_copy(&self->mTilePos, &self->mPos);
        self->mPos.x += lbl_80542D4C;
        self->mPos.y += lbl_80542D54;
        self->mTile = tile;
    } else {
        UnkVec2_80226AE0 left;
        UnkVec2_80226AE0 upLeft;

        left.x = self->mPos.x - lbl_80542D4C;
        left.y = self->mPos.y;
        tile = fn_802F9908(lbl_8053AB10->unk_0x20, self->mLayer, fn_80226BC4(&left, self->mLayer)) & 0x3FF;
        if (tile == 0x1F1) {
            self->unk_0x11C = 0;
            return;
        }
        upLeft.x = self->mPos.x - lbl_80542D4C;
        upLeft.y = self->mPos.y - lbl_80542D4C;
        tile = fn_802F9908(lbl_8053AB10->unk_0x20, self->mLayer, fn_80226BC4(&upLeft, self->mLayer)) & 0x3FF;
        if (tile == 0x1E2) {
            self->unk_0x11C = 0;
            return;
        }
        Vec3f_copy(&self->mTilePos, &self->mPos);
        self->mPos.y += lbl_80542D54;
        self->mTile = tile;
    }

    self->mSceneName = fn_802D9C4C(fn_802D6A9C());
    self->mSoundId = -1;
    if (self->mSceneName[0] == 'r' || self->mSceneName[0] == 's') {
        self->mType = 1;
        self->mSoundId = 0x50046;
    } else if (self->mSceneName[0] == 'l' || self->mSceneName[0] == 'x' || self->mSceneName[0] == 'p' ||
               self->mSceneName[0] == 't') {
        self->mType = 2;
        self->mSoundId = 0x50047;
    } else if (self->mSceneName[0] == 'u') {
        self->mType = 3;
        self->mSoundId = 0x50070;
    } else if (self->mSceneName[0] != '1' || self->mSceneName[1] != 'b') {
        self->mType = 0;
        self->mSoundId = 0x50046;
    } else {
        self->unk_0x11C = 0;
    }
    self->unk_0x250 = 0;
    self->unk_0x230 = 0;
}
