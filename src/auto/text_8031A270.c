// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkActor_8031A270 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x138 - 0x18];
    /* 0x138 */ void* unk_0x138;
    /* 0x13C */ u8 unk_0x13C[0x198 - 0x13C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ f32 unk_0x248; /* height, also makes the sprite bigger */
    /* 0x24C */ u8 unk_0x24C[0x25C - 0x24C];
    /* 0x25C */ s32 mFrame;
    /* 0x260 */ u8 unk_0x260[0x26C - 0x260];
    /* 0x26C */ s32 mPlayer;
    /* 0x270 */ s32 mDirection;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ u8 unk_0x27C[0x281 - 0x27C];
    /* 0x281 */ u8 unk_0x281;
    /* 0x282 */ u8 unk_0x282[0x284 - 0x282];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x2B0 - 0x285];
    /* 0x2B0 */ Vec3f unk_0x2B0; /* draw offset */
} UnkActor_8031A270;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0 and fn_801EF830.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ s8 unk_0x1C;
    /* 0x1D */ s8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u8 unk_0x26;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
} UnkDrawParams;

extern const char lbl_804716C8[]; /* "enemy_both2_sob.bin" */
extern s32 lbl_804AB038[16];      /* first sprite by direction, twice */
extern const f32 lbl_80541920;    /* 0.0f */
extern const f32 lbl_80541930;    /* 20.0f */
extern const f32 lbl_80541934;    /* 0.3f */
extern const f32 lbl_80541948;    /* 1.0f */

void fn_80046898(Mtx mtx); /* PSMTXIdentity */
void fn_801EF830(s32 layer, Vec3f* pos, UnkDrawParams* params, s32 arg3, const char* sobName, s32 index, s32 arg6);
void fn_801F06F0(UnkActor_8031A270* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
u8 fn_8023CA88(s32 index);
u8 fn_8023CB24(s32 index);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline s32 getSpriteIndex(const UnkActor_8031A270* self, s32 direction) {
    return self->mFrame + lbl_804AB038[direction];
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = lbl_80541920;
    mtx[0][2] = lbl_80541920;
    mtx[1][0] = lbl_80541920;
    mtx[1][1] = y;
    mtx[1][2] = lbl_80541920;
    mtx[2][0] = lbl_80541920;
    mtx[2][1] = lbl_80541920;
    mtx[2][2] = z;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10 = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10 = -1;
    self->mPaletteMap.unk_0x14 = 0;
    self->mMtx = NULL;
    self->unk_0x1C = 0;
    self->unk_0x1D = 0;
    self->unk_0x1E = 0;
    self->unk_0x1F = 1;
    self->unk_0x20 = 1;
    self->unk_0x21 = 0;
    self->unk_0x22 = 0;
    self->unk_0x23 = 0;
    self->unk_0x24 = 0;
    self->unk_0x25 = 0;
    self->unk_0x26 = 1;
    self->unk_0x28 = 3;
    self->unk_0x2C = 1;
    self->unk_0x2D = 0;
    self->unk_0x2E = 0;
    self->unk_0x30 = -1;
    self->unk_0x34 = 0;
    self->unk_0x38 = 2;
}

void fn_8031A270(UnkActor_8031A270* self) {
    UnkDrawParams params;
    Mtx mtx;
    Vec3f savedPos;
    s32 direction;
    s32 index;
    f32 scale;

    if (self->unk_0x281 == 1) {
        return;
    }
    if (self->mState == 1 || self->mState == 2) {
        return;
    }

    UnkDrawParams_init(&params);
    if (self->mDirection == 4) {
        if (self->unk_0x278 < 3) {
            direction = 0;
        } else {
            direction = 3;
        }
    } else {
        direction = self->mDirection;
    }

    params.unk_0x20 = 0;
    params.unk_0x2D = 1;
    if (self->unk_0x284 == 0) {
        params.unk_0x1C = 1;
        params.unk_0x1D = 1;
    } else {
        params.unk_0x1C = 0;
        params.unk_0x1D = 3;
    }

    if (self->mState == 5 || self->mState == 6) {
        params.unk_0x2D = 1;
        params.unk_0x1F = 0;
        if (self->mPlayer >= 0 && self->mPlayer <= 3) {
            params.unk_0x1D = fn_8023CB24(self->mPlayer) + 1;
            params.unk_0x1C = fn_8023CA88(self->mPlayer);
        }
        direction += 8;
        fn_801F06F0(self, lbl_804716C8, self->mFrame + lbl_804AB038[direction], lbl_80541948, lbl_80541948, &params, -1);
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->mFrame + lbl_804AB038[direction], 0, 2, -1, 1, 0, 0);
        return;
    }

    Vec3f_copy(&savedPos, &self->mPos);
    Vec3f_add(&self->mPos, &self->unk_0x2B0);
    self->mPos.z += self->unk_0x248;
    scale = lbl_80541948 + lbl_80541934 * self->unk_0x248 / lbl_80541930;
    fn_80046898(mtx);
    Mtx_setScale(mtx, scale, scale, scale);
    params.mMtx = &mtx;

    if (self->unk_0x274 == 1) {
        fn_801F06F0(self, lbl_804716C8, self->mFrame + lbl_804AB038[direction], lbl_80541948, lbl_80541948, &params, -1);
        params.unk_0x1D = -1;
        params.unk_0x1C = 0;
        index = self->mFrame + lbl_804AB038[direction];
        if (self->unk_0x138 == NULL) {
            fn_801EF830(self->mLayer, &self->mPos, &params, 7, lbl_804716C8, index, 0);
        }
    } else {
        fn_801F06F0(self, lbl_804716C8, self->mFrame + lbl_804AB038[direction], lbl_80541948, lbl_80541948, &params, 7);
    }
    fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->mFrame + lbl_804AB038[direction], 0, 2, -1, 0, 0, 0);
    Vec3f_copy(&self->mPos, &savedPos);
}
