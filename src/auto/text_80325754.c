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

typedef struct UnkActor_80325754 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xC4 - 0x18];
    /* 0x0C4 */ u8 unk_0x0C4; /* drawn in the colors of player unk_0x0C8 */
    /* 0x0C8 */ s32 unk_0x0C8;
    /* 0x0CC */ u8 unk_0x0CC[0x198 - 0xCC];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x250 - 0x234];
    /* 0x250 */ s32 mFrame;
    /* 0x254 */ u8 unk_0x254[0x27C - 0x254];
    /* 0x27C */ f32 mAngle; /* around the y axis, in radians */
} UnkActor_80325754;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D;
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

extern const char lbl_80471870[]; /* "enemy_both2_sob.bin" */
extern const f32 lbl_80541BC8;    /* 0.0f */
extern const f32 lbl_80541BF4;    /* 1.0f */

void fn_80046898(Mtx mtx); /* PSMTXIdentity */
f64 fn_8006FCD4(f64 x);    /* cos */
f64 fn_8007023C(f64 x);    /* sin */
void fn_801F06F0(UnkActor_80325754* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
u8 fn_8023CA88(s32 index);
u8 fn_8023CB24(s32 index);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

static inline f32 cosf(f32 x) {
    return (f32)fn_8006FCD4(x);
}

static inline f32 sinf(f32 x) {
    return (f32)fn_8007023C(x);
}

/* sets the 3x3 part to a rotation around the y axis */
static inline void Mtx_setRotationY(Mtx mtx, f32 angle) {
    f32 sin = sinf(angle);
    f32 cos = cosf(angle);

    mtx[1][1] = lbl_80541BF4;
    mtx[0][0] = cos;
    mtx[0][2] = sin;
    mtx[2][0] = -sin;
    mtx[2][2] = cos;
    mtx[0][1] = mtx[1][0] = mtx[1][2] = mtx[2][1] = lbl_80541BC8;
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

void fn_80325754(UnkActor_80325754* self) {
    UnkDrawParams params;
    Mtx mtx;
    u8 isPlayerColored;
    s32 arg6;

    UnkDrawParams_init(&params);
    isPlayerColored = FALSE;
    arg6 = 7;
    if (lbl_80541BC8 == self->mPos.z) {
        s32 tile = fn_8022461C(&self->mPos, self->mLayer);

        if (tile == 0x39) {
            arg6 = 0;
        }
    }
    fn_80046898(mtx);
    Mtx_setRotationY(mtx, self->mAngle);
    params.mMtx = &mtx;
    params.unk_0x1D = 1;
    params.unk_0x1C = 1;
    if (self->mState == 0) {
        params.unk_0x1D = 0;
        params.unk_0x1C = 0;
    }
    if (self->unk_0x0C4) {
        params.unk_0x20 = 0;
        params.unk_0x1D = fn_8023CB24(self->unk_0x0C8) + 1;
        params.unk_0x1C = fn_8023CA88(self->unk_0x0C8);
        isPlayerColored = TRUE;
        arg6 = -1;
    }
    if (self->mState != 3) {
        fn_801F06F0(self, lbl_80471870, self->mFrame + 0x8C, lbl_80541BF4, lbl_80541BF4, &params, arg6);
    }
    if (self->mState != 3) {
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->mFrame + 0x8C, 0, 2, -1, 0, 0, 0);
    } else {
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->mFrame + 0xE8, 0, 2, -1, isPlayerColored, 0, 0);
    }
}
